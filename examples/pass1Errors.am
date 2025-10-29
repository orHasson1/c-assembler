;This file demonstrates errors detection on the first pass.

;Label errors
: jmp
r0: lea
string: lea
sub: lea
2A: lea
QWERTYUIOPLKJHGFDSAZXCVBNMKJHGS: sub r4, r3
LS#S: lea
Q:hlt

;Double definition errors
STRING: .string "hello"
.extern A
STRING: .data -43, 4, +2, 56
STRING: hlt
.extern A
.extern STRING

;Too long line
xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

;Comma errors
,W: trs
H:, trs
   ,   W: trs
, sub s1, s2
.struct,
.string,
rts,
sub ,s1, s2
add s3 s3
.data 3, 2, -2 3
cmp r3 r4
add r3
sub r3
cmp r3
cmp #2,, s1
lea ABC,, 
.data 3, 2 , , -2

;String errors
.string "<<<
.struct -3, >>>"
.string wknefkef

;Invalid operation/directive name 
xor r4, r2
r0
.stringxx "ab"
. 3

;Extraneous text
.extern A, B
.extern A B
rts A
hlt #1
not r1, r3
mov r1,r4 ee
.struct 3, "abcdef", aa
.string "O____O" <3
jmp Q, r0

;Invalid integer value
.data -40000000000000000
.struct -32222222222222222, "abcdef", aa
add #-222222222222222, s.1
.data 40000000000000000
.struct 32222222222222222, "abcdef", aa
add #222222222222222, s.1
.struct -, "abcdef"
.struct -23s2, "m"
add #4, s.5

;Missing data
.string 
.struct 2,
.data
.extern
add s3,
sub s3,
cmp s3,
not
clr 
jmp 
jsr

;Invalid addressing modes for operands
not #2
clr #2
inc #2
lea r0, #3
lea r0, r3
