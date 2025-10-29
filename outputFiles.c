#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "outputFiles.h"

#define BASE 32 /* the base */
#define MASK 1023 /* mask for 10 bits */
#define WORD_SIZE 2 /* the size of a word of base 32 in the output files */

/* declarations of functions used only within outputFiles.c */

void printMemImage(FILE *file, MemoryImage *memImage, int *nextAddr);
                                 
void convertToBase32(long value, char *converted);

/*
 * openFile: Opens the named file with the given name extention (starts with a 
 * dot) and returns a steam, or NULL if the attempt fails. The valid values for 
 * mode are those of the function fopen of the standard library <stdio.h>.
 */
FILE *openFile(char *name, char *extension, char *mode){
	/* the name of the file + the name extention (for example "f.ob") */
	char *fullFileName = mallocWithCheck(strlen(name) + strlen(extension) + 1);
	FILE *file; /* the new file */
	
	/* upldates fullFileName */
	strcpy(fullFileName, name);
	strcat(fullFileName, extension);
	                
	if((file = fopen(fullFileName, mode)) == NULL){
		printf(" Error: Cannot open file %s.\n", fullFileName);
	} /* if the file opening failed */
	
	free(fullFileName);
	return file;	
}

/*
 * expandSourceFile: Creates an expanded source file.  
 */ 
Boolean expandSourceFile(char *fileName){
	FILE *srcFile, *expandedSrcFile; /* the source and expendad files */
	Boolean success = TRUE; /* indicates if an error detected */
	
	if((srcFile = openFile(fileName, ".as", "r")) == NULL){
		success = FALSE;
	}
	else if((expandedSrcFile = openFile(fileName, ".am", "w")) == NULL){
		success = FALSE;
		fclose(srcFile);
	} /* if the file opening failed */
	else{
		/* if no error occurred expands the source file and closes the source 
		 * and the expanded file */
		filePreprocessing(srcFile, expandedSrcFile);
		fclose(expandedSrcFile);
		fclose(srcFile);
	}

	return success;
} 
  
/*
 * makeObjectFile: Creates an object file.  
 */              
void makeObjectFile(char *fileName, MemoryImage *codeImage, 
                    MemoryImage *dataImage){
	FILE *objectFile; /* the object file */
	int currAddr = RESERVED_ADDR; /* the address of the current printed value */
	/* the IC and DC in base 32 */
	char IC[WORD_SIZE + 1], DC[WORD_SIZE + 1];
	
	printf("Creates Object File\n");
	objectFile = openFile(fileName, ".ob", "w");
	
	if(objectFile != NULL){
		/* prints IC and DC in base 32 to the object file */
		convertToBase32(codeImage->counter, IC);
		convertToBase32(dataImage->counter, DC);
		fprintf(objectFile, "%s %s\n", IC, DC);
		
		/* prints the memory image to the object file */
		printMemImage(objectFile, codeImage, &currAddr);
		printMemImage(objectFile, dataImage, &currAddr);
		
		fclose(objectFile);
	}
}

/* printMemImage: Prints the addresses and values of a given memory image 
 * to a given file. The addresses are in sequence and start from nextAddr.
 * nextAddr will be updated to the address after the last printed address.
 */
void printMemImage(FILE *file, MemoryImage *memImage, int *nextAddr){
    char address[WORD_SIZE + 1]; /* temporary address in base 32 */
    char value[WORD_SIZE + 1]; /* temporary image word in base 32 */
	int i;
	
	for(i = 0; i < memImage->counter; i++){
		convertToBase32(*nextAddr, address);
		convertToBase32(memImage->content[i], value);
		fprintf(file, "%s %s\n", address, value);
		
		(*nextAddr)++;
	}
}

/*
 * makeExternFile: Creates an external file for the updated symbols table only 
 * if it comtains an external symbol.
 */
void makeExternFile(char *fileName, Symbol **symbolsTable){
	/* temporary entry symbol in the symbols table */
	Symbol *currSymbol = getNextExtern(symbolsTable);
	FILE *externFile; /* the external file */
	char symbolVal[WORD_SIZE + 1]; /* temporary symbol value in base 32 */
	
	if(currSymbol != NULL){
		printf("Creates External File\n");
		
		if((externFile = openFile(fileName, ".ext", "w")) != NULL){
			do{
				convertToBase32(currSymbol->value, symbolVal);
				fprintf(externFile, "%s %s\n", currSymbol->name, symbolVal);
				currSymbol = currSymbol->next;
			} while((currSymbol = getNextExtern(&currSymbol)) != NULL);
	
			fclose(externFile);
		}
	}
}

/*
 * makeEntryFile: Creates an entry file for the updated symbols table only if it
 * comtains an entry symbol.
 */
void makeEntryFile(char *fileName, Symbol **symbolsTable){	
	/* temporary entry symbol in the symbols table */
	Symbol *currSymbol = getNextEntry(symbolsTable);
	FILE *entryFile; /* the entry file */
	char symbolVal[WORD_SIZE + 1]; /* temporary symbol value in base 32 */
	
	if(currSymbol != NULL){
		printf("Creates Entry File\n");
		
		if((entryFile = openFile(fileName, ".ent", "w")) != NULL){
			do{
				convertToBase32(currSymbol->value, symbolVal);
				fprintf(entryFile, "%s %s\n", currSymbol->name, symbolVal);
				currSymbol = currSymbol->next;
			} while((currSymbol = getNextEntry(&currSymbol)) != NULL);
	
			fclose(entryFile);
		}
	}
}

/*
 * convertToBase32: Converts the given value for base 32 and puts the converted
 * value in converted.
 */
void convertToBase32(long value, char *converted){
	/* the digits of base 32 by order ('!' is 1, '@' is 2 etc.) */
	const char base32[] = {'!', '@', '#', '$', '%', '^', '&', '*', '<', '>', 
	                       'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 
	                       'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't',
	                       'u', 'v'};
	                       
	ldiv_t div = ldiv(value & MASK, BASE);
	 
	/* updates the converted word */
	converted[0] = base32[div.quot];
	converted[1] = base32[div.rem];
	converted[2] = '\0';
}
