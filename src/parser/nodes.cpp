#include "parsing.h"

using namespace std;

node::node(NodeType t) { this->type = t; }

node::~node() {}

factor::factor(FactorTypes t, range v) : node(NodeType::Factor)
{
    this->mode = t;
    this->value = v;
}

factor::factor(FactorTypes t) : node(NodeType::Factor) { this->mode = t; }

unary::unary(UnaryTypes t) : node(NodeType::Unary) { this->mode = t; }

unary::~unary() {}

statement::statement(StmtTypes t) { this->type = t; }

statement::~statement() {}

Return::Return() : statement(StmtTypes::StmtReturn){};

Return::~Return(){};

let::let() : statement(StmtTypes::StmtLet) {}

let::~let() {}

argument::argument(range name, node *t)
{
    this->name = name;
    this->type = t;
}

void function::appendArgument(range name, node *dtype)
{
    this->args.push_back(argument(name, dtype));
}

void function::appendStatement(statement s) { this->body.push_back(s); }
