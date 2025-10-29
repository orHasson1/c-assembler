#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

/* 
 * mallocWithCheck: Returns a pointer to space for an object of size size, or 
 * exits the program if the request cannot be satisfied.
 */
void *mallocWithCheck(size_t size){
	void *ptr = malloc(size); /* a temporary pointer */ 
	
	if(ptr == NULL){
		printf("Error: Memory allocation failed.\n");
		exit(1);
	} /* if the memory allocation failed */
	
	return ptr;
}

/*
 * reallocWithCheck: Changes the size of the object pointed to by ptr to size, 
 * or exits the program if the request cannot be satisfied. The content will
 * be changed to the minimum of the old and new size. 
 */ 
void *reallocWithCheck(void *ptr, size_t size){
	ptr = realloc(ptr, size);
		
	if (ptr == NULL){
		printf("Error: Memory allocation failed.\n");
		exit(1);
	} /* if the memory allocation failed */
	
	return ptr;
}

/*
 * skipWhiteChars: Updates currInd to the next index in line containing a 
 * non-white character if the character in currInd is a white character.  
 */      
void skipWhiteChars(char *line, int *currInd){
	/* updates currInd */
	for(; line[*currInd] != '\0' && isspace(line[*currInd]); (*currInd)++);
}

/*
 * getNextToken: Changes the value of token to the next token from value to the 
 * end of line and, terminated with '\0', and updates lineInd to the next index 
 * in line  containing a non-white character (start of the next token or the end
 * of the line). 
 */  
void getNextToken(char *line, int *lineInd, char *token){
	int tokenInd; /* the index of the current character of token */
	
	/* if line[lineInd] is a white character updates lineInd to the next 
	   index of a non-white character */
	skipWhiteChars(line, lineInd);
	
	/* copies the next token in line to token */
	for(tokenInd = 0; line[*lineInd] != '\0' && !isspace(line[*lineInd]) &&
	    line[*lineInd] != ','; token[tokenInd++] = line[(*lineInd)++]);
    
    token[tokenInd] = '\0'; /* terminates token by '\0' */
    skipWhiteChars(line, lineInd); /* updates lineInd */ 
}

/*
 * handleComma: If the character in index currInd in line is a comma and theres 
 * a token after it (not a comma), updates  currInd to the frst index of it and 
 * retruns TRUE. Otherwise prints a relevant error message and returns FALSE. 
 */
Boolean handleComma(char *line, int lineNum, int *currInd){
	Boolean valid = TRUE; /* success flag */
	int tempInd = *currInd; /* temporary index in the line */
	
	/* checks for a missing comma in line */
	MISSING_COMMA(line[tempInd], lineNum, valid)
	
	if(valid == TRUE){
		/* updates tempInd to the start index of the next token 
		 * after the comma */
		tempInd++;	
		skipWhiteChars(line, &tempInd); 
	
		/* checks for consecutive commas */
		CONSECUTIVE_COMMAS(line[tempInd], lineNum, valid)
		
		if(valid == TRUE){
			/* checks for a missing value after the comma */
			MISSING_VALUE(line[tempInd], lineNum, valid)
		}
	} /* if the index commaInd in line contains a comma */
	
	/* if didn't detect errors, updates the current index to the start of the 
	 * first token after the comma */
	if(valid == TRUE){
		*currInd = tempInd;
	} 
	
	return valid;
}

/*
 * strDuplicate: Duplicates the string pointed to by ptr, or exits the program 
 * if the request cannot be satisfied.
 */
char *strDuplicate(char *str){
	char *strCopy; /* the duplication */
	
	strCopy = mallocWithCheck(strlen(str) + 1);
	strcpy(strCopy, str);
	
	return strCopy;
}

/*
 * labeledLine: Checks if the line line starts with a label.
 */
Boolean labeledLine(char *line){
	int i;
	
	for(i = 0; line[i] != '\0' && !isspace(line[i]) && line[i] != ':'; i++);
	
	return line[i] == ':' ? TRUE : FALSE;
}
