#pragma once
#include "cpu.hpp"
#include <ostream>
namespace cpu8 {
class Debugger { public:
 static void registers(std::ostream& out,const Registers& r);
 static void flags(std::ostream& out,const Flags& f);
 static void trace(std::ostream& out,const Trace& t);
 static void memory(std::ostream& out,const Memory& m,unsigned start=0,unsigned end=255);
 static void disassembly(std::ostream& out,const CPU& cpu,unsigned start,unsigned count);
 static void statistics(std::ostream& out,const CPU& cpu);
};
}
