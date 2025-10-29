#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "firstPass.h"
#include "reservedWords.h"
#include "operations.h"

/* the maximal value for immediate addressing made operand (base 10) */
#define IMMEDIATE_MAX 127 
/* the minimal value for immediate addressing made operand */
#define IMMEDIATE_MIN -128
/* the maximal value for a word (signed, base 10)  */
#define WORD_MAX_VAL 511
/* the minimal value for a word (signed, base 10)  */
#define WORD_MIN_VAL -512

/* declarations of functions used only within firstPass.c */
Boolean processLinePassI(char *line, int lineNum, int startInd,
                         MemoryImage *codeImage, MemoryImage *dataImage, 
                         Symbol **symbolsTable);
 
 Boolean processDir(char *line, int lineNum, int valuesStartInd, 
                    Symbol **symbolsTable, char *dirName, char *label,
                    Boolean labelFlag, MemoryImage *dataImage);
                                                
Boolean processOperationPassI(char *line, int lineNum, MemoryImage *codeImage, 
                              Boolean labelFlag, char *label,
                              Symbol **symbolsTable);
                                                      
Boolean processExternDir(char *line, int lineNum, int startLabelsInd,
						 Symbol **symbolsTable);
							  
Boolean updateDataImm(char *line, int lineNum, int startInd, int dirValue, 
                      MemoryImage *dataImage);
                                                       
Boolean processOperandPassI(int lineNum, char *name, int addressingMode, 
 	                        int directRegInd, MemoryImage *codeImage);
 	                        
Boolean processNextIntParam(char *line, int lineNum, int *currInd,
                            MemoryImage *dataImage); 
                            
Boolean convertToInt(int lineNum, char *str, long *integer, int minValue, 
                     int maxValue);
                     
Boolean processLastStrParam(char *line, int lineNum, int stratInd, 
                            MemoryImage *dataImage);                     	                     

/*
 * executePassI: Executes the first pass of the assembler. Returns FALSE if an 
 * error detected, otherwise returns TRUE. 
 */
Boolean executePassI(MemoryImage *codeImage, MemoryImage *dataImage, 
                     Symbol **symbolsTable, FILE **expandedSrcFile){
	char line[MAX_LINE_LEN + 2]; /* a line in the file */
	char tempChar; /* temporary character */
	int startInd; /* the start index of a line (skips white characters) */
	int lineNum; /* the number of a line in the file (start = 1) */          
    Boolean success = TRUE; /* indicates if an error detected in the file */
    
    /* clears all the data of the memory image and the symbols table and
     * sets the IC and DC to zero */                         
	initMemImage(codeImage);
	initMemImage(dataImage);
	clearSymbolsTable(symbolsTable);
	
	printf("Executes First Pass\n");
	for(lineNum = 1; fgets(line, MAX_LINE_LEN + 2, *expandedSrcFile); lineNum++){
		if(strchr(line, '\n') == NULL && !feof(*expandedSrcFile)){
			printf("line %d: Error: Too long line.\n", lineNum);
			success = FALSE;
			
			do{ /* skips the rest of the line */
				tempChar = fgetc(*expandedSrcFile);
			} while(tempChar != '\n' && tempChar != EOF);
		} /* if the current line is too long */
		else{
			/* updates the start index */
			startInd = 0;
			skipWhiteChars(line, &startInd);
		
			if(line[startInd] && line[startInd] != ';'){	
				/* exectutes the second pass on the current line */
				success &= processLinePassI(line, lineNum, startInd, codeImage, 
					                        dataImage, symbolsTable);
			} /* if the current line isn't an empty line or a comment line */
		}					
	} /* for each line in the expanded source file */
	
	/* updates the values of the code and data symbols to the values correspond 
	 * a memory image loaded from address 100, and the code and data images of 
	 * it are stored in contiguous blocks */
	increaseValues(CODE_SYMBOL, RESERVED_ADDR, symbolsTable);
	increaseValues(DATA_SYMBOL, codeImage->counter + RESERVED_ADDR, symbolsTable);
	
	if(success == FALSE){
		fclose(*expandedSrcFile);
	} /* if error detected */
	else{
		/* set the file position to the start for the second pass */
		rewind(*expandedSrcFile); 
	}
	
	return success;
}	

/*
 * processLinePassI: Executes the first pass on a specific line. Returns FALSE 
 * if an error detected, otherwise returns TRUE.  
 */                                                         		
