#include "parser/parsing.h"
#include "symantic/analyzing.h"
#include <charconv>
#include <cstdint>
#include <iostream>
#include <limits>
#include <string>
#include <unit.h>

using namespace std;

void unit::analyze()
{
    for (int i = 0; i < this->tree.size(); i++)
    {
        this->globals.append(
            symbol(sType(this->types.getTypeId(
                       this->rangeToString(this->tree[i].dtype.value))),
                   this->tree[i].name, true));
    }

    for (int i = 0; i < this->tree.size(); i++)
    {
        this->aScope(this->tree[i].body, &(this->globals),
                     this->types.getTypeId(
                         this->rangeToString(this->tree[i].dtype.value)));
    }
}

bool unit::aScope(vector<statement *> body, GScope *parent, int rtype)
{
    scope current;
    current.parent = parent;
    for (int i = 0; i < body.size(); i++)
    {
        switch (body[i]->type)
        {
        case StmtLet:
        {
            let *l = (let *)body[i];
            if (this->types.compare(
                    this->types.getTypeId(this->rangeToString(l->dtype.value)),
                this->eScope(l->value, &current))
            )

            {
                this->error;
                continue;
            }
            if (this->error)
                continue;
            current.append(symbol(sType(this->types.getTypeId(
                                      this->rangeToString(l->dtype.value))),
                                  l->name));
        }
        break;
        case StmtExpr:
        {
            expr *e = (expr *)body[i];
        }
        break;
        case StmtReturn:
        {
            ret *r = (ret *)body[i];
            if (!this->types.compare(this->eScope(r->value, &current), rtype))
            {
                this->error = true;
                return 0;
            }
        }
        break;
        }
    }
    return true;
}

int unit::eScope(node e, GScope *parent)
{
    if (e.type == Factor)
    {
        if (e.srcType == TokenName)
        {
            return parent->find(e.value, this);
        }
        if (e.srcType == TokenNumber)
        {
            const std::string literal = this->rangeToString(e.value);
            std::uint64_t value = 0;
            const auto result = std::from_chars(
                literal.data(), literal.data() + literal.size(), value);
            if (result.ec != std::errc{} ||
                result.ptr != literal.data() + literal.size() ||
                value > static_cast<std::uint64_t>(
                            std::numeric_limits<std::int64_t>::max()))
            {
                std::cerr << "integer literal out of range: " << literal
                          << std::endl;
                this->error = true;
                return 0;
            }

            if (value <= static_cast<std::uint64_t>(
                             std::numeric_limits<std::int8_t>::max()))
                return this->types.getTypeId("i8");
            if (value <= static_cast<std::uint64_t>(
                             std::numeric_limits<std::int16_t>::max()))
                return this->types.getTypeId("i16");
            if (value <= static_cast<std::uint64_t>(
                             std::numeric_limits<std::int32_t>::max()))
                return this->types.getTypeId("i32");
            return this->types.getTypeId("i64");
        }
    }
    return 0;
}
