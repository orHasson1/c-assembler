assembler: assembler.o preprocessor.o firstPass.o secondPass.o macrosTable.o utils.o symbolsTable.o reservedWords.o operations.o outputFiles.o memoryImage.o
	gcc -Wall -ansi -pedantic utils.o symbolsTable.o macrosTable.o preprocessor.o firstPass.o assembler.o -o assembler reservedWords.o operations.o secondPass.o outputFiles.o memoryImage.o
assembler.o: assembler.c globals.h
	gcc -c -Wall -ansi -pedantic -o assembler.o assembler.c 
preprocessor.o: preprocessor.c globals.h
	gcc -c -Wall -ansi -pedantic -o preprocessor.o preprocessor.c 
firstPass.o: firstPass.c  globals.h
	gcc -c -Wall -ansi -pedantic -o firstPass.o firstPass.c 
macrosTable.o: macrosTable.c globals.h
	gcc -c -Wall -ansi -pedantic -o macrosTable.o macrosTable.c 
utils.o: utils.c  globals.h
	gcc -c -Wall -ansi -pedantic -o utils.o utils.c
symbolsTable.o: symbolsTable.c  globals.h
	gcc -c -Wall -ansi -pedantic -o symbolsTable.o symbolsTable.c 
reservedWords.o: reservedWords.c  globals.h
	gcc -c -Wall -ansi -pedantic -o reservedWords.o reservedWords.c 
operations.o: operations.c  globals.h
	gcc -c -Wall -ansi -pedantic -o operations.o operations.c 
secondPass.o: secondPass.c  globals.h
	gcc -c -Wall -ansi -pedantic -o secondPass.o secondPass.c 
outputFiles.o: outputFiles.c  globals.h
	gcc -c -Wall -ansi -pedantic -o outputFiles.o outputFiles.c
memoryImage.o: memoryImage.c  globals.h
	gcc -c -Wall -ansi -pedantic -o memoryImage.o memoryImage.c  
