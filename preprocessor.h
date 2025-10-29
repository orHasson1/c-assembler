#ifndef _PREPROCESSOR_H
#define _PREPROCESSOR_H
#include "macrosTable.h"
#include "globals.h"
#include "utils.h" 

/**
 * Executes the preprocessing of a file.
 * @param srcFile The source file
 * @param expandedSrcFile The expanded source file (will be updated by the
 * function)
 */	
void filePreprocessing(FILE *srcFile, FILE *expandedSrcFile);
#endif
