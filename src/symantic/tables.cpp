#include "analyzing.h"
#include <unit.h>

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

bool TypeTable::compare(int f, int s) {
    if(f == 1) {
        switch(s) {
            case 2:
            return true;
            case 3:
            return true;
            case 4:
            return true;
        }
    }
    if(f == 2) {
        switch(s) {
            case 3:
            return true;
            case 4:
            return true;
        }
    }
    if(f == 3) {
        switch(s) {
            case 4:
            return true;
        }
    }
    return f == s;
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

int GScope::find(range name, unit* u)
{
    for (int i = 0; i < this->symbols.size(); i++)
    {
        if (u->compare(this->symbols[i].name, name))
        {
            return this->symbols[i].type.index;
        }
    }
    return 11;
}

symbol* GScope::getSym(range name, unit* u) {
    for (int i = 0; i < this->symbols.size(); i++)
    {
        if (u->compare(this->symbols[i].name, name))
        {
            return &(this->symbols[i]);
        }
    }
    return nullptr;
}

int scope::find(range name, unit* u)
{
    for (int i = 0; i < this->symbols.size(); i++)
    {
        if (u->compare(this->symbols[i].name, name))
        {
            return this->symbols[i].type.index;
        }
    }
    return this->parent->find(name, u);
}
