#ifndef _MACROSTABLE_H
#define _MACROSTABLE_H
#define HASH_SIZE 101
#include "utils.h"

typedef struct macro{		/* table entry: */
	char *name;			/* defined name */	
	char *content; 		/* replacement text */
	struct macro *next; /* next entry in chain */
} macro;

/**
 * Search for macroName in hashTable
 * @param macroName The name of the macro
 * @return The macro or NULL if it isn't in the table
 */
struct macro *searchMacro(char *macroName);

/**
 * Adds a macro to the table
 * @param name The name of the macro
 * @param content The content of the macro
 * @return The added macro
 */
struct macro *insertMacro(char *name, char *content);

/**
 * Clears the macros table.
 */
void clearHashTable();

#endif
