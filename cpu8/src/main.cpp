#include "cpu8/assembler.hpp"
#include "cpu8/debugger.hpp"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <cctype>
#include <stdexcept>
namespace {
std::string trim(std::string s) { auto p=s.find_first_not_of(" \t\r\n");return p==std::string::npos?std::string{}:s.substr(p,s.find_last_not_of(" \t\r\n")-p+1); }
std::string upper(std::string s) { for(char& c:s)c=static_cast<char>(std::toupper(static_cast<unsigned char>(c)));return s; }
std::string readFile(const std::string& path) { std::ifstream f(path);if(!f)throw std::runtime_error("Cannot open: "+path);std::ostringstream s;s<<f.rdbuf();return s.str(); }
std::uint64_t positive(const std::string& s) { if(s.empty()||!std::all_of(s.begin(),s.end(),[](char c){return c>='0'&&c<='9';}))throw std::runtime_error("Expected positive decimal number");auto n=std::stoull(s);if(!n)throw std::runtime_error("Expected positive limit");return n; }
void help() { std::cout<<"LOAD <file.asm>       Read assembly source\nASSEMBLE             Assemble source and load machine code into RAM\nSTEP                 Execute one instruction with trace\nRUN [limit]          Execute with trace (default limit 10000)\nRUNQ [limit]         Execute without per-instruction trace\nRESET                Restore original machine image and CPU state\nREGISTERS            Inspect registers\nFLAGS                Inspect flags\nMEMORY [start end]   Inspect inclusive byte range (hex or decimal)\nDISASSEMBLE [start count]  Decode live RAM (count in decimal)\nSTATS                Show counters and output\nHELP                 Commands\nQUIT                 Exit\n"; }
}
int main(int argc,char** argv) {
 using namespace cpu8; CPU cpu;std::string source;bool loaded=false;
 try {
  if(argc>2)throw std::runtime_error("Usage: cpu8 [file.asm]");
  if(argc==2){source=readFile(argv[1]);loaded=true;cpu.load(Assembler::assemble(source));}
 } catch(const std::exception& e){std::cerr<<"Error: "<<e.what()<<'\n';return 1;}
 std::cout<<"CPU8 debugger | HELP for commands\n";
 std::string line;
 while(std::cout<<"cpu8> "&&std::getline(std::cin,line)) try {
  std::istringstream in(line);std::string command;in>>command;command=upper(command);if(command.empty())continue;
  std::string args;std::getline(in,args);args=trim(args);std::istringstream words(args);
  if(command=="QUIT"||command=="EXIT")break;
  if(command=="HELP")help();
  else if(command=="LOAD") { if(args.empty())throw std::runtime_error("Usage: LOAD <file.asm>");if(args.size()>1&&args.front()=='\"'&&args.back()=='\"')args=args.substr(1,args.size()-2);source=readFile(args);loaded=true;cpu=CPU{};std::cout<<"Source loaded. Use ASSEMBLE.\n"; }
  else if(command=="ASSEMBLE") { if(!loaded)throw std::runtime_error("No assembly source loaded");auto image=Assembler::assemble(source);cpu.load(image);std::cout<<"Assembled "<<image.size()<<" bytes:";for(Byte b:image)std::cout<<' '<<hex(b).substr(2);std::cout<<'\n'; }
  else if(command=="STEP") {Debugger::trace(std::cout,cpu.step());if(cpu.status()==Status::Halted||cpu.status()==Status::Fault)Debugger::statistics(std::cout,cpu);}
  else if(command=="RUN"||command=="RUNQ") {auto limit=args.empty()?10000:positive(args);cpu.run(limit,[&](const Trace& t){if(command=="RUN")Debugger::trace(std::cout,t);else for(Byte b:t.output)std::cout<<"OUT "<<unsigned(b)<<'\n';});Debugger::statistics(std::cout,cpu);}
  else if(command=="RESET") {cpu.reset();std::cout<<"Reset complete\n";}
  else if(command=="REGISTERS")Debugger::registers(std::cout,cpu.registers());
  else if(command=="FLAGS")Debugger::flags(std::cout,cpu.registers().flags);
  else if(command=="STATS")Debugger::statistics(std::cout,cpu);
  else if(command=="MEMORY"||command=="DISASSEMBLE") {std::string a,b,extra;unsigned start=0,end=255,count=static_cast<unsigned>(cpu.image().size()/2);if(words>>a){if(!(words>>b)||words>>extra)throw std::runtime_error("Expected two arguments");start=parseByte(a);if(command=="MEMORY")end=parseByte(b);else {auto n=positive(b);if(n>128)throw std::runtime_error("Count must be 1..128");count=static_cast<unsigned>(n);}}if(command=="MEMORY")Debugger::memory(std::cout,cpu.memory(),start,end);else Debugger::disassembly(std::cout,cpu,start,count);}
  else std::cout<<"Unknown command; use HELP\n";
 } catch(const std::exception& e){std::cerr<<"Error: "<<e.what()<<'\n';}
 return 0;
}
