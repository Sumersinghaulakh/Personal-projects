#pragma once
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>
namespace cpu8 {
using Byte = std::uint8_t;
inline std::string hex(Byte x) { std::ostringstream s; s << "0x" << std::uppercase << std::hex << std::setw(2) << std::setfill('0') << unsigned(x); return s.str(); }
struct Flags { bool z=false,c=false,n=false,v=false; };
struct Registers { Byte a=0,b=0,pc=0,ir=0,mar=0,mdr=0; Flags flags{}; };
struct Statistics { std::uint64_t instructions=0,cycles=0,arithmetic=0,reads=0,writes=0,jumps=0,taken=0; };
}
