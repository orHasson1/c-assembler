;File with no errors.

.entry LOOP 
.entry LENGTH 
.extern L3 
.extern W 
MAIN: mov S1.1, W 
 add r2,STR 
LOOP: jmp W 
macro m1 
 inc K 
 
 mov S1.2, r3 
endmacro
 prn #-5 
 STR: .string "abcdef" 
macro m2
 bne L3 
endmacro
 sub r1, r4 
m1
m2 
END: hlt 

LENGTH: .data 6,-9,15 
K: .data 22 
S1: .struct 8, "ab"
