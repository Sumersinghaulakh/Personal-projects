#include "cpu8/assembler.hpp"
#include "cpu8/instruction_set.hpp"
#include <algorithm>
#include <cctype>
#include <map>
#include <regex>
#include <stdexcept>
namespace cpu8 {
namespace {
std::string trim(std::string s) { auto a=s.find_first_not_of(" \t\r\n"); if(a==std::string::npos) return {}; return s.substr(a,s.find_last_not_of(" \t\r\n")-a+1); }
std::string upper(std::string s) { for(char& c:s) c=static_cast<char>(std::toupper(static_cast<unsigned char>(c))); return s; }
bool identifier(const std::string& s) { static const std::regex re("[A-Z_][A-Z0-9_]*"); return std::regex_match(s,re); }
struct Line { unsigned number; std::string text; };
}
unsigned parseByte(const std::string& token) {
 static const std::regex re("(0[xX][0-9a-fA-F]+|[0-9]+)");
 if(!std::regex_match(token,re)) throw std::runtime_error("Invalid numeric value: "+token);
 unsigned long n; try { n=std::stoul(token,nullptr,token.size()>1&&(token[1]=='x'||token[1]=='X')?16:10); } catch(const std::exception&) { throw std::runtime_error("Numeric value out of range: "+token); }
 if(n>255) throw std::runtime_error("Numeric value out of range (0..255): "+token);
 return static_cast<unsigned>(n);
}
std::vector<Byte> Assembler::assemble(const std::string& source) {
 std::map<std::string,unsigned> labels; std::vector<Line> lines; std::istringstream in(source); std::string s; unsigned line=0,pc=0;
 // Pass 1: assign labels byte addresses, independent of forward references.
 while(std::getline(in,s)) {
  ++line; try {
   auto comment=s.find_first_of(";#"); if(comment!=std::string::npos) s.erase(comment); s=upper(trim(s)); if(s.empty()) continue;
   auto colon=s.find(':'); if(colon!=std::string::npos) {
    auto label=trim(s.substr(0,colon)); if(!identifier(label)) throw std::runtime_error("Invalid label: "+label);
    if(pc>255) throw std::runtime_error("Label outside address space: "+label);
    if(!labels.emplace(label,pc).second) throw std::runtime_error("Duplicate label: "+label);
    s=trim(s.substr(colon+1)); if(s.empty()) continue;
   }
   if(pc+2>256) throw std::runtime_error("Program exceeds 256 bytes");
   lines.push_back({line,s}); pc+=2;
  } catch(const std::exception& e) { throw std::runtime_error("Line "+std::to_string(line)+": "+e.what()); }
 }
 if(lines.empty()) throw std::runtime_error("Program contains no instructions");
 std::vector<Byte> result;
 // Pass 2: validate operands and emit the actual two-byte encoding.
 for(const auto& l:lines) try {
  std::istringstream row(l.text); std::string mnemonic,rest; row>>mnemonic; std::getline(row,rest); rest=trim(rest);
  std::string key=mnemonic,operand=rest;
  if(mnemonic=="LDI") {
   auto comma=rest.find(','); if(comma==std::string::npos) throw std::runtime_error("Expected LDI register, value");
   auto reg=trim(rest.substr(0,comma)); if(reg!="A"&&reg!="B") throw std::runtime_error("Invalid register: "+reg);
   key+=" "+reg; operand=trim(rest.substr(comma+1));
  } else if(mnemonic=="INC"||mnemonic=="DEC") {
   if(rest!="A"&&rest!="B") throw std::runtime_error("Expected register A or B");
   key+=" "+rest; operand.clear();
  }
  const Instruction* instruction=nullptr; for(const auto& i:isa()) if(key==i.name) { instruction=&i; break; }
  if(!instruction) throw std::runtime_error("Invalid instruction: "+mnemonic);
  unsigned value=0;
  if(instruction->operand==Operand::None) { if(!operand.empty()) throw std::runtime_error("Unexpected operand: "+operand); }
  else {
   if(operand.empty()) throw std::runtime_error("Missing operand");
   if(identifier(operand)) { auto it=labels.find(operand); if(it==labels.end()) throw std::runtime_error("Undefined label: "+operand); value=it->second; }
   else value=parseByte(operand);
  }
  result.push_back(static_cast<Byte>(instruction->op)); result.push_back(static_cast<Byte>(value));
 } catch(const std::exception& e) { throw std::runtime_error("Line "+std::to_string(l.number)+": "+e.what()); }
 return result;
}
}
