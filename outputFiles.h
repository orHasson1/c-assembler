#ifndef _OUTPUTFILES_H
#define _OUTPUTFILES_H
#include "globals.h"
#include "utils.h"
#include "preprocessor.h"
#include "symbolsTable.h"
#include "memoryImage.h"

/**
 * Opens the named file with the given name extention (starts with a dot)
 * and returns a steam, or NULL if the attempt fails. The valid values for mode
 * are those of the function fopen of the standard library <stdio.h>.
 * @param name The name of the file
 * @param extension The file extantion (for example: ".ob")
 * @param mode The mode
 * @return A stream
 */	
FILE *openFile(char *name, char *extension, char *mode);

/**
 * Expends the source file.
 * @param fileName The name of the file to expend
 * @return TRUE if the operation succeeded, otherwise returns FALSE.
 */	
Boolean expandSourceFile(char *fileName);

/**
 * Creates an object file.
 * @param fileName The name of the file
 * @param codeImage The updated code image after the first and the second passes
 * @param dateImage The updated data image after the first and the second passes
 */	
void makeObjectFile(char *fileName, MemoryImage *codeImage, 
                    MemoryImage *dataImage); 
                    
/**
 * Creates an external file for the updated symbols table only if it comtains 
 * an external symbol.
 * @param fileName The name of the file
 * @param symbolsTable the symbols table.
 */	
void makeExternFile(char *fileName, Symbol **c);

/**
 * Creates an entry file for the updated symbols table only if it comtains 
 * an entry symbol.
 * @param fileName The name of the file
 * @param symbolsTable the symbols table.
 */	
void makeEntryFile(char *fileName, Symbol **symbolsTable);  

# endif
