#ifndef C9B1CA8D_F207_4600_AE63_6C8030D2C4A5
#define C9B1CA8D_F207_4600_AE63_6C8030D2C4A5

#include <string>

enum class Instructions
{
    Set, // dst, src
    Add, // dst, src
    Sub, // dst, src
    Mul, // dst, src
    Div, // dst, src

    call, // addr

    ret, // src
};

enum OperandType
{
    Reg,
    Imm,
    Addr,
    None
};

struct Operand
{
    OperandType type;
    int data;

    Operand() : type(None) {}

    Operand(OperandType t) : type(t) {}

    Operand(OperandType t, int d) : type(t), data(d) {}
};

struct inst
{
    Instructions i;
    Operand dst, src;

    inst(Instructions i, Operand dst, Operand src) : i(i), dst(dst), src(src) {}

    inst(Instructions i, Operand dst) : i(i), dst(dst) {}

    inst(Instructions i) : i(i) {}
};

#endif /* C9B1CA8D_F207_4600_AE63_6C8030D2C4A5 */
