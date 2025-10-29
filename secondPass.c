#include <string.h>
#include <stdio.h>
#include "secondPass.h"
#include "reservedWords.h"
#include "operations.h"

/* the optional values for ARE bit of a word */
enum ARE{ ABSOLUTE, EXTERNAL, RELOCATABLE };


/* declarations of functions used only within secondPass.c */

Boolean processLinePassII(char *line, int lineNum, int startInd,
                          MemoryImage *codeImage, MemoryImage *dataImage,
                          Symbol **symbolsTable);
                          
Boolean processEntryDir(char *line, int lineNum, int startLabelsInd,
						Symbol **symbolsTable);
						
Boolean processOperationPassII(char *line, int lineNum, MemoryImage *codeImage, 
                               Symbol **symbolsTable);
                               
Boolean processOperandPassII(int lineNum, char *name, int addressingMode, 
 	                         MemoryImage *codeImage, Symbol **symbolsTable);

/*
 * executePassII: Executes the second pass of the assembler.
 */ 
Boolean executePassII(MemoryImage *codeImage, MemoryImage *dataImage, 
                      Symbol **symbolsTable, FILE **expandedSrcFile){
    char line[MAX_LINE_LEN + 2]; /* a line in the file */
	int startInd; /* the start index of a line (skips white characters) */
	int lineNum; /* the number of a line in the file (start = 1) */                    
    Boolean success = TRUE; /* indicates if error detected in a line */
    
    printf("Executes Second Pass\n");
                 
	codeImage->counter = 0; /* sets DC to zero */
	
	for(lineNum = 1; fgets(line, MAX_LINE_LEN+2, *expandedSrcFile); lineNum++){
		/* updates the start index */
		startInd = 0;
		skipWhiteChars(line, &startInd);	
		
		if(line[startInd] && line[startInd] != ';'){
			/* exectutes the first pass on the current line */
			success &= processLinePassII(line, lineNum, startInd, codeImage, 
			                             dataImage, symbolsTable);
		} /* if the current line isn't an empty line or a comment line */
	} /* for each line in the expanded source file */
	
	/*
	 * updates the values of the external symbols to the values correspond 
	 * a memory image loaded from address 100
	 */
	increaseValues(EXTERNAL_SYMBOL, RESERVED_ADDR, symbolsTable);
	
	fclose(*expandedSrcFile);
	return success;
}

/*
 * processLinePassII: Executes the second pass on a specific line. Returns FALSE 
 * if an error detected, otherwise returns TRUE.  
 */  		                                                        
Boolean processLinePassII(char *line, int lineNum, int startInd,
                          MemoryImage *codeImage, MemoryImage *dataImage, 
                          Symbol **symbolsTable){
    char token[MAX_LINE_LEN]; /* a temporary token */     
    int currInd = startInd;   /* the index of the current character */                        
	Boolean valid = TRUE; /* indicates if an error detected in the line */
	
	if(labeledLine(&line[currInd])){
		/* skips the label */
		for(; line[currInd] != ':'; currInd++);
		currInd++;
		
		skipWhiteChars(line, &currInd);
	} /* if the line defines a label */
	
	if(line[currInd] != '.'){
		valid = processOperationPassII(&line[currInd], lineNum, codeImage, 
		                               symbolsTable);                              
	} /* if it's an operation line */
	else{
		/* saves the directive name (with the dot) and sets currInd to the index
		 * to the next non-white character */
		getNextToken(line, &currInd, token);
	
		if(!strcmp(token, ".entry")){
			/* checks for missing label */
			MISSING_VALUE(line[currInd], lineNum, valid)
			
			if(valid == TRUE){
				valid = processEntryDir(line, lineNum, currInd, symbolsTable);
			}
		} /* if the line is an entry directive line */
	} /* if it's a directive line */

	return valid;		
}

/*
 * processEntryDir: Process an entry directive line (second pass) if an error
 * detected, otherwise returns TRUE.  
 */ 
