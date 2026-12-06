#include "parsing.h"

using namespace std;

node::node(NodeType t) { this->type = t; }

node::node() {};

node::~node() {}

statement::statement(StmtTypes t) { this->type = t; }

statement::~statement() {}

Return::Return() : statement(StmtTypes::StmtReturn){}

Return::~Return(){}

let::let() : statement(StmtTypes::StmtLet) {}

let::~let() {}

argument::argument(range name, node t)
{
    this->name = name;
    this->type = t;
}

argument::~argument() {}

global::global(GlobalTypes t) { this->type = t; }

global::~global() {}

function::function() : global(GlobalTypes::Def), dtype(Factor) {}

function::~function() {}

void function::appendArgument(range name, node dtype)
{
    this->args.push_back(argument(name, dtype));
}

void function::appendStatement(statement s) { this->body.push_back(s); }
