#pragma once
#include "types.hpp"
namespace cpu8 {
struct ALUResult { Byte value; Flags flags; };
class ALU { public:
 static ALUResult add(Byte a,Byte b);
 static ALUResult sub(Byte a,Byte b);
 static ALUResult bitAnd(Byte a,Byte b);
 static ALUResult bitOr(Byte a,Byte b);
 static ALUResult bitXor(Byte a,Byte b);
 static ALUResult inc(Byte a) { return add(a,1); }
 static ALUResult dec(Byte a) { return sub(a,1); }
 static ALUResult compare(Byte a,Byte b) { return sub(a,b); }
 static Flags zn(Byte r,Flags f={});
};
}