Boolean processLinePassI(char *line, int lineNum, int startInd,
                         MemoryImage *codeImage, MemoryImage *dataImage, 
                         Symbol **symbolsTable){
    char token[MAX_LINE_LEN]; /* a temporary token */                    
    char label[MAX_LINE_LEN]; /* a label defined by the line */
    int currInd = startInd; /* the index of the current character */
	Boolean labelFlag = FALSE; /* TRUE if the line defines a label */
	Boolean valid = TRUE; /* indicates if an error detected in the line */
	
	INVALID_COMMA(line[currInd], lineNum, valid)

	if(valid == TRUE){
		if((labelFlag = labeledLine(&line[currInd])) == TRUE){
			/* saves the label and sets currInd to the index if the next
			   non-white character */
			getNextToken(line, &currInd, label);
			
			if(label[strlen(label) - 1] != ':'){
				printf("line %d: Error: Missing space between tokens.\n", 
				       lineNum);
				valid = FALSE;
			}
			else{
				label[strlen(label) - 1] = '\0'; 
			}
			
			if(valid == TRUE){
				INVALID_COMMA(line[currInd], lineNum, valid)
			}
		} /* if the line defines a label */
		
		/* the processing of the line is terminated if there's an invalid 
		   comma */
		
		if(valid == TRUE && line[currInd] != '.'){
			valid = processOperationPassI(&line[currInd], lineNum, codeImage, 
			                              labelFlag, label, symbolsTable);	
		} /* if it's an operation line */
		else if(valid == TRUE && line[currInd] == '.'){
			/* saves the directive (without the dot)  and sets currInd to the 
			   index of the next non-white character */ 
			currInd++;
			getNextToken(line, &currInd, token);
			
			/* checks for invalid comma after the directive name */
			INVALID_COMMA(line[currInd], lineNum, valid)
			
			if(valid == TRUE){
				valid = processDir(line, lineNum, currInd, symbolsTable, token, 
					               label, labelFlag, dataImage);
			}		            	
		} /* if the line is a directive line */
	}
		
	return valid;
}

/*
 * processDir: Process a directive line (first pass) if an error detected, 
 * otherwise returns TRUE.  
 */  		
Boolean processDir(char *line, int lineNum, int valuesStartInd, 
                   Symbol **symbolsTable, char *dirName, char *label,
                   Boolean labelFlag, MemoryImage *dataImage){
    int currInd = valuesStartInd; /* the index of the current character */
    /* the falue represents the directive */                
	int dirValue = getReservedKeyword(dirName, DIRECTIVE);
	Boolean valid = TRUE; /* indicates if an error detected in the line */
	if(dirValue == UNDEF){
		printf("line %d: Error: Invalid directive name.\n", lineNum);
		valid = FALSE;
	} /* if the directive name is invalid */
	else if(dirValue != ENTRY_DIR){
		MISSING_VALUE(line[currInd], lineNum, valid)
		
		/* the processing of the line is terminated if there's a missing 
		 * value */
		if(valid == TRUE){
			if(dirValue == EXTERN_DIR){
				valid = processExternDir(line, lineNum, currInd, symbolsTable);
			} /* if the line is an external directive */
			else{
				if(labelFlag == TRUE){
					valid = insertSymbol(lineNum, label, dataImage->counter,
					                     DATA_SYMBOL, FALSE, symbolsTable);
				} /* if the directive line defines a label */
				
				if(valid == TRUE){
			    	valid = updateDataImm(line, lineNum, currInd, dirValue,
			    		                  dataImage);
				} /* if we have to save datas (data/string/struct) */
			}	
		} /* the processing is terminated if there's a missing value */
	} /* if it's an entry line - problem of the second pass */
	
	return valid;
}	

/*
 * processExternDir: Process an extern directive line (first pass) if an error
 * detected, otherwise returns TRUE.  
 */ 
Boolean processExternDir(char *line, int lineNum, int startLabelsInd,
						 Symbol **symbolsTable){
	int currInd = startLabelsInd; /* the index of the current character */						  
	Boolean valid = TRUE; /* indicates if an error detected in the line */
	char label[MAX_LABEL_LEN + 2]; /* the name of the external symbol */  
	Symbol *tempSymbol = NULL; /* temporary symbol */
	 
	/* saves the symbol's name (label) and sets currInd to the index to the next
	 * non-white character */		
	getNextToken(line, &currInd, label);
	
	tempSymbol = searchSymbol(label, symbolsTable);

	if(tempSymbol != NULL){
		if(tempSymbol->type == EXTERNAL_SYMBOL){
			printf("line %d: Error: ", lineNum);
			printf("Multiple definition of a label as external.\n");
			valid = FALSE;
			
		}
	}
	
	if(valid == TRUE){
		valid = insertSymbol(lineNum, label, 0, EXTERNAL_SYMBOL, FALSE, 
	                         symbolsTable);
	} /* if it's the first definition of the symbol as exernal */
	
	/* if the attempt to insert the external symbol to the table has failed */
	if(valid == TRUE){
		EXTRANEOUS_TEXT(line[currInd], lineNum, valid)
	} /* checks for extraneous text syntax error */
	
	return valid;
}

