# CPU8 — 8-bit CPU Architecture Simulator and Emulator

A dependency-free C++17 educational processor emulator. CPU8 executes actual two-byte instructions stored in a shared 256-byte memory. A two-pass assembler produces those bytes; the debugger observes the execution engine's real state and memory events. The project demonstrates how a stored-program CPU works, rather than simulating a graphical representation of registers.

## Architecture and design contract

![CPU8 architecture](docs/architecture.svg)

See [instruction set and execution model](docs/ISA.md) for the complete behavior of every instruction, flag and counter. The processor has an 8-bit data bus, 8-bit address bus, six 8-bit registers (A, B, PC, IR, MAR, MDR), and four flags (Z, C, N, V). RAM holds code and data together, as in the Von Neumann model. A store can overwrite an instruction; the CPU will fetch the changed byte on its next visit. No source text is consulted at execution time.

### Component responsibilities

| Component | Responsibility |
|---|---|
| CPU | Fetch, bus transfers, state, reset, execution limit and accounting |
| ControlUnit | Execute decoded instructions, select ALU operations and branch conditions |
| ALU | Pure 8-bit arithmetic/logic functions returning result and flags |
| Memory | Checked 256-byte RAM and image loading |
| Registers / Flags / Statistics | Typed state records in `types.hpp` |
| InstructionSet | Shared opcode, operand and cycle metadata; disassembly |
| Assembler | Two-pass label resolution, syntax checking, binary encoding |
| Debugger | Read-only state inspection and traces from actual CPU transitions |
| Main | Interactive CLI and file loading |

The CPU fetches opcode and operand through MAR/MDR, advancing PC after each byte. IR retains the opcode. The control unit uses the shared ISA table to decode the opcode, dispatches the operation, and updates the appropriate state. The CPU captures before/after registers and all bus events; the debugger renders this record. The debugger never changes machine state or increments simulated memory counters.

## Build and run

Prerequisites: CMake 3.20+ (the project itself supports 3.15) and a C++17 compiler (GCC, Clang or MSVC). No network access, packages or third-party libraries are required. Extract the ZIP and open a terminal in the `cpu8` directory.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

On Linux/macOS with a single-config generator:

```sh
./build/cpu8
./build/cpu8 examples/04_loop.asm
```

On Windows PowerShell with the Visual Studio generator:

```powershell
.\build\Release\cpu8.exe
.\build\Release\cpu8.exe examples\04_loop.asm
```

With Ninja on Windows, the executable is generally `build\cpu8.exe` instead. The optional filename automatically assembles and loads the program. From the interactive prompt:

```text
LOAD examples/06_carry.asm
ASSEMBLE
DISASSEMBLE
STEP
STEP
STEP
REGISTERS
FLAGS
RUN
STATS
RESET
QUIT
```

### Debugger commands

| Command | Behavior |
|---|---|
| LOAD path | Read assembly source, discard old CPU image after successful read |
| ASSEMBLE | Convert source to bytes and load a fresh CPU image; show machine code |
| STEP | Execute exactly one instruction, with fetch/decode/execute, memory events and before/after state |
| RUN [limit] | Run with trace until HLT, invalid opcode or instruction limit (default 10,000) |
| RUNQ [limit] | Same execution engine, but suppress per-instruction traces |
| RESET | Reload the original machine image and clear registers, flags, counters and output |
| REGISTERS / FLAGS | Inspect live state |
| MEMORY [start end] | Hexadecimal RAM dump; optional inclusive byte range |
| DISASSEMBLE [start count] | Decode live RAM, defaulting to original program length; optional start address and decimal instruction count |
| STATS | Inspect simulated performance and output history |
| HELP / QUIT | Command reference / exit |

Addresses and assembly literals accept decimal or `0x` hexadecimal; execution limits and disassembly counts are decimal. A limit stop is resumable; a halt or fault requires reset or reassembly.

## Assembly language

The syntax is case-insensitive. Labels use letters, digits and underscores, cannot start with a digit, and may appear alone or before an instruction on the same line. `;` and `#` begin comments. Immediate values and memory addresses are unsigned 0–255. Labels resolve to absolute byte addresses; forward and backward references are supported. `LDI` requires a comma (`LDI A, 10`). The assembler emits two bytes for every instruction, filling unused operands with zero. Invalid syntax, registers, numbers, labels and oversized programs report a source line number.

```asm
LDI A, 5
LDI B, 3
ADD
OUT
HLT
```

Machine code (hex): `10 05 11 03 30 00 50 00 FF 00`. Output: `8`.

### Example programs and expected results

| File | Machine code (hexadecimal bytes) | Output (decimal) |
|---|---|---|
| `01_add.asm` | `10 05 11 03 30 00 50 00 FF 00` | 8 |
| `02_sub.asm` | `10 03 11 05 31 00 50 00 FF 00` | 254 (signed −2) |
| `03_memory.asm` | `10 2A 21 F0 10 00 20 F0 50 00 FF 00` | 42 |
| `04_loop.asm` | `10 03 50 00 36 00 42 02 FF 00` | 3 2 1 |
| `05_conditional.asm` | `10 07 11 07 37 00 41 0C 10 00 40 0E 10 01 50 00 FF 00` | 1 |
| `06_carry.asm` | `10 FA 11 0A 30 00 50 00 FF 00` | 4 |

All assembly source files are in `examples/`. The expected outputs are verified by tests and CLI execution, not embedded in the CPU.

## Testing and verification

Run CTest using the build instructions above. `cpu8_tests` performs exhaustive addition, subtraction, compare and bitwise operation tests over all 65,536 input pairs for each operation; increment/decrement are tested over every byte. Expected signed overflow is independently calculated from integer bounds. It also tests assembly errors and encoding, memory boundaries, branch outcomes, all opcodes, self-modifying code, trace correctness, PC wraparound, reset, halt and instruction limits. `cli_examples` verifies each distributed assembly file's actual generated bytes, halted status and output. Tests use explicit checks that remain active in Release builds.

## Project layout

```text
cpu8/
  CMakeLists.txt
  README.md
  include/cpu8/      # Public headers and state types
  src/               # Separate CPU, ALU, memory, control, assembler, debugger and CLI implementations
  tests/             # Exhaustive ALU, integration and CLI tests
  examples/          # Six runnable assembly files
  docs/              # ISA, architecture diagram (SVG + DOT), verification log
```

## Known limitations

This is an instruction-level software emulator with a defined simulated cycle model, not a transistor-level or gate-level hardware implementation. No pipelining, interrupts, stack, peripherals, operating system, separate memory protection, or hardware timing is modeled. OUT records an unsigned decimal byte and can be displayed in hex; signed interpretation is left to the user. There are no assembler directives, macros or expressions; use RAM stores to initialize data. All byte addresses, including odd addresses, are legal branch targets. PC wraps at 255, and uninitialized RAM contains NOP bytes; HLT or the execution limit is necessary to stop a program. No Windows/macOS native build was performed during development; the code uses portable C++17 and CMake.
