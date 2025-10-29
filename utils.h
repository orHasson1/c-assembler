/* Contains general-purpose functions and macros to handle common syntax errors 
 * of an assembly line. */
#ifndef _UTILS_H
#define _UTILS_H
#include "globals.h"

/**
 * Returns a pointer to space for an object of size size, or exits the program
 * if the request cannot be satisfied.
 * @param size The required size
 * @return A pointer to the allocated space
 */	
void *mallocWithCheck(size_t size);

/**
 * Changes the size of the object pointed to by ptr to size, or exits the 
 * program if the request cannot be satisfied. The content will be changed
 * to the minimum of the old and new size. 
 * @param ptr The pointer
 * @param size The required size
 * @return A pointer to the new space
 */	
void *reallocWithCheck(void *ptr, size_t size);

/**
 * Updates currInd to the next index in line containing a non-white character if
 * the character in currInd is a white character.
 * @param line The line
 * @param currInd The value of the current index of line
 */	
void skipWhiteChars(char *line, int *currInd);

/**
 * Changes the value of token to the next token from value to the end of line
 * and, terminated with '\0', and updates lineInd to the next index in line 
 * containing a non-white character (start of the next token or the end of 
 * the line). 
 * @param line The line
 * @param lineInd The value of the current index of a character in line
 * @param token The token
 */	
void getNextToken(char *line, int *lineInd, char *token);

/**
 * If the character in index currInd in line is a comma and there's a token 
 * after it (not a comma), updates currInd to the first index of it and returns 
 * TRUE, otherwise prints a relevant error message and returns FALSE. 
 * @param line The line
 * @param lineNum The number of the given line
 * @param currInd The current index of line
 * @return TRUE if the attempt succeeded, otherwise FALSE
 */	
Boolean handleComma(char *line, int lineNum, int *currInd);

/**
 * Duplicates the string pointed to by ptr, or exits the program if the request 
 * cannot be satisfied.
 * @param ptr The pointer
 * @return A pointer to the string pointed to by ptr
 */	
char *strDuplicate(char *str);

/**
 * Checks if the line line starts with a label.
 * @param line The line
 * @return TRUE if there is a label at the start of line, otherwise FALSE.
 */	
Boolean labeledLine(char *line);

#endif
