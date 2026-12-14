#include "TAC/repr.h"
#include "parser/parsing.h"
#include <unit.h>

using namespace std;

void unit::translate()
{
    for (int i = 0; i < this->tree.size(); i++)
    {
        string s;
        for(int p = 0; p < this->tree[i].path.size(); p++) {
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

Operand unit::genExpr(node n)
{
    Operand o;
    if (n.type == Factor)
    {
        switch (n.srcType)
        {
        case TokenName:
            o.mode = OperandModes::Variable;
            o.data = this->getVarIndex(this->rangeToString(n.value));
        case TokenNumber:
            o.mode = OperandModes::Digit;
            o.data = atoi(this->rangeToString(n.value).c_str());
        }
    }
    else if (n.type == Call)
    {
        for (int i = 0; i < n.childs.size(); i++)
        {
            inst a;
            a.i = Instruction::Arg;
            a.dst = this->genExpr(n.childs[i]);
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
    }

    return o;
}

int unit::getVarIndex(std::string name)
{
    int result = 0;
    for (int i = 0; i < this->labels.size(); i++)
    {
        if (this->vars[i] == name)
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
    for (int i = 0; i < this->vars.size(); i++)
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
        inst i;
        i.i = Instruction::Set;
        i.dst.mode = Variable;
        this->vars.push_back(this->rangeToString(l->name));
        i.dst.data = this->vars.size() - 1;
        i.src1 = this->genExpr(l->value);
        this->ir.push_back(i);
    }
    else if (s->type == StmtReturn)
    {
        ret *r = (ret *)s;
        inst i;
        i.i = Instruction::Return;
        i.dst = this->genExpr(r->value);
        this->ir.push_back(i);
    }
    else if (s->type == StmtExpr)
    {
        expr *e = (expr *)s;
        genExpr(e->value);
    }
}
