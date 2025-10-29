/* Implements the symbol table of the assembler. */
#ifndef _SYMBOLSTABLE_H
#define _SYMBOLSTABLE_H
#include "globals.h"
#define MAX_LABEL_LEN 30 /* the maximal length of a label */

/* indicates the type of a symbol */
enum SymbolType{ CODE_SYMBOL, DATA_SYMBOL, EXTERNAL_SYMBOL };	

/* a symbol in the symbols table */
typedef struct Symbol{
	char *name; /* the name of the symbol */
	int value; /* the address of the symbol */
	int type; /* the type of the symbol */
	struct Symbol *next; /* the next symbol in the symbols table */
	Boolean isEntry; /* TRUE if it's an entry symbol, otherwise FALSE */
} Symbol;

/**
 * Insert a new symbol to the table and return TRUE, or returns FALSE if the
 * request cannot be satisfied.
 * @param lineNum The number of the line contains the definition of the symbol 
 * @param name The name of the new symbol 
 * @param value The address of the new symbol
 * @param type The type of the new symbol
 * @param isEntry TRUE if the new symbol defined as entry, otherwise FALSE
 * @param symbolsTable The symbol table that the new symbol should be added to
 * @return FALSE if the addition of the symbol is invalid, otherwise TRUE
 */	
Boolean insertSymbol(int lineNum, char *name, int value, int type, 
                     Boolean isEntry, Symbol **symbolsTable);
                     
/**
 * Searches for a symbol with the name name in the symbols table and returns it 
 * if found, otherwise returns NULL.
 * @param name The name of the searched symbol 
 * @param symbolsTable The symbols table
 * @return The symbol with the name name in the symbol table or NULL if there
 * isn't a symbol with the given name in the table
 */	                     
struct Symbol *searchSymbol(char *name, Symbol **symbolsTable);

/**
 * Increases the value of all the symbols of a specific type by a given value.
 * @param type The specific type 
 * @param addition The given value 
 * @param symbolsTable The symbols table
 */	 
void increaseValues(int type, int addition, Symbol **symbolsTable);

/**
 * Clears the symbols table.
 * @param symbolsTable The symbols table
 */	 
void clearSymbolsTable(Symbol **symbolsTable);

/**
 * Searches the first external symbol in the symbols table from a startSymbol 
 * to the end.
 * @param startSymbol The symbol to start the search from
 * @return The found external symbol or NULL if it was't found
 */	 
struct Symbol *getNextExtern(Symbol **startSymbol);

/**
 * Searches the first entry symbol in the symbols table from a startSymbol 
 * to the end.
 * @param startSymbol The symbol to start the search from
 * @return The found entry symbol or NULL if it was't found
 */	
struct Symbol *getNextEntry(Symbol **startSymbol);

#endif
