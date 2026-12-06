#include "lexing.h"

range::range(int index, int start, int end)
{
    this->index = index;
    this->start = start;
    this->end = end;
}

range::range(int index, int start)
{
    this->index = index;
    this->start = start;
    this->end = start;
}

range::range(int index)
{
    this->index = index;
    this->start = 0;
    this->end = 0;
}

range::range()
{
    this->index = 0;
    this->start = 0;
    this->end = 0;
}

bool range::operator==(range r)
{
    if (this->index != r.index)
        return false;
    if (this->start != r.start)
        return false;
    if (this->end != r.end)
        return false;

    return true;
}

void range::operator++() { this->end++; }

bool range::empty() const {
    if(this->end - this->start > 0) return false;
    return true;
}

token::token(TokenType t, range v)
{
    this->type = t;
    this->value = v;
}
