#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include "symbolsTable.h"
#include "utils.h"
#include "reservedWords.h"

/* declaration of a function used only within symbolsTable.c */

/*
 * isLegalLabel: Checks if the given label is a legal label.
 */	 
Boolean isLegalLabel(int lineNum, char *label);

/*
 * insertSymbol: Insert a new symbol to the table and return TRUE, or returns 
 * FALSE if the request cannot be satisfied.
 */
Boolean insertSymbol(int lineNum, char *name, int value, int type, 
                     Boolean isEntry, Symbol **symbolsTable){ 
    /* the new symbol */                                 
	struct Symbol *newSymbol = searchSymbol(name, symbolsTable);
	Boolean valid = TRUE; /* indicates success */
	
	if(newSymbol != NULL && !(type == EXTERNAL_SYMBOL && 
	   newSymbol->type == EXTERNAL_SYMBOL)){
		printf("line %d: Error: The given label is already defined.\n", lineNum); 
	   	valid = FALSE;
	} /* if a symbol with the given name is already in the symbols table
	     (only an external symbol can be added multiple times to the table) */    
	else if(!isLegalLabel(lineNum, name)){
		valid = FALSE;
	} /* if the given name for the new symbol is invalid */
	else{
		newSymbol = mallocWithCheck(sizeof(*newSymbol));
		
		/* updates the fields of the new symbol */
		newSymbol->name = strDuplicate(name);
		newSymbol->value = value;
		newSymbol->type = type; 
		newSymbol->isEntry = isEntry; 
		
		newSymbol->next = *symbolsTable;
		*symbolsTable = newSymbol;
	} /* adds the new symbol to the table */

    return valid;
}

/*
 * searchSymbol: Searches for a symbol with the name name in the symbols table 
 * and returns it if found, otherwise returns NULL.
 */
struct Symbol *searchSymbol(char *name, Symbol **symbolsTable){
    struct Symbol *currSymbol = NULL; /* a temporary symbol */
    
    for(currSymbol = *symbolsTable; currSymbol != NULL; 
        currSymbol = currSymbol->next){
        if (strcmp(name, currSymbol->name) == 0){
            break;
        } /* if found */
    }
    
    return currSymbol;
}

/*
 * increaseValues: Increases the value of all the symbols of a specific type by 
 * a given value.
 */
void increaseValues(int type, int addition, Symbol **symbolsTable){
	struct Symbol *currSymbol; /* a temporary symbol */
	
    for(currSymbol = *symbolsTable; currSymbol != NULL; 
        currSymbol = currSymbol->next){

     	if(currSymbol->type == type){
     		currSymbol->value += addition;
     	} /* if the current symbol is of the specific type */ 
    }
}

/*
 * clearSymbolsTable: Clears the symbols table.
 */
void clearSymbolsTable(Symbol **symbolsTable){
	struct Symbol *currSymbol = *symbolsTable; /* the current symbol */
	struct Symbol *nextSymbol; /* the next symbol */
	
	while(currSymbol != NULL){
		nextSymbol = currSymbol->next; /* updates the next symbol */
		
		/* erases the current symbol */
		free(currSymbol->name);
		free(currSymbol);
		
		currSymbol = nextSymbol; /* set the next symbol to be the current */
	}
	
	*symbolsTable = NULL;
}

/*
 * getNextExtern: Searches the first external symbol in the symbols table from a 
 * startSymbol to the end.
 */
struct Symbol *getNextExtern(Symbol **startSymbol){
    struct Symbol *currSymbol = NULL; /* the current symbol */
    
    for(currSymbol = *startSymbol; currSymbol != NULL; 
        currSymbol = currSymbol->next){
        if(currSymbol->type == EXTERNAL_SYMBOL){
            break;
        } /* if found */
    }
    
    return currSymbol;
}

/*
 * getNextEntry: Searches the first entry symbol in the symbols table from a 
 * startSymbol to the end.
 */
struct Symbol *getNextEntry(Symbol **startSymbol){
    struct Symbol *currSymbol; /* the current symbol */
    
    for(currSymbol = *startSymbol; currSymbol != NULL; 
        currSymbol = currSymbol->next){
        if (currSymbol->isEntry == TRUE){
           break;
        } /* if found */
    }
    
    return currSymbol;
}

/*
 * isLegalLabel: Checks if the given label is a legal label.
 */
Boolean isLegalLabel(int lineNum, char *label){
	Boolean valid = TRUE; /* indicates whether the label is valid of not */
	int i;
	
	if(label[0] == '\0'){
		printf("line %d: Error: Missing label name.\n", lineNum);
		valid = FALSE;
	} /* if the label is empty */
	else if(isReservedKeyword(label)){
		printf("line %d: Error: Label name is a reserved keyword.\n", lineNum);
		valid = FALSE;
	} /* if the label is a reserved word */
	else if(!isalpha(label[0])){
		printf("line %d: Error: ", lineNum);
		printf("The first character of the label name is non-alphabetic.\n");
		valid = FALSE;
	} /* if the first character of the label isn't a letter */
	else if(strlen(label) > MAX_LABEL_LEN){
		printf("line %d: Error: Too long label name.\n", lineNum);
		valid = FALSE;
	} /* if the length of the label is greater than 30 */
	else{
		for(i = 0; label[i] != '\0'; i++){
			if(!isalnum(label[i])){
				printf("line %d: Error: ", lineNum);
				printf("Label name contains a non-alphanumeric character.\n");
				valid = FALSE;
				break;
			} /* if the label contains a non-alphanumeric character */
		} 
	} 
	
	return valid;
}
