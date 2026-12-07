; Expected output: 1 (equal)
LDI A, 7
LDI B, 7
CMP
JZ equal
LDI A, 0
JMP done
equal: LDI A, 1
done: OUT
HLT
