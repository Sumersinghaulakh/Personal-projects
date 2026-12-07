#pragma once
#include "types.hpp"
#include <array>
#include <vector>
namespace cpu8 {
class Memory {
 std::array<Byte,256> bytes_{};
public:
 Byte read(unsigned address) const { return bytes_.at(address); }
 void write(unsigned address,Byte value) { bytes_.at(address)=value; }
 void load(const std::vector<Byte>& image);
};
}
