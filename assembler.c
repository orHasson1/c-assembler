#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "globals.h"
#include "symbolsTable.h"
#include "memoryImage.h"
#include "outputFiles.h"
#include "firstPass.h"
#include "secondPass.h"

/* declarations of a function used only within assembler.c */  
void processFile(char *fileName);
                                                           
int main(int argc, char *argv[]){
	int i;
	
	if(argc == 1){
		printf("Error: Missing argument. No input file given.\n");
		exit(1);
	}
	
	for (i = 1; i < argc; i++){	
		processFile(argv[i]);	
	} 
	
	return 0;
}

/* processFile: Process a source file. Creates an expanded source file, object 
 * file and entry and extern file if needed. The processing is terminated in 
 * each stage if detected an error. */
void processFile(char *fileName){
	Symbol *symbolsTable = NULL; /* symbols table */
	MemoryImage codeImage, dataImage; /* the code and data images */
	FILE *expandedSrcFile; /* the expanded source file */
	Boolean valid = TRUE; /* indicates errors */
	
	printf("\nProcessed file: %s\n", fileName);
	valid = expandSourceFile(fileName); 
	
	if(valid == TRUE){
		printf("Executes Preprocessing\n");
		expandedSrcFile = openFile(fileName, ".am", "r");
		valid = expandedSrcFile == NULL ? FALSE : TRUE;
		
		if(valid == TRUE){
			/* executes the first and the second pass */
			valid = executePassI(&codeImage, &dataImage, &symbolsTable, 
			                     &expandedSrcFile) &&
			        executePassII(&codeImage, &dataImage, &symbolsTable, 
			                      &expandedSrcFile);
			        
			if(valid == TRUE){
				/* creates an object file and external and entry file only if
				   needed */
				makeObjectFile(fileName, &codeImage, &dataImage);
				makeExternFile(fileName, &symbolsTable);
				makeEntryFile(fileName, &symbolsTable);
			}	        
		}
	}
}
