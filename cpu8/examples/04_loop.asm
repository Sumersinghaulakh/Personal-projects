; Expected output: 3 2 1
LDI A, 3
loop: OUT
DEC A
JNZ loop
HLT
