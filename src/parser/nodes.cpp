#include "parsing.h"

using namespace std;

node::node(NodeType t) { this->type = t; }

node::node(){};

node::~node() {}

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

void function::free()
{
    for (int i = 0; i < this->body.size(); i++)
    {
        delete this->body[i];
    }
}

void function::appendArgument(range name, node dtype)
{
    this->args.push_back(argument(name, dtype));
}

void function::appendStatement(statement *s) { this->body.push_back(s); }
