#ifndef _GLOBALS_H
#define _GLOBALS_H
#define MAX_LINE_LEN 80 /* the maximal length of a code line */
/* the number of bits in a memory word before the opcode field */
#define OPCODE_IND 6 
/* the number of bits in a memory word before the source operand field */                      
#define SRC_IND 4
/* the number of bits in a memory word before the destination operand field */
#define DEST_IND 2
/* the number of bits for ARE */
#define ARE_BITS_NUM 2
#define RESERVED_ADDR 100 /* the reserved addresses of the memory image */
#define UNDEF -1 /* symbolizes undefined value */
#define INVALID 0 /* equivalent to FALSE */

/*
 * Each of the following macros handle a specific syntax error in line number 
 * lineNum of the source file. If an error is detected, the validFlag is updated
 * to indicate an error, and a relevant error message is printed.
*/ 

/* Invalid comma syntax error handling. */ 
#define INVALID_COMMA(currChar, lineNum, validFlag) \
			if(currChar == ','){ \
				printf("line %d: Error: Invalid comma.\n", lineNum); \
				validFlag = INVALID; \
			}

/* Extraneous text syntax error handling. */ 			
#define EXTRANEOUS_TEXT(currChar, lineNum, validFlag) \
			if(currChar){ \
				printf("line %d: Error: Extraneous text.\n", lineNum); \
				validFlag = INVALID; \
			}	

/* Missing comma syntax error handling. */ 				
#define MISSING_COMMA(currChar, lineNum, validFlag) \
			if(currChar != ','){ \
				printf("line %d: Error: Missing comma.\n", lineNum); \
				validFlag = INVALID; \
			}

/* Consecutive commas syntax error handling. */ 		
#define CONSECUTIVE_COMMAS(currChar, lineNum, validFlag) \
			if(currChar == ','){ \
				printf("line %d: Error: Multiple consecutive commas.\n", lineNum); \
				validFlag = INVALID; \
			}

/* Missing value syntax error handling */ 			
#define MISSING_VALUE(currChar, lineNum, validFlag) \
			if(currChar == '\0'){ \
				printf("line %d: Error: Missing parameter/operand.\n", lineNum); \
				validFlag = INVALID; \
			}	

/* boolean values */				
typedef enum Boolean{ FALSE, TRUE } Boolean;

/* registers values */
enum Register{ R0, R1, R2, R3, R4, R5, R6, R7 };

/* directives values */                     
enum Directive{ DATA_DIR, STRING_DIR, STRUCT_DIR, ENTRY_DIR, EXTERN_DIR };

/* opcode values of operations */  
enum Opcode{ MOV, CMP, ADD, SUB, NOT, CLR, LEA, INC, DEC, JMP, BNE, GET, PRN, 
             JSR, RTS, HLT };

/* values of optional addressing modes of operands */   
enum AddressingMode{ IMMEDIATE, DIRECT, STRUCT_ACCESS, DIRECT_REG };  

/* types of reserved keywords of assembly */ 
enum ReservedWordsType{ DIRECTIVE, OPERATION, REGISTER };
                   
#endif
