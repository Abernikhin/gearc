#include "parser/parsing.h"
#include "symantic/analyzing.h"
#include <charconv>
#include <colors.h>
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
        this->aScope(this->tree[i].name, this->tree[i].body, &(this->globals),
                     this->types.getTypeId(
                         this->rangeToString(this->tree[i].dtype.value)));
    }
}

bool unit::aScope(range fname, vector<statement *> body, GScope *parent,
                  int rtype)
{
    scope current;
    current.parent = parent;
    for (int i = 0; i < body.size(); i++)
    {
        if(body[i] == nullptr) continue;
        if (body[i]->type == StmtLet)
        {
            let *l = (let *)body[i];
        }
        if (body[i]->type == StmtReturn)
        {
            ret *r = (ret *)body[i];
            int ct = this->eScope(r->value, &current);
            if (!this->types.compare(ct, rtype))
            {
                this->fileErrorMessage(r->value.value);

                cout << "|\t" << Color::BLUE << this->lines[fname.index]
                     << endl;

                cout << Color::RESET << "|\t" << Color::BLUE;
                for (int i = 0; i < r->value.value.start; i++)
                    cout << this->lines[r->value.value.index][i];
                cout << Color::RESET;

                cout << Color::RED;
                for (int i = r->value.value.start; i < r->value.value.end; i++)
                    cout << this->lines[r->value.value.index][i];
                cout << Color::RESET;

                cout << Color::BLUE;
                for (int i = r->value.value.end;
                     i < this->lines[r->value.value.index].length(); i++)
                    cout << this->lines[r->value.value.index][i];
                cout << Color::RESET;

                cout << endl << "|\t";
                for (int i = 0; i < r->value.value.start; i++)
                    cout << ' ';

                cout << Color::RED;
                for (int i = r->value.value.start; i < r->value.value.end; i++)
                    cout << '^';
                cout << Color::RESET;

                cout << endl
                     << Color::CYAN << "wrong value type: type " << Color::RED
                     << this->types.types[ct] << Color::CYAN << " but expected "
                     << Color::RED << this->types.types[rtype] << Color::RESET
                     << endl << endl;
                this->error = true;
            }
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
