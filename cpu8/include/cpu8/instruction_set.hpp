#pragma once
#include "types.hpp"
#include <array>
namespace cpu8 {
enum class Op:Byte { NOP=0x00,LDIA=0x10,LDIB=0x11,LDA=0x20,STA=0x21,LDB=0x22,STB=0x23,ADD=0x30,SUB=0x31,AND=0x32,OR=0x33,XOR=0x34,INCA=0x35,DECA=0x36,CMP=0x37,INCB=0x38,DECB=0x39,JMP=0x40,JZ=0x41,JNZ=0x42,JC=0x43,JN=0x44,OUT=0x50,HLT=0xFF };
enum class Operand { None, Immediate, Address };
struct Instruction { Op op; const char* name; Operand operand; unsigned cycles; bool arithmetic; bool jump; };
const std::array<Instruction,24>& isa();
const Instruction* decode(Byte opcode);
std::string disassemble(Byte opcode,Byte operand);
}
