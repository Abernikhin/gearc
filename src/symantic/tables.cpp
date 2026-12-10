#include "analyzing.h"

bool TypeTable::realType(std::string type)
{
    for (int i = 0; i < this->types.size(); i++)
    {
        if (this->types[i] == type)
            return true;
    }
    return false;
}

void TypeTable::append(std::string type) { this->types.push_back(type); }

int TypeTable::getTypeId(std::string type)
{
    for (int i = 0; i < this->types.size(); i++)
    {
        if (this->types[i] == type)
            return i;
    }
    return 0;
}

sType::sType(int i) { this->index = i; }

symbol::symbol(sType type, range name)
{
    this->name = name;
    this->type = type;
    this->isFunction = false;
}

symbol::symbol(sType type, range name, bool func)
{
    this->name = name;
    this->type = type;
    this->isFunction = func;
}

void GScope::append(symbol s) { this->symbols.push_back(s); }
