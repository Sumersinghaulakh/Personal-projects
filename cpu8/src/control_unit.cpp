#include "cpu8/control_unit.hpp"
#include "cpu8/alu.hpp"
namespace cpu8 {
void ControlUnit::execute(CPU& cpu,const Instruction& i,Byte x,Trace& t) {
 auto& r=cpu.r_;
 auto load=[&](Byte& dest,Byte value,const char* name) { dest=value; r.flags=ALU::zn(value,r.flags); t.result=std::string(name)+" <- "+hex(value); };
 auto alu=[&](Byte& dest,ALUResult result,const char* name) { dest=result.value; r.flags=result.flags; t.result=std::string(name)+" <- "+hex(dest)+"; flags updated"; };
 auto branch=[&](bool take) { if(take) { r.pc=x; ++cpu.stats_.taken; } t.result=take?"Branch taken to "+hex(x):"Branch not taken; PC="+hex(r.pc); };
 switch(i.op) {
 case Op::NOP:t.result="No operation";break;
 case Op::LDIA:load(r.a,x,"A");break;
 case Op::LDIB:load(r.b,x,"B");break;
 case Op::LDA:load(r.a,cpu.busRead(x,t),"A");break;
 case Op::LDB:load(r.b,cpu.busRead(x,t),"B");break;
 case Op::STA:cpu.busWrite(x,r.a,t);t.result="RAM["+hex(x)+"] <- "+hex(r.a);break;
 case Op::STB:cpu.busWrite(x,r.b,t);t.result="RAM["+hex(x)+"] <- "+hex(r.b);break;
 case Op::ADD:alu(r.a,ALU::add(r.a,r.b),"A");break;
 case Op::SUB:alu(r.a,ALU::sub(r.a,r.b),"A");break;
 case Op::AND:alu(r.a,ALU::bitAnd(r.a,r.b),"A");break;
 case Op::OR:alu(r.a,ALU::bitOr(r.a,r.b),"A");break;
 case Op::XOR:alu(r.a,ALU::bitXor(r.a,r.b),"A");break;
 case Op::INCA:alu(r.a,ALU::inc(r.a),"A");break;
 case Op::DECA:alu(r.a,ALU::dec(r.a),"A");break;
 case Op::INCB:alu(r.b,ALU::inc(r.b),"B");break;
 case Op::DECB:alu(r.b,ALU::dec(r.b),"B");break;
 case Op::CMP:r.flags=ALU::compare(r.a,r.b).flags;t.result="Compared A and B; flags updated, registers unchanged";break;
 case Op::JMP:branch(true);break;
 case Op::JZ:branch(r.flags.z);break;
 case Op::JNZ:branch(!r.flags.z);break;
 case Op::JC:branch(r.flags.c);break;
 case Op::JN:branch(r.flags.n);break;
 case Op::OUT:cpu.output_.push_back(r.a);t.output.push_back(r.a);t.result="OUT "+std::to_string(unsigned(r.a))+" ("+hex(r.a)+")";break;
 case Op::HLT:cpu.status_=Status::Halted;t.result="CPU halted";break;
 }
}
}
