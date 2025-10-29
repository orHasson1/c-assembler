#ifndef _OPERATIONS_H
#define _OPERATIONS_H
#include "globals.h"

/* represents an operation line */
typedef struct Instruction{ 
	int opcode; /* the opcode of the operation */
	char srcName[MAX_LINE_LEN]; /* the name of the source operand */
	char destName[MAX_LINE_LEN]; /* the name of the destination operand */
	int srcAddrMode; /* the addressing mode of the source operand */
	int destAddrMode; /* the addressing mode of the destination operand */
	int operandsNum; /* the correct number of operands for the instruction */
} Instruction;

/** 
 * Receives an operation line and an instruction variable and updates the fields
 * of it for the line.
 * @param inst The instruction to update
 * @param line The operation line 
 * @param lineNum The number of the line 
 * @return TRUE if the operation line is valid, otherwise FALSE
 */	
Boolean getInstruction(struct Instruction *inst, char *line, int lineNum);

#endif
