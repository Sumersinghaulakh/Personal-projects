#include "cpu8/debugger.hpp"
#include <stdexcept>
namespace cpu8 {
void Debugger::registers(std::ostream& o,const Registers& r) { o<<"A="<<hex(r.a)<<" B="<<hex(r.b)<<" PC="<<hex(r.pc)<<" IR="<<hex(r.ir)<<" MAR="<<hex(r.mar)<<" MDR="<<hex(r.mdr)<<'\n'; }
void Debugger::flags(std::ostream& o,const Flags& f) { o<<"Z="<<int(f.z)<<" C="<<int(f.c)<<" N="<<int(f.n)<<" V="<<int(f.v)<<'\n'; }
void Debugger::trace(std::ostream& o,const Trace& t) {
 o<<"\n@"<<hex(t.address)<<"  "<<hex(t.opcode)<<' '<<hex(t.operand)<<"  "<<disassemble(t.opcode,t.operand)<<'\n';
 for(const auto& s:t.stages) o<<"  "<<s<<'\n';
 for(const auto& m:t.memory) { o<<"  "<<(m.write?"WRITE":"READ")<<" RAM["<<hex(m.address)<<"] "; if(m.write)o<<hex(m.before)<<" -> "; o<<hex(m.value)<<'\n'; }
 o<<"  Before: "; registers(o,t.before); o<<"  After:  ";registers(o,t.after); o<<"  Flags before: ";flags(o,t.before.flags);o<<"  Flags after:  ";flags(o,t.after.flags); o<<"  Cycles: "<<t.cycles<<'\n';
}
void Debugger::memory(std::ostream& o,const Memory& m,unsigned start,unsigned end) {
 if(start>end||end>255) throw std::runtime_error("Invalid memory range");
 for(unsigned a=start;a<=end;++a) { if(a==start||a%16==0)o<<hex(static_cast<Byte>(a))<<": ";o<<hex(m.read(a)).substr(2)<<' ';if(a%16==15||a==end)o<<'\n'; }
}
void Debugger::disassembly(std::ostream& o,const CPU& cpu,unsigned start,unsigned count) {
 if(start>255||count>128) throw std::runtime_error("Invalid disassembly range");
 for(unsigned n=0;n<count;++n) { Byte a=static_cast<Byte>(start+2*n);Byte op=cpu.memory().read(a),x=cpu.memory().read(static_cast<Byte>(a+1));o<<(a==cpu.registers().pc?"> ":"  ")<<hex(a)<<": "<<hex(op)<<' '<<hex(x)<<"  "<<disassemble(op,x)<<'\n'; }
}
void Debugger::statistics(std::ostream& o,const CPU& cpu) {
 const auto& s=cpu.statistics();o<<"Status: "<<statusName(cpu.status())<<"\nInstructions: "<<s.instructions<<"\nSimulated cycles: "<<s.cycles<<"\nALU instructions: "<<s.arithmetic<<"\nMemory reads: "<<s.reads<<"\nMemory writes: "<<s.writes<<"\nJumps: "<<s.jumps<<" (taken "<<s.taken<<")\nOutput:";for(Byte b:cpu.output())o<<' '<<unsigned(b);o<<'\n';if(!cpu.fault().empty())o<<cpu.fault()<<'\n';
}
}
