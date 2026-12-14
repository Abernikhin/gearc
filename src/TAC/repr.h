#ifndef C9B1CA8D_F207_4600_AE63_6C8030D2C4A5
#define C9B1CA8D_F207_4600_AE63_6C8030D2C4A5

enum Instruction {
    Set,
    Add,
    Sub,
    Mul,
    Div,

    Label,
    Jump,

    Arg,
    CallInst,
    Return,

};

enum OperandModes {
    Digit,
    Variable,
    Address,
    Special
};

struct Operand {
    int data;
    OperandModes mode;

    Operand() {}
    Operand(int d) : data(d), mode(Digit) {}
    Operand(OperandModes m) : data(0), mode(m) {}
    Operand(int d, OperandModes m) : data(d), mode(m) {}
};

struct inst {
    Instruction i;
    Operand dst, src1, src0;
};

#endif /* C9B1CA8D_F207_4600_AE63_6C8030D2C4A5 */
