/* Contains the relevant functions for reserved words. */
#ifndef _RESERVEDWORDS_H
#define _RESERVEDWORDS_H
#include "globals.h"

/**
 * Returns a value represents a keyword of a given type or -1 if there isn't
 * such a value of the given type.
 * @param str The keyword as a string.
 * @param type The type of the keyword (sould be a value from enum 
 * ReservedWordsType).
 * @return A value representation of the keyword or -1.
 */	
int getReservedKeyword(char *str, int type);

/**
 * Checks if the given string is a reserved keyword.
 * @param str The string.
 * @return TRUE if the string is a reserved word, otherwise FALSE.
 */	
Boolean isReservedKeyword(char *str);

#endif