Boolean processEntryDir(char *line, int lineNum, int startLabelsInd,
						Symbol **symbolsTable){
	Symbol *symbol; /* the entry symbol */
	int currInd = startLabelsInd; /* the index of the current character */
	Boolean valid = TRUE; /* indicates if an error detected in the line */
	char label[MAX_LABEL_LEN + 2]; /* the name of the entry symbol */  
	
	/* saves the symbol's name (label) and sets currInd to the index to the next
	 * non-white character */
	getNextToken(line, &currInd, label);
	
	INVALID_COMMA(line[currInd], lineNum, valid)
	
	if(valid == TRUE){
		EXTRANEOUS_TEXT(line[currInd], lineNum, valid)
		
		/* the processing of the line is terminated if there's an invalid comma/
		   extraneous text */
		if(valid == TRUE){
			if((symbol = searchSymbol(label, symbolsTable)) == NULL){
				printf("line %d: Error: The symbol wasn't found.\n", lineNum);
				valid = FALSE;
			} /* if the symbol isn't in the symbols table */
			else if(symbol->type == EXTERNAL_SYMBOL){
				printf("line %d: Error: ", lineNum);
				printf("The symbol is already defined as external.\n");
				valid = FALSE;
			} /* if the symbol is already defined as external */
			else if(symbol->isEntry == TRUE){
				printf("line %d: Error: ", lineNum);
				printf("The symbol is already defined as entry.\n");
				valid = FALSE;
			} /* if the symbol is already defined as entry */
			else{		
				symbol->isEntry = TRUE;
			} /* no problem */
		}
	}
		
	return valid;
}

/*
 * processOperationPassII: Process an operation line (second pass) if an error 
 * detected, otherwise returns TRUE.  
 */ 	
Boolean processOperationPassII(char *line, int lineNum, MemoryImage *codeImage,
                               Symbol **symbolsTable){
	struct Instruction inst; /* the instruction of the line */
	Boolean valid = TRUE; /* indicates if an error detected in the line */
	
	getInstruction(&inst, line, lineNum);
	
	codeImage->counter++; /* IC = IC + the first word of the operation line */
	
	if(inst.operandsNum != 0){
		if(inst.srcAddrMode == DIRECT_REG && inst.destAddrMode == DIRECT_REG){
			codeImage->counter++;
		} /* if its an instruction with two operands of type 
		   * direct-register */
		else{
			if(inst.operandsNum == 2){	
				/* processing of source operand */
				valid = processOperandPassII(lineNum, inst.srcName, 
				                             inst.srcAddrMode, codeImage, 
				                             symbolsTable);
			} /* if the instruction contains two operands */
		 	
		 	/* the processing  is terminated if detected an error */
		 	if(valid == TRUE){
		 		/* processing of destination operand */
			 	valid = processOperandPassII(lineNum, inst.destName, 
			 	                             inst.destAddrMode, codeImage, 
			 	                             symbolsTable);
			} 	                            
	 	}                            
	} /* if the instruction contains an operand */

	return valid;
}

/*
 * processOperandPassII: Process an oparand of an operation line (second pass) 
 * if an error detected, otherwise returns TRUE.  
 */ 
Boolean processOperandPassII(int lineNum, char *name, int addressingMode, 
                             MemoryImage *codeImage, 
                             Symbol **symbolsTable){
    Symbol *symbol; /* a temporary symbol */
    Boolean valid = TRUE; /* indicates if an error detected in the line */
    
	if(addressingMode != DIRECT && addressingMode != STRUCT_ACCESS){
	   codeImage->counter++;
	} /* if the addressing of the operand isn't direct/struct-access */
	else{
		if(addressingMode == STRUCT_ACCESS){
			/* erases the field of the name (".1"/".2") */
			name[strlen(name) - 2] = '\0';
		} /* if it's a struct-access operand */
		
		symbol = searchSymbol(name, symbolsTable);
		
		if(symbol == NULL){
			printf("line %d: Error: The symbol wasn't found.\n", lineNum);
			valid = FALSE;
		} /* if the symbol isn't in the table */
		else{
			if(symbol->type == EXTERNAL_SYMBOL){
				/* marks the symbol as an external symbol */
				if(symbol->value){
					insertSymbol(lineNum, symbol->name, codeImage->counter, 
							     EXTERNAL_SYMBOL, FALSE, symbolsTable);
				} /* if it's the first use of the external symbol in the file */
				else{
					symbol->value = codeImage->counter;
				} 
		
				codeImage->content[codeImage->counter++] = EXTERNAL;
			}
			else{
				codeImage->content[codeImage->counter++] = 
					(symbol->value) << ARE_BITS_NUM | RELOCATABLE;
			} 
			
			if(addressingMode == STRUCT_ACCESS){
				/* counts the field of the struct */
				codeImage->counter++;
			} /* if the addressing of the operand is struct-access */
		} /* if the symbol is in the table */
	} /* should update symbol table for the operand */
	
	return valid;
}
