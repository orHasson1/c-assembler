#include <stdlib.h>
#include <string.h>
#include "macrosTable.h"

/* declarations of a function used only within macrosTable.c */
unsigned hash(char *macroName);

static struct macro *hashTable[HASH_SIZE]; /* pointer table */

/* hash: Forms hash value for string macroName */
unsigned hash(char *macroName){ 
	unsigned hashVal; /* the hash value */
	
	for(hashVal = 0; *macroName !='\0'; macroName++){
		hashVal = *macroName + 31 * hashVal;
	}
	
	return hashVal % HASH_SIZE;
}

/*
 * searchMacro: Search for macroName in hashTable.
 */
struct macro *searchMacro(char *macroName){
	struct macro *currMacro; /* a temporary macro */
	
	for(currMacro = hashTable[hash(macroName)]; currMacro != NULL;
	    currMacro = currMacro->next){
		if(strcmp(macroName, currMacro->name) == 0){
			goto end; /* found */
		}
	}
	
	currMacro = NULL; /* not found */
	
end: 	
	return currMacro; 			  
}

/*
 * insertMacro: put(name, content) in hashTable. 
 */
struct macro *insertMacro(char *name, char *content){
	/* a temporary macro */
	struct macro *currMacro = mallocWithCheck(sizeof(*currMacro));
	unsigned hashVal; /* the hash value for the new macro */
	
	/* duplicates the name and content */
	currMacro->name = strDuplicate(name);
	currMacro->content = strDuplicate(content);	
	
	hashVal = hash(name); /* gets the hash value for the new macro */
	
	/* inserts the new macro to the table */
	currMacro->next = hashTable[hashVal];
	hashTable[hashVal] = currMacro;

	return currMacro;
}

/*
 * clearHashTable: Delete all macros within hashTable.
 */
void clearHashTable(){
	struct macro *currMacro, *nextMacro; /* temporary macros */
	int i;
	
	for(i = 0; i < HASH_SIZE; i++){	
		currMacro = hashTable[i];
		
		/* cleares the list of the current entry */
		while(currMacro != NULL){
			nextMacro = currMacro->next;
			
			free(currMacro->name);
			free(currMacro->content);
			free(currMacro);
			
			currMacro = nextMacro;
		}
		
		hashTable[i] = NULL;
	}
}
