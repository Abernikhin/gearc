#ifndef C9B1CA8D_F207_4600_AE63_6C8030D2C4A5
#define C9B1CA8D_F207_4600_AE63_6C8030D2C4A5

#include <string>

enum Instruction {
    Set,
    Add,
    Sub,
    Mul,
    Div,

    Label,
    Jump,

    Arg,
    Call,
    Return,

};

enum OperandModes {
    Digit,
    Variable,
    Address,
    Special
};

struct Operand {
    std::string data;
    OperandModes mode;

    Operand(std::string d) : data(d) {}
    Operand(OperandModes m) : mode(m) {}
    Operand(std::string d, OperandModes m) : mode(m), data(d) {}
};

struct inst {
    Instruction i;
    Operand dst, src1, src0;
};

#endif /* C9B1CA8D_F207_4600_AE63_6C8030D2C4A5 */