/*
 * updateDataImm: Process an data/string/struct directive line (first pass) 
 * if an error detected, otherwise returns TRUE.  
 */ 
Boolean updateDataImm(char *line, int lineNum, int startInd, int dirValue, 
                      MemoryImage *dataImage){	
	Boolean valid = TRUE; /* indicates if an error detected in the line */
	int currInd = startInd; /* the first index of the values */
				
	if(dirValue == DATA_DIR){
		/* inserts each integer value to the data image. terminated if an 
		 * error detected */
		while(valid == TRUE){
			valid = processNextIntParam(line, lineNum, &currInd, dataImage);
			
			if(valid == FALSE || line[currInd] == '\0'){
				break;
			}

			valid = handleComma(line, lineNum, &currInd);
		}	
	} /* if it's a data directive line */
	else if(dirValue == STRING_DIR){		
		 valid = processLastStrParam(line, lineNum, currInd, dataImage);
	} /* if it's a string directive line */
	else{		
		valid = processNextIntParam(line, lineNum, &currInd, dataImage) &&
				handleComma(line, lineNum, &currInd) &&
				processLastStrParam(line, lineNum, currInd, dataImage);
				
	} /* if it's a struct directive line */		
	
	return valid;
}			

/*
 * processOperationPassI: Process an operation line (first pass) if an error 
 * detected, otherwise returns TRUE.  
 */ 			
Boolean processOperationPassI(char *line, int lineNum, MemoryImage *codeImage, 
                              Boolean labelFlag, char *label,
                              Symbol **symbolsTable){
	struct Instruction inst; /* the instruction of the line */
	Boolean valid = TRUE; /* indicates if an error detected in the line */
	
	if(labelFlag == TRUE){
		valid = insertSymbol(lineNum, label, codeImage->counter, CODE_SYMBOL, 
		                     FALSE, symbolsTable);
	} /* if the line defines a label */
	
	/* the processing  is terminated if detected an error */
	if(valid == TRUE){
		valid = getInstruction(&inst, line, lineNum);
	}
	
	if(valid == TRUE){
		/* encodes the first word for the line, inserts it to the code image 
		 * and updates IC */
		codeImage->content[codeImage->counter++] = 
			inst.opcode << OPCODE_IND | inst.srcAddrMode << SRC_IND | 
			inst.destAddrMode << DEST_IND;
	
		if(inst.operandsNum != 0){
			if(inst.srcAddrMode == DIRECT_REG && inst.destAddrMode == DIRECT_REG){
		 		codeImage->content[codeImage->counter++] = 
		 			getReservedKeyword(inst.srcName, REGISTER) << OPCODE_IND | 
		 			getReservedKeyword(inst.destName, REGISTER) << DEST_IND;
		 	} /* if its an instruction with two operands of type 
		 	   * direct-register */
		 	else{
			 	if(inst.operandsNum == 2){
			 		/* processing of source operand */
			 		valid = processOperandPassI(lineNum, inst.srcName, 
			 		        inst.srcAddrMode, OPCODE_IND, codeImage);
			 	} /* if the instruction contains two operands */
			 	
			 	/* the processing  is terminated if detected an error */
			 	if(valid == TRUE){
			 		/* processing of destination operand */
				 	valid = processOperandPassI(lineNum, inst.destName, 
				 	                            inst.destAddrMode,  
				 	                            DEST_IND, codeImage);
				}
		 	}                           
		} /* if the instruction contains an operand */
	} 	                           

	return valid;
}

/*
 * processOperandPassI: Process an oparand of an operation line (first pass) 
 * if an error detected, otherwise returns TRUE.  
 */ 
Boolean processOperandPassI(int lineNum, char *name, int addressingMode, 
 	                        int directRegInd, MemoryImage *codeImage){   
 	/* encoded operand (binary) = operand value << startInd */                                       
	int startInd; 
	long operandVal;
	Boolean valid = TRUE; /* indicates if an error detected in the line */
	
	if(addressingMode == DIRECT || addressingMode == STRUCT_ACCESS){
		codeImage->counter++;
	} /* if the addressing of the operand is direct/struct-access */
	
	if(addressingMode != DIRECT){
		/* updates startInd for the addressing mode */	
		startInd = addressingMode == DIRECT_REG ? directRegInd : ARE_BITS_NUM;
	
		if(addressingMode == IMMEDIATE){
			/* updates the value of the operand if it's valid */
			valid = convertToInt(lineNum, &name[1], &operandVal, IMMEDIATE_MIN, 
						         IMMEDIATE_MAX);
		} /* if the addressing of the operand is immediate */	
		else if(addressingMode == STRUCT_ACCESS){
			if(strlen(name) >= 2 && name[strlen(name) - 2] == '.' &&
			   (name[strlen(name) - 1] == '1' || 
				name[strlen(name) - 1] == '2')){
				/* updates the value of the operand */
				operandVal = name[strlen(name) - 1] - '0';
			} /* if the given field of the struct is valid */
			else{
				printf("line %d: Error: Illegal struct field.\n", lineNum);
				valid = FALSE;   
			}
		} /* if the addressing of the operand is struct-access */
		else{
			operandVal = getReservedKeyword(name, REGISTER);
		} /* if the addressing of the operand is direct-register */
	
		codeImage->content[codeImage->counter++] = operandVal << startInd;	
	} /* if the addressing of the operand isn't direct */

	return valid;	
}

