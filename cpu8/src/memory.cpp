#include "cpu8/memory.hpp"
#include <algorithm>
#include <stdexcept>
namespace cpu8 {
void Memory::load(const std::vector<Byte>& image) {
 if(image.size()>bytes_.size()) throw std::runtime_error("Program exceeds 256 bytes");
 bytes_.fill(0); std::copy(image.begin(),image.end(),bytes_.begin());
}
}
