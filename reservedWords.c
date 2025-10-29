#include <string.h>
#include "reservedWords.h"

/* represents a reserved keyword */
typedef struct ReservedKeyword{
	char *name;
	int value;
} ReservedKeyword;

/* the reserved words for a directive */
static const struct ReservedKeyword dirLookupTable[] = {
	{"data",   DATA_DIR}, {"string", STRING_DIR}, {"struct", STRUCT_DIR},
	{"entry",  ENTRY_DIR}, {"extern", EXTERN_DIR}, {"", UNDEF}};

/* the reserved words for an operation */										   
static const struct ReservedKeyword opLookupTable[] = {
	{"mov", MOV}, {"cmp", CMP},  {"add", ADD}, {"sub", SUB}, {"not", NOT}, 
	{"clr", CLR}, {"lea", LEA}, {"inc", INC}, {"dec", DEC}, {"jmp", JMP},
	{"bne", BNE}, {"get", GET}, {"prn", PRN}, {"jsr", JSR}, {"rts", RTS}, 
	{"hlt", HLT}, {"", UNDEF}};
	
/* the reserved words for aregister */		                         				 	
static const struct ReservedKeyword regLookupTable[] = {
	{"r0", R0}, {"r1", R1}, {"r2", R2}, {"r3", R3}, {"r4", R4}, {"r5", R5},
    {"r6", R6}, {"r7", R7}, {"", UNDEF}};  

/*
 * getReservedKeyword: Returns a value represents a keyword of a given type or 
 * -1 if there isn't such a value of the given type. 
 */                                                   
int getReservedKeyword(char *str, int type){
	const struct ReservedKeyword *currWord;  /* a temporary reserved word */
	int wordValue = UNDEF; /* the value of the keyword */
	
	/* updates currWord to the first word of the relevant table */
	switch(type){
		case DIRECTIVE:
			currWord = dirLookupTable;
			break;
			
		case OPERATION:
			currWord = opLookupTable;
			break;
			
		case REGISTER:
			currWord = regLookupTable;
	}
	
	/* searches the word in the relevant table */
	for(; currWord->value != UNDEF; currWord++){
		if(!strcmp(currWord->name, str)){
			wordValue = currWord->value;
			break;
		}
	}
	
	return wordValue;
}

/*
 * isReservedKeyword: Checks if the given string is a reserved keyword.
 */
Boolean isReservedKeyword(char *str){
	return getReservedKeyword(str, DIRECTIVE) == UNDEF &&
	       getReservedKeyword(str, OPERATION) == UNDEF && 
	       getReservedKeyword(str, REGISTER) == UNDEF ? FALSE : TRUE;
}
