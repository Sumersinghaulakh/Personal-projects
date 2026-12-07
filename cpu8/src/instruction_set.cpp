#include "cpu8/instruction_set.hpp"
namespace cpu8 {
const std::array<Instruction,24>& isa() {
 using O=Operand;
 static const std::array<Instruction,24> table{{
 {Op::NOP,"NOP",O::None,3,false,false}, {Op::LDIA,"LDI A",O::Immediate,3,false,false}, {Op::LDIB,"LDI B",O::Immediate,3,false,false},
 {Op::LDA,"LDA",O::Address,4,false,false}, {Op::STA,"STA",O::Address,4,false,false}, {Op::LDB,"LDB",O::Address,4,false,false}, {Op::STB,"STB",O::Address,4,false,false},
 {Op::ADD,"ADD",O::None,3,true,false}, {Op::SUB,"SUB",O::None,3,true,false}, {Op::AND,"AND",O::None,3,true,false}, {Op::OR,"OR",O::None,3,true,false}, {Op::XOR,"XOR",O::None,3,true,false},
 {Op::INCA,"INC A",O::None,3,true,false}, {Op::DECA,"DEC A",O::None,3,true,false}, {Op::CMP,"CMP",O::None,3,true,false}, {Op::INCB,"INC B",O::None,3,true,false}, {Op::DECB,"DEC B",O::None,3,true,false},
 {Op::JMP,"JMP",O::Address,3,false,true}, {Op::JZ,"JZ",O::Address,3,false,true}, {Op::JNZ,"JNZ",O::Address,3,false,true}, {Op::JC,"JC",O::Address,3,false,true}, {Op::JN,"JN",O::Address,3,false,true},
 {Op::OUT,"OUT",O::None,3,false,false}, {Op::HLT,"HLT",O::None,3,false,false}
 }}; return table;
}
const Instruction* decode(Byte opcode) { for(const auto& i:isa()) if(static_cast<Byte>(i.op)==opcode) return &i; return nullptr; }
std::string disassemble(Byte opcode,Byte operand) {
 auto i=decode(opcode); if(!i) return "INVALID "+hex(opcode)+" "+hex(operand);
 std::string s=i->name; if(i->operand!=Operand::None) s+=(i->operand==Operand::Immediate?", ":" ")+hex(operand); return s;
}
}
