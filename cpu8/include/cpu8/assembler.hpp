#pragma once
#include "types.hpp"
#include <vector>
#include <string>
namespace cpu8 {
class Assembler { public: static std::vector<Byte> assemble(const std::string& source); };
unsigned parseByte(const std::string& token);
}
