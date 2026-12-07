; Expected output: 42; RAM[0xF0] = 42
LDI A, 42
STA 0xF0
LDI A, 0
LDA 0xF0
OUT
HLT
