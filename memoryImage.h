#ifndef _MEMORYIMAGE_H
#define _MEMORYIMAGE_H
#define AVAILABLE_MEM 156	

/* represents a memory image (data image/ code image) */
typedef struct MemoryImage{ 
	long content[AVAILABLE_MEM]; /* available space for words */
	int counter; /* IC or DC */
} MemoryImage;

/**
 * Clears the content of the memory image and sets the counter to zero.
 * @param memImage The memory image.
 */	
void initMemImage(MemoryImage *memImage);

#endif

