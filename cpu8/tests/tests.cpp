#include "cpu8/alu.hpp"
#include "cpu8/assembler.hpp"
#include "cpu8/cpu.hpp"
#include "cpu8/debugger.hpp"
#include <iostream>
#include <stdexcept>
#include <sstream>
using namespace cpu8;
namespace {
unsigned checks=0;
void check(bool b,const char* message) { ++checks; if(!b)throw std::runtime_error(message); }
template<class F> void throws(F f,const char* msg) { bool caught=false;try{f();}catch(const std::exception&){caught=true;}check(caught,msg); }
int signed8(int x){return x<128?x:x-256;}
void checkALU(ALUResult r,int expected,bool carry,bool overflow) { Byte v=static_cast<Byte>(expected);check(r.value==v&&r.flags.z==(v==0)&&r.flags.n==(v>=128)&&r.flags.c==carry&&r.flags.v==overflow,"ALU result or flags mismatch"); }
void exhaustiveALU() {
 for(int a=0;a<256;++a)for(int b=0;b<256;++b) {
  int sum=signed8(a)+signed8(b),diff=signed8(a)-signed8(b);
  checkALU(ALU::add(Byte(a),Byte(b)),a+b,a+b>255,sum>127||sum< -128);
  checkALU(ALU::sub(Byte(a),Byte(b)),a-b,a>=b,diff>127||diff< -128);
  checkALU(ALU::compare(Byte(a),Byte(b)),a-b,a>=b,diff>127||diff< -128);
  checkALU(ALU::bitAnd(Byte(a),Byte(b)),a&b,false,false);
  checkALU(ALU::bitOr(Byte(a),Byte(b)),a|b,false,false);
  checkALU(ALU::bitXor(Byte(a),Byte(b)),a^b,false,false);
 }
 for(int a=0;a<256;++a){checkALU(ALU::inc(Byte(a)),a+1,a==255,a==127);checkALU(ALU::dec(Byte(a)),a-1,a>=1,a==128);}
}
CPU run(const std::string& s) { CPU c;c.load(Assembler::assemble(s));c.run();check(c.status()==Status::Halted,"Program did not halt");return c; }
void assembler() {
 check(Assembler::assemble("ldi a, 5\nLDI B, 0x03\nADD\nOUT\nHLT\n")==std::vector<Byte>{0x10,5,0x11,3,0x30,0,0x50,0,0xFF,0},"Basic encoding");
 check(Assembler::assemble("JMP done ; forward\nstart: NOP\ndone: JNZ start\nHLT")==std::vector<Byte>{0x40,4,0,0,0x42,2,0xFF,0},"Label encoding");
 for(const auto* s:{"BAD","LDI C, 3","LDI A,","LDI A 3","LDA","LDI A, 256","LDI A, -1","LDI A, 0xGG","ADD 1","JMP nowhere","foo: NOP\nfoo: HLT","INC C","", "LDI A, 3, 4"}) throws([&]{Assembler::assemble(s);},"Invalid source accepted");
 std::string max;for(int n=0;n<128;++n)max+="NOP\n";check(Assembler::assemble(max).size()==256,"Maximum program");throws([&]{Assembler::assemble(max+"HLT");},"Oversize program accepted");
 for(const auto& i:isa()) { Byte op=static_cast<Byte>(i.op);auto source=disassemble(op,0);check(Assembler::assemble(source)==std::vector<Byte>{op,0},"ISA round-trip failed"); }
}
void memory() { Memory m;m.write(255,42);check(m.read(255)==42,"Last memory byte");throws([&]{m.read(256);},"Invalid read accepted");throws([&]{m.write(256,1);},"Invalid write accepted");throws([&]{m.load(std::vector<Byte>(257));},"Oversize memory load");m.load({7});check(m.read(0)==7&&m.read(255)==0,"RAM load clears old contents"); }
void integration() {
 auto c=run("LDI A, 5\nLDI B, 3\nADD\nOUT\nHLT");check(c.output()==std::vector<Byte>{8},"Addition output");check(c.statistics().cycles==15&&c.statistics().reads==10&&c.statistics().arithmetic==1&&c.statistics().instructions==5,"Arithmetic stats");
 c=run("LDI A, 3\nLDI B, 5\nSUB\nOUT\nHLT");check(c.output()==std::vector<Byte>{254}&&c.registers().flags.n&&!c.registers().flags.c,"Subtraction output");
 c=run("LDI A, 42\nSTA 0xF0\nLDI A, 0\nLDA 0xF0\nOUT\nHLT");check(c.output()==std::vector<Byte>{42}&&c.memory().read(240)==42&&c.statistics().reads==13&&c.statistics().writes==1&&c.statistics().cycles==20,"Memory program");
 c=run("LDI A, 3\nloop: OUT\nDEC A\nJNZ loop\nHLT");check(c.output()==std::vector<Byte>{3,2,1}&&c.statistics().jumps==3&&c.statistics().taken==2&&c.registers().flags.z,"Loop program");
 c=run("LDI A, 7\nLDI B, 7\nCMP\nJZ equal\nLDI A, 0\nJMP done\nequal: LDI A, 1\ndone: OUT\nHLT");check(c.output()==std::vector<Byte>{1},"Conditional program");
 c=run("LDI A, 250\nLDI B, 10\nADD\nJC yes\nLDI A, 99\nyes: OUT\nHLT");check(c.output()==std::vector<Byte>{4}&&c.registers().flags.c,"Carry branch");
 c=run("LDI A, 127\nINC A\nJN yes\nLDI A, 0\nyes: OUT\nHLT");check(c.output()==std::vector<Byte>{128}&&c.registers().flags.v,"Overflow and negative branch");
 c=run("LDI A, 0xF0\nLDI B, 0xCC\nAND\nOUT\nOR\nOUT\nXOR\nOUT\nINC B\nSTB 0xFF\nLDI B, 0\nLDB 0xFF\nDEC B\nHLT");check(c.output()==std::vector<Byte>{0xC0,0xCC,0}&&c.registers().b==0xCC&&c.memory().read(255)==0xCD,"Remaining ALU and B memory operations");
 c=run("LDI A, 1\nLDI B, 2\nCMP\nJZ bad\nJC bad\nJN good\nbad: LDI A, 99\ngood: OUT\nHLT");check(c.output()==std::vector<Byte>{1}&&c.registers().b==2,"CMP unchanged and branch conditions");
 c.load({0x10,0xFF,0x21,0x06,0x40,0x06,0x00,0x00});c.run();check(c.status()==Status::Halted&&c.memory().read(6)==0xFF,"Self-modifying code");c.reset();check(c.memory().read(6)==0&&c.registers().pc==0&&c.output().empty()&&c.statistics().instructions==0,"Reset restores image");
 c.load({0xAB,0});auto t=c.step();check(c.status()==Status::Fault&&c.registers().pc==2&&c.statistics().cycles==2&&c.statistics().instructions==0&&t.memory.size()==2,"Invalid opcode fault");throws([&]{c.step();},"Faulted CPU allowed step");
 c.load({0x40,0});c.run(12);check(c.status()==Status::Limit&&c.statistics().instructions==12&&c.registers().pc==0,"Loop execution limit");c.step();check(c.statistics().instructions==13,"Resume after limit");
 c.load({0x10,42,0x21,0xF0,0xFF,0});t=c.step();check(t.address==0&&t.after.pc==2&&t.after.ir==0x10&&t.after.mar==1&&t.after.mdr==42&&t.memory.size()==2,"Fetch register transfers");t=c.step();check(t.memory.size()==3&&t.memory[2].write&&t.memory[2].before==0&&t.memory[2].value==42&&t.after.mar==240&&t.after.mdr==42,"Write trace");std::ostringstream trace;Debugger::trace(trace,t);check(trace.str().find("WRITE RAM[0xF0] 0x00 -> 0x2A")!=std::string::npos,"Debugger actual memory change");c.step();throws([&]{c.step();},"Halted CPU allowed step");
 std::vector<Byte> image(256,0);image[0]=0x40;image[1]=0xFF;image[255]=0x10;c.load(image);c.step();t=c.step();check(t.address==255&&t.operand==0x40&&t.after.pc==1&&t.after.a==0x40,"PC wraps on operand fetch");
 c.load({0x10,0xFF,0x35,0,0x11,0x80,0x00,0,0xFF,0});c.run();check(c.registers().flags.c&&c.registers().flags.n&&!c.registers().flags.z,"Load flag preservation");
}
}
int main(){try{exhaustiveALU();assembler();memory();integration();std::cout<<"PASS: "<<checks<<" checks\n";return 0;}catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<" checks: "<<e.what()<<'\n';return 1;}}
