#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "preprocessor.h"

/*
 * filePreprocessing: Executes the preprocessing of a file.
 */
void filePreprocessing(FILE *srcFile, FILE *expandedSrcFile){
	char token[MAX_LINE_LEN]; /* temporary token */
	char macroName[MAX_LINE_LEN]; /* temporary macro name */
	struct macro *tempMacro; /* temporary macro */
	int currInd; /* the current index in line */
	Boolean macroFlag = FALSE; /* indicates if the current line is within a
								  macro definition */
	
	size_t maxLen = MAX_LINE_LEN; /* the memory size alocated for the line */
	char *line = mallocWithCheck(maxLen); /* the current line */
	char *macroContent; /* the content of a macro */ 
	int filePos = 0; /* the position of stream (strart of the current line) */
	
	while(fgets(line, MAX_LINE_LEN, srcFile)){
		/* gets the current line */
		while(!strchr(line, '\n') && !feof(srcFile)){
			line = reallocWithCheck(line, maxLen += MAX_LINE_LEN);
			fseek(srcFile, filePos, SEEK_SET);
			fgets(line, maxLen, srcFile);	
		}

		currInd = 0; /* initalizes the index for the line */
		getNextToken(line, &currInd, token);
		
		if(macroFlag){
			if(!strcmp(token, "endmacro") && !line[currInd]){
				insertMacro(macroName, macroContent);
				macroFlag = FALSE;
				free(macroContent);
			} /* if it's the last line of a macro definition */
			else{
				/* adds the current line to the macro content */
				macroContent = reallocWithCheck(macroContent, 
				               strlen(macroContent) + strlen(line) + 1);
				strcat(macroContent, line);
			}  /* if the current line is a part of the content of a macro */
		} /* if the current line is within a macro definition */
		else{
			if((tempMacro = searchMacro(token)) != NULL){
				fprintf(expandedSrcFile, "%s", tempMacro->content);
			} /* if it's a line with the name of a defined macro */
			else if(!strcmp(token, "macro")){
				macroFlag = TRUE;
				getNextToken(line, &currInd, macroName);
				macroContent = mallocWithCheck(MAX_LINE_LEN);
				macroContent[0] = '\0';
			} /* if it's the first line of a macro definition */
			else{
				fprintf(expandedSrcFile, "%s", line);
			} /* If the line has nothing to do with macros */
		}
		
		filePos = ftell(srcFile);
	}
	
	free(line);
	clearHashTable();
}
