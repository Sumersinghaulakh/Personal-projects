#pragma once
#include "memory.hpp"
#include "instruction_set.hpp"
#include <functional>
#include <vector>
namespace cpu8 {
enum class Status { Ready, Running, Halted, Fault, Limit };
const char* statusName(Status status);
struct MemoryEvent { bool write; Byte address,before,value; };
struct Trace {
 Byte address=0,opcode=0,operand=0;
 Registers before{},after{};
 std::vector<std::string> stages;
 std::vector<MemoryEvent> memory;
 std::vector<Byte> output;
 std::string result;
 unsigned cycles=0;
};
class ControlUnit;
class CPU {
 Registers r_{}; Memory memory_{}; Statistics stats_{}; Status status_=Status::Ready;
 std::vector<Byte> image_, output_; std::string fault_;
 Byte busRead(Byte address,Trace& trace);
 void busWrite(Byte address,Byte value,Trace& trace);
 Byte fetch(Trace& trace);
 friend class ControlUnit;
public:
 void load(const std::vector<Byte>& image);
 void reset();
 Trace step();
 void run(std::uint64_t limit=10000,const std::function<void(const Trace&)>& observer={});
 const Registers& registers() const { return r_; }
 const Memory& memory() const { return memory_; }
 const Statistics& statistics() const { return stats_; }
 const std::vector<Byte>& output() const { return output_; }
 const std::vector<Byte>& image() const { return image_; }
 const std::string& fault() const { return fault_; }
 Status status() const { return status_; }
};
}
