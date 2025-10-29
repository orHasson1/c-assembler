;This file demonstrates errors detection on the second pass.

A: .data -1,2,3
B: sub r1, r2
C: .string "a"
.entry C
.extern D

;Syntax errors
.entry A,
.entry
.entry A B

;Double definition errors
.entry C
.entry D

;Undefined symbol errors
.entry E
sub #3, E 
cmp #0, F.2
jmp F
