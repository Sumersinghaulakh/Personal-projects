#include "cpu8/alu.hpp"
namespace cpu8 {
Flags ALU::zn(Byte r,Flags f) { f.z=r==0; f.n=(r&0x80)!=0; return f; }
ALUResult ALU::add(Byte a,Byte b) {
 unsigned wide=unsigned(a)+unsigned(b); Byte r=static_cast<Byte>(wide);
 Flags f=zn(r); f.c=wide>255; f.v=(~(a^b)&(a^r)&0x80)!=0; return {r,f};
}
ALUResult ALU::sub(Byte a,Byte b) {
 Byte r=static_cast<Byte>(int(a)-int(b)); Flags f=zn(r);
 f.c=a>=b; f.v=((a^b)&(a^r)&0x80)!=0; return {r,f};
}
ALUResult ALU::bitAnd(Byte a,Byte b) { Byte r=static_cast<Byte>(a&b); return {r,zn(r)}; }
ALUResult ALU::bitOr(Byte a,Byte b) { Byte r=static_cast<Byte>(a|b); return {r,zn(r)}; }
ALUResult ALU::bitXor(Byte a,Byte b) { Byte r=static_cast<Byte>(a^b); return {r,zn(r)}; }
}
