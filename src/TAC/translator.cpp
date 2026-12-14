#include "TAC/repr.h"
#include "lexer/lexing.h"
#include "parser/parsing.h"
#include <stdexcept>
#include <unit.h>

using namespace std;

void unit::translate()
{
    for (int i = 0; i < this->tree.size(); i++)
    {
        string s;
        for (int p = 0; p < this->tree[i].path.size(); p++)
        {
            s = s + rangeToString(this->tree[i].path[p]) + "::";
        }
        s += this->rangeToString(this->tree[i].name);
        this->labels.push_back(s);
    }

    for (int i = 0; i < this->tree.size(); i++)
    {
        this->highLabel = i;
        inst l;
        l.i = Instruction::Label;
        l.dst = i;
        this->ir.push_back(l);
        for (int s = 0; s < this->tree[i].body.size(); s++)
        {
            genStmt(this->tree[i].body[s]);
        }
    }
}

Instruction unit::mathChoose(range op)
{
    const string symbol = this->rangeToString(op);
    if (symbol == "+")
        return Instruction::Add;
    if (symbol == "-")
        return Instruction::Sub;
    if (symbol == "*")
        return Instruction::Mul;
    if (symbol == "/")
        return Instruction::Div;

    throw invalid_argument("unsupported arithmetic operator: " + symbol);
}

Operand unit::genExpr(node n, Operand dst)
{
    Operand o;
    if (n.type == Factor)
    {
        switch (n.srcType)
        {
        case TokenName:
            o.mode = OperandModes::Variable;
            o.data = this->getVarIndex(this->rangeToString(n.value));
            break;
        case TokenNumber:
            o.mode = OperandModes::Digit;
            o.data = atol(this->rangeToString(n.value).c_str());
            break;
        case TokenFalse:
            o.mode = OperandModes::Digit;
            o.data = 0;
            break;
        case TokenTrue:
            o.mode = OperandModes::Digit;
            o.data = 1;
            break;
        }
        inst i;
        i.i = Instruction::Set;
        i.dst = dst;
        i.src1 = o;
        this->ir.push_back(i);
    }
    else if (n.type == Call)
    {
        for (int i = 0; i < n.childs.size(); i++)
        {
            inst a;
            a.i = Instruction::Arg;
            this->genExpr(n.childs[i], Operand(SpecialSyms::Argument,
                                               OperandModes::Special));
            a.dst = Operand(SpecialSyms::Argument, OperandModes::Special);
            this->ir.push_back(a);
        }
        inst c;
        c.i = Instruction::CallInst;
        string name;
        for (const range &part : n.path)
            name += this->rangeToString(part) + "::";
        name += this->rangeToString(n.value);
        c.dst = this->getLabelIndex(name);
        this->ir.push_back(c);
        inst i;
        i.i = Instruction::Set;
        i.dst = dst;
        i.src1 = Operand(SpecialSyms::Result, OperandModes::Special);
        this->ir.push_back(i);
    }
    else if (n.type == Binary)
    {
        Operand o1 = this->genExpr(
            n.childs[0], Operand(SpecialSyms::b1, OperandModes::Special));
        Operand o2 = this->genExpr(
            n.childs[1], Operand(SpecialSyms::b2, OperandModes::Special));

        inst operation;
        operation.i = this->mathChoose(n.value);
        operation.dst = dst;
        operation.src1 = o1;
        operation.src0 = o2;
        this->ir.push_back(operation);
    }

    return o;
}

int unit::getVarIndex(std::string name)
{
    int result = 0;
    for (int i = 0; i < this->vars.size(); i++)
    {
        if (this->vars[i] == this->labels[this->highLabel] + '.' + name)
        {
            result = i;
            break;
        }
    }
    return result;
}

int unit::getLabelIndex(std::string name)
{
    int result = 0;
    for (int i = 0; i < this->labels.size(); i++)
    {
        if (this->labels[i] == name)
        {
            result = i;
            break;
        }
    }
    return result;
}

void unit::genStmt(statement *s)
{
    if (s->type == StmtLet)
    {
        let *l = (let *)s;
        this->vars.push_back(this->labels[this->highLabel] + '.' +
                             this->rangeToString(l->name));
        Operand dst(this->vars.size() - 1, Variable);
        this->genExpr(l->value, dst);
    }
    else if (s->type == StmtReturn)
    {
        ret *r = (ret *)s;
        inst i;
        i.i = Instruction::Return;
        i.dst = this->genExpr(
            r->value, Operand(SpecialSyms::Result, OperandModes::Special));
        this->ir.push_back(i);
    }
    else if (s->type == StmtExpr)
    {
        expr *e = (expr *)s;
        genExpr(e->value, Operand());
    }
}
