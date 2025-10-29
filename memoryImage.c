#include "memoryImage.h"

/*
 * initMemImage: Clears the content of the memory image and sets the counter to 
 * zero.
 */ 
void initMemImage(MemoryImage *memImage){
	int i;
	
	for(i = 0; i < memImage->counter; i++){
		memImage->content[i] = 0;
	} /* erases the content of the image */
	
	memImage->counter = 0; /* sets the counter to zero */
}
