;File with no errors.

cmp A, #-3
not ST.1
.extern A
clr r6
macro m1 
 ST: .struct -5, "hello"
 jsr C
endmacro
C: rts
macro abc
 dec r3
endmacro
lea ST.2, r0
abc
get B
m1
B: .string "x"
