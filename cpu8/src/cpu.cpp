#include "cpu8/cpu.hpp"
#include "cpu8/control_unit.hpp"
#include <stdexcept>
namespace cpu8 {
const char* statusName(Status s) { switch(s) { case Status::Ready:return "READY"; case Status::Running:return "RUNNING"; case Status::Halted:return "HALTED"; case Status::Fault:return "FAULT"; case Status::Limit:return "LIMIT"; } return "UNKNOWN"; }
void CPU::load(const std::vector<Byte>& image) {
 if(image.empty()||image.size()>256||image.size()%2!=0) throw std::runtime_error("Machine image must have 2..256 bytes and even length");
 image_=image; reset();
}
void CPU::reset() { memory_.load(image_); r_={}; stats_={}; output_.clear(); fault_.clear(); status_=Status::Ready; }
Byte CPU::busRead(Byte address,Trace& t) {
 r_.mar=address; r_.mdr=memory_.read(r_.mar); ++stats_.reads;
 t.memory.push_back({false,address,r_.mdr,r_.mdr}); return r_.mdr;
}
void CPU::busWrite(Byte address,Byte value,Trace& t) {
 r_.mar=address; r_.mdr=value; Byte old=memory_.read(address); // observational peek, not a CPU bus read
 memory_.write(r_.mar,r_.mdr); ++stats_.writes; t.memory.push_back({true,address,old,value});
}
Byte CPU::fetch(Trace& t) { Byte address=r_.pc; Byte value=busRead(address,t); r_.pc=static_cast<Byte>(unsigned(r_.pc)+1); return value; }
Trace CPU::step() {
 if(image_.empty()) throw std::runtime_error("No program loaded");
 if(status_==Status::Halted||status_==Status::Fault) throw std::runtime_error("CPU stopped; RESET before executing again");
 status_=Status::Running; Trace t; t.address=r_.pc; t.before=r_;
 // Real fetch: each byte is transferred through MAR/MDR and PC advances modulo 256.
 r_.ir=fetch(t); t.opcode=r_.ir;
 t.stages.push_back("FETCH opcode: MAR="+hex(r_.mar)+" MDR="+hex(r_.mdr)+" IR="+hex(r_.ir)+" PC="+hex(r_.pc));
 t.operand=fetch(t);
 t.stages.push_back("FETCH operand: MAR="+hex(r_.mar)+" MDR="+hex(r_.mdr)+" PC="+hex(r_.pc));
 stats_.cycles+=2; t.cycles=2;
 const auto* i=decode(r_.ir);
 if(!i) {
  status_=Status::Fault; fault_="Invalid opcode "+hex(r_.ir)+" at "+hex(t.address); t.result=fault_; t.stages.push_back("DECODE fault: "+fault_); t.after=r_; return t;
 }
 t.stages.push_back("DECODE: "+disassemble(t.opcode,t.operand));
 ControlUnit::execute(*this,*i,t.operand,t);
 ++stats_.instructions; stats_.cycles+=i->cycles-2; t.cycles=i->cycles;
 if(i->arithmetic) ++stats_.arithmetic;
 if(i->jump) ++stats_.jumps;
 t.stages.push_back("EXECUTE: "+t.result); t.after=r_; return t;
}
void CPU::run(std::uint64_t limit,const std::function<void(const Trace&)>& observer) {
 if(!limit) throw std::runtime_error("Execution limit must be positive");
 if(image_.empty()) throw std::runtime_error("No program loaded");
 if(status_==Status::Halted||status_==Status::Fault) throw std::runtime_error("CPU stopped; RESET before executing again");
 for(std::uint64_t n=0;n<limit;++n) { auto t=step(); if(observer) observer(t); if(status_==Status::Halted||status_==Status::Fault) return; }
 status_=Status::Limit;
}
}
