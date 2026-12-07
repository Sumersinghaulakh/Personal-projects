# Instruction set and execution model

## Encoding

All instructions occupy two consecutive bytes: `[opcode][operand]`. The operand is an unsigned immediate, absolute byte address, or ignored byte. The assembler emits `00` for ignored operands. RAM is byte-addressed, code begins at `00`, and addresses wrap modulo 256. The assembler permits up to 128 instructions (256 bytes). Branching to an odd address is legal because the bus is byte-addressed; the assembler itself lays out instructions on even addresses. An invalid opcode faults rather than executing as NOP.

## Registers

A and B contain unsigned bytes, optionally interpreted as two's-complement signed values. PC points to the next byte to fetch. IR contains the last opcode fetched. MAR contains the address of the last CPU memory transaction, and MDR contains the value read or written in that transaction. Following a register-only instruction, MAR/MDR contain the address/value of the fetched operand. Following a data-memory instruction they contain the data address/value.

## Status flags

- Z: the 8-bit result equals zero.
- N: bit 7 of the 8-bit result is set (negative in signed two's complement).
- C on addition: the mathematical unsigned sum exceeds 255.
- C on subtraction: no borrow, i.e. unsigned left operand >= right operand.
- V: the mathematical signed sum/difference falls outside -128..127.
- INC/DEC are addition/subtraction by 1, including carry and signed overflow.
- Bitwise AND/OR/XOR set Z/N from the result and clear C/V.
- Loads set Z/N and preserve C/V (an explicit ISA design choice).
- CMP computes flags exactly like SUB but leaves A and B unchanged.
- NOP, stores, jumps, OUT and HLT preserve flags.
- All registers and flags reset to zero. Thus Z is initially false despite A being zero: flags describe the last relevant operation.

## Complete instruction table

`x` denotes the second instruction byte. `R[x]` denotes RAM at address x. Unless stated otherwise PC is the post-fetch PC and all unmentioned architectural state is preserved.

| Opcode | Assembly | Effect | Flags | Cycles |
|---|---|---|---|---:|
| 00 | NOP | None | unchanged | 3 |
| 10 | LDI A, x | A = x | Z,N | 3 |
| 11 | LDI B, x | B = x | Z,N | 3 |
| 20 | LDA x | A = R[x] | Z,N | 4 |
| 21 | STA x | R[x] = A | unchanged | 4 |
| 22 | LDB x | B = R[x] | Z,N | 4 |
| 23 | STB x | R[x] = B | unchanged | 4 |
| 30 | ADD | A = (A+B) mod 256 | Z,C,N,V | 3 |
| 31 | SUB | A = (A-B) mod 256 | Z,C,N,V | 3 |
| 32 | AND | A = A & B | Z,N; C=V=0 | 3 |
| 33 | OR | A = A OR B | Z,N; C=V=0 | 3 |
| 34 | XOR | A = A XOR B | Z,N; C=V=0 | 3 |
| 35 | INC A | A = (A+1) mod 256 | Z,C,N,V | 3 |
| 36 | DEC A | A = (A-1) mod 256 | Z,C,N,V | 3 |
| 37 | CMP | Compute A-B without writeback | Z,C,N,V | 3 |
| 38 | INC B | B = (B+1) mod 256 | Z,C,N,V | 3 |
| 39 | DEC B | B = (B-1) mod 256 | Z,C,N,V | 3 |
| 40 | JMP x | PC = x | unchanged | 3 |
| 41 | JZ x | PC = x if Z | unchanged | 3 |
| 42 | JNZ x | PC = x if not Z | unchanged | 3 |
| 43 | JC x | PC = x if C | unchanged | 3 |
| 44 | JN x | PC = x if N | unchanged | 3 |
| 50 | OUT | Append A to output history | unchanged | 3 |
| FF | HLT | Enter HALTED state | unchanged | 3 |

## Fetch, decode, execute

1. MAR ← PC; MDR ← RAM[MAR]; IR ← MDR; PC ← PC+1 (mod 256).
2. MAR ← PC; MDR ← RAM[MAR]; latch operand from MDR; PC ← PC+1 (mod 256).
3. Decode IR through the ISA table. On invalid opcode, stop in FAULT with PC advanced by two; no operation is executed.
4. Execute using the control unit. For a data read, MAR ← operand and MDR ← RAM[MAR]. For a write, MAR ← operand, MDR ← source register, RAM[MAR] ← MDR. The ALU returns both the wrapped result and calculated flags. A taken jump replaces the post-fetch PC.
5. Record actual before/after state and bus transactions for the debugger. HLT also consumes two fetch bytes and advances PC before halting.

## Accounting and status

Two simulated cycles for two instruction fetch reads, one for decode/execute, and one extra for LDA/LDB/STA/STB. A faulting opcode incurs only the two fetch cycles. This is a deliberately simple architectural cost model, not physical clock timing. Every successfully executed instruction including NOP and HLT increments the instruction count; invalid opcodes do not. The arithmetic counter includes all ten ALU-class opcodes (arithmetic, logic and compare). Reads include instruction fetches and data reads; writes count CPU stores only. Debugger inspection, program loading and observational old-value reads do not count. Jumps count attempted branch instructions regardless of whether taken; a separate taken counter records taken branches. RUN's positive instruction limit is per invocation; a LIMIT state can resume. RESET clears all counters, output, fault and registers and restores the original loaded machine image. READY indicates initial/reset state, RUNNING indicates active or step-ready execution, HALTED indicates HLT, and FAULT indicates an invalid opcode.
