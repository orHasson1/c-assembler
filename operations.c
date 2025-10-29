#include <stdio.h>
#include <string.h>
#include "globals.h"
#include "utils.h"
#include "reservedWords.h"
#include "operations.h"

/* declarations of functions used only within operations.c */
Boolean setOperands(char *line, int lineNum, struct Instruction *inst,
                    int operandsStartInd);
                    
Boolean setSrcOperand(char *line, int lineNum, struct Instruction *inst,
                       int *currInd);
                       
Boolean setDestOperand(char *line, int lineNum, struct Instruction *inst,
                        int destStartInd);
                                          
int getOperandsNum(int opcode);

int getAddressingMode(char *str);

/* 
 * getInstruction: Receives an operation line and an instruction variable 
 * and updates the fields of it for the line.
 */	
Boolean getInstruction(struct Instruction *inst, char *line, int lineNum){
	int currInd = 0; /* the current index in line */
	char operation[MAX_LINE_LEN + 1]; /* the name of the operation */
	Boolean valid = TRUE; /* indicates errors */
	
	/* initialize the addressing modes of the operands to zero */
	inst->srcAddrMode = 0;
	inst->destAddrMode = 0;
	
	/* gets the name of the operation */
	getNextToken(line, &currInd, operation); 
	
	/* checks for invalid comma after the operation name */
	INVALID_COMMA(line[currInd], lineNum, valid);
	
	if(valid == TRUE){
		/* updates the opcode for the operation */
		inst->opcode = getReservedKeyword(operation, OPERATION);
		
		if(inst->opcode == UNDEF){
			printf("line %d: Error: Invalid operation name.\n", lineNum);
			valid = FALSE;
		} /* if there isn't such an operation */
		
		if(valid == TRUE){
			/* updates the number of operand that the operation should receive */
			inst->operandsNum = getOperandsNum(inst->opcode);	
			
			/* updates the relevant fields for the operands (if the operands are
			   valid) */			
			valid = setOperands(line, lineNum, inst, currInd);
		}
	}
		
	return valid;
}

/* 
 * setOperands: Receives an operation line and an appropriate instruction 
 * variable (updated operands number and opcode for the instruction), and 
 * updates the relevant fields for source operand.
 */	
Boolean setOperands(char *line, int lineNum, struct Instruction *inst,
                    int operandsStartInd){
	int currInd = operandsStartInd; /* the current index in line */
	Boolean valid = TRUE; /* indicates errors */
	
	/* checks for invalid comma after the instruction name */
	INVALID_COMMA(currInd, lineNum, valid);
	
	if(inst->operandsNum == 0){
		/* checks for extraneous text error */
		EXTRANEOUS_TEXT(line[currInd], lineNum, valid);
	} /* if the instruction shouldn't receive operands */
	else{
		MISSING_VALUE(line[currInd], lineNum, valid)
		/* checks for missing first operand */
		if(valid == TRUE && inst->operandsNum == 2){
			/* updates the source operand */
			valid = setSrcOperand(line, lineNum, inst, &currInd);		
		} /* if the instruction should receive two operands */
		
		if(valid == TRUE){
			/* updates the destination operand */
			valid = setDestOperand(line, lineNum, inst, currInd);
		}
	}
	
	return valid;
}

/* 
 * setSrcOperand: Receives an operation line and an appropriate instruction  
 * variable (updated opcode for the instruction), and updates the relevant 
 * fields for source operand.
 */	
Boolean setSrcOperand(char *line, int lineNum, struct Instruction *inst,
                       int *currInd){
	int tempInd = *currInd; /* the current index in line */
	Boolean valid = TRUE; /* indicates errors */
	
	/* updates the name of the operand */	
	getNextToken(line, &tempInd, inst->srcName);
	inst->srcAddrMode = getAddressingMode(inst->srcName);

	if((inst->srcAddrMode == IMMEDIATE || 
	    inst->srcAddrMode == DIRECT_REG) && inst->opcode == LEA){
		printf("line %d: Error: ", lineNum);
		printf("Invalid addressing mode of source operand.\n");
		valid = FALSE;
	} /* if the addressing mode of the source operand is invalid */
	else{
		/* tempInd skips the comma to the next token */
		valid = handleComma(line, lineNum, &tempInd);
	}		
	
	/* updates the current index if no error was detected */
	if(valid == TRUE){
		*currInd = tempInd;
	} 
	
	return valid; 
}

/* 
 * setDestOperand: Receives an operation line and an appropriate instruction  
 * variable (updated opcode for the instruction), and updates the relevant 
 * fields for destination operand.
 */
Boolean setDestOperand(char *line, int lineNum, struct Instruction *inst,
                        int destStartInd){
    int currInd = destStartInd; /* the current index in line */
	Boolean valid = TRUE; /* indicates errors */
	
	/* updates the name of the operand */
	getNextToken(line, &currInd, inst->destName);
	inst->destAddrMode = getAddressingMode(inst->destName);

	if(inst->opcode != CMP && inst->opcode != PRN && 
	   inst->destAddrMode == IMMEDIATE){
		printf("line %d: Error: ", lineNum);
		printf("Illegal addressing mode of destination operand.\n");
		valid = FALSE;
	} /* if the addressing mode of the destination operand is invalid */
	else{
		EXTRANEOUS_TEXT(line[currInd], lineNum, valid)
	} /* checks for extraneous text error */
	
	return valid;
}

/* 
 * getOperandsNum: Returns the number of operands for an instruction with a 
 * given opcode.
 */
int getOperandsNum(int opcode){
	int operandsNum = 0; /* the number of operands */
	
	switch (opcode){
		case MOV:
		case CMP:
  		case ADD:
    	case SUB:
     	case LEA:
     		operandsNum = 2;
			break;
     	case NOT:
		case CLR:
		case INC:
		case DEC:
		case JMP:
		case BNE:
		case GET:
		case PRN:
		case JSR:
			operandsNum = 1;
			break;
	default:
		operandsNum = 0;
	}
	
	return operandsNum;
}

/* 
 * getAddressingMode: Returns the addressing mode of an operand named str.
 */
int getAddressingMode(char *str){
	int addrMode; /* the addressing mode of the operand */
	
	if(str[0] == '#'){
		addrMode = IMMEDIATE;
	}
	else if(getReservedKeyword(str, REGISTER) != UNDEF){
		addrMode = DIRECT_REG;
	}
	else if(strchr(str, '.') != NULL){
		addrMode = STRUCT_ACCESS;
	}
	else{
		addrMode = DIRECT;
	}
	
	return addrMode;	
}