/*
 * processNextIntParam: Process an integer parameter of a directive line. 
 * Returns FALSE if an error detected, otherwise returns TRUE.  
 */ 
Boolean processNextIntParam(char *line, int lineNum, int *currInd,
                            MemoryImage *dataImage){
    long integer; /* the converted integer */
	Boolean valid = TRUE; /* indicates if an error detected in the line */
	char strValue[MAX_LINE_LEN]; /* the integer as a string */
	int tempInd = *currInd; /* the first index of the integer in line */
	
	/* updates strValue */
	getNextToken(line, &tempInd, strValue);
	
	/* updates integer if the value is valud */
	valid = convertToInt(lineNum, strValue, &integer, WORD_MIN_VAL, 
	                     WORD_MAX_VAL);
	/* counts the word of the integer */
	if(valid == TRUE){
		dataImage->content[dataImage->counter++] = integer;   
	} 
	
	/* if didn't detect errors, updates the current index to the start of the 
	 * first token after the integer (skips the integer and white 
	 * characters */
	if(valid == TRUE){
		*currInd = tempInd;
	} 
	     
	return valid;                   
}

/*
 * convertToInt: Converts an integer as a string to long (parameter of a 
 * directive line/operand of an operation line). Returns FALSE if the value 
 * isn't valid, otherwise returns TRUE.  
 */ 
Boolean convertToInt(int lineNum, char *str, long *integer, int minValue, 
                     int maxValue){
	int i;
	Boolean valid = TRUE; /* indicates if an error detected in the line */
	
	if(str[strlen(str) - 1] == '+' || str[strlen(str) - 1] == '-'){
		printf("line %d: Error: Illegal integer value.\n", lineNum);
		valid = FALSE;
	} /* added to detect if the integer is '+' or '-' (not an integer..) */
	else{
		/* checks if the integer is valid and updates valid if needed */
		for (i = (str[0] == '+' || str[0] == '-') ? 1 : 0; str[i]; i++){
			if (!isdigit(str[i])){
				printf("line %d: Error: Illegal integer value.\n", lineNum);
				valid = FALSE;
				break;
			}
		} 
		
		/* the value will be converted only if errors wasn't detected to this
		   point */
		if(valid == TRUE){
			*integer = strtol(str, NULL, 10); /* converts to an integer */

			if(*integer < minValue){
				printf("line %d: Error: Too small value of integer.\n", 
				       lineNum);
				valid = FALSE;
			} /* if the integer is too small */
			else if(*integer > maxValue){
				printf("line %d: Error: Too large value of integer.\n", 
				       lineNum);
				valid = FALSE;
			} /* if the integer is too big */
		}
	}
	
	return valid;
}

/*
 * processLastStrParam: Process a string parameter of a directive line.
 * Returns FALSE if detected an error, otherwise returns TRUE.  
 */ 
Boolean processLastStrParam(char *line, int lineNum, int startInd, 
                            MemoryImage *dataImage){
    int i;
    Boolean valid = TRUE; /* indicates if an error detected in the line */
    char str[MAX_LINE_LEN]; /* the string without the quotation marks */
    int currInd = startInd;
    
    if(line[currInd] != '"'){
		printf("line %d: Error: Missing quotation mark.\n", lineNum);
		valid = FALSE;
	} /* if there's a missing opening quotation mark */
	else{
		currInd++; /* skips the '"' of the start */
		
		/* updates the string */
		for(i = 0; line[currInd] && line[currInd] != '"'; 
			str[i++] = line[currInd++]);
		
		 str[i] = '\0';
		
		if(line[currInd] != '"'){
			printf("line %d: Error: Missing quotation mark.\n", lineNum);
			valid = FALSE;
		} /* if there's a missing closing quotation mark */
		else{
			currInd++; /* skips the '"' of the end */
	
			skipWhiteChars(line, &currInd); /* skips white characters */
			
			EXTRANEOUS_TEXT(line[currInd], lineNum, valid)
	
			if(valid == TRUE){	
				for(i = 0; str[i]; i++){
					/* adds and counts the new string (updates the data 
					   image) */
					dataImage->content[dataImage->counter++] = str[i];
				}

				dataImage->content[dataImage->counter++] = '\0';
			} /* if there isn't extraneous text after the string */
		}
	}
	
	return valid;
}	
