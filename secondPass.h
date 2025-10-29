/* Second pass execution function. */
#ifndef _SECONDPASS_H
#define _SECONDPASS_H
#include "globals.h"
#include "symbolsTable.h"
#include "memoryImage.h"
#include "utils.h"

/**
 * Executes the second pass of the assembler. Assumes that the assembler
 * already executed the first pass and detected no errors
 * @param codeImage The code image of the assembler
 * @param dataImage The data image of the assembler
 * @param symbolsTable The symbols table of the assembler
 * @param expandedSrcFile The processed file after the macros extension 
   @return TRUE if discovered an error during the pass, otherwise FALSE
 */	
Boolean executePassII(MemoryImage *codeImage, MemoryImage *dataImage, 
                      Symbol **symbolsTable, FILE **expendedSrcFile);
#endif
