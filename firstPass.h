/* First pass execution function. */
#ifndef _FIRSTPASS_H
#define _FIRSTPASS_H
#include "globals.h"
#include "symbolsTable.h"
#include "memoryImage.h"
#include "utils.h"

/**
 * Executes the first pass of the assembler.
 * @param codeImage The code image of the assembler
 * @param dataImage The data image of the assembler
 * @param symbolsTable The symbols table of the assembler
 * @param expandedSrcFile the processed file after the macros extension (after
   the preprocessing of the assembler)
   @return TRUE if discovered an error during the pass, otherwise false
 */	
Boolean executePassI(MemoryImage *codeImage, MemoryImage *dataImage, 
                     Symbol **symbolsTable, FILE **expandedSrcFile);

#endif
