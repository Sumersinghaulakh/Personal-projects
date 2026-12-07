#pragma once
#include "cpu.hpp"
namespace cpu8 {
class ControlUnit { public: static void execute(CPU& cpu,const Instruction& instruction,Byte operand,Trace& trace); };
}
