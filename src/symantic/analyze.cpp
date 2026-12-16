#include "parser/parsing.h"
#include "symantic/analyzing.h"
#include <algorithm>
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
        string n;
        for (const range &part : this->tree[i].path)
            n += this->rangeToString(part) + "::";
        n += this->rangeToString(this->tree[i].name);

        symbol f(sType(this->types.getTypeId(
                     this->rangeToString(this->tree[i].dtype.value))),
                 n, true);
        n += '(';
        for (int j = 0; j < this->tree[i].args.size(); j++)
        {
            int ct = this->types.getTypeId(
                this->rangeToString(this->tree[i].args[j].type.value));
            f.args.push_back(sType(ct));
            n += this->types.types[ct];
            if (j > 1)
                n += ' ';
        }
        n += ')';
        f.name = n;
        if (this->globals.getSym(n, this))
        {
            this->fileErrorMessage(this->tree[i].name);

            cout << Color::RESET << "|\t" << Color::BLUE;
            if (this->tree[i].name.index >= 0 &&
                this->tree[i].name.index < static_cast<int>(this->lines.size()))
            {
                const int lineIndex = this->tree[i].name.index;
                const int start = std::max(0, this->tree[i].name.start);
                const int end = std::min(
                    this->tree[i].name.end,
                    static_cast<int>(this->lines[lineIndex].length()));

                for (int j = 0; j < start; j++)
                    cout << this->lines[lineIndex][j];
                cout << Color::RESET;

                cout << Color::RED;
                for (int j = start; j < end; j++)
                    cout << this->lines[lineIndex][j];
                cout << Color::RESET;

                cout << Color::BLUE;
                for (int j = end;
                     j < static_cast<int>(this->lines[lineIndex].length());
                     j++)
                    cout << this->lines[lineIndex][j];
            }
            cout << Color::RESET;

            cout << endl << "|\t";
            if (this->tree[i].name.index >= 0 &&
                this->tree[i].name.index < static_cast<int>(this->lines.size()))
            {
                const int lineIndex = this->tree[i].name.index;
                const int start = std::max(0, this->tree[i].name.start);
                const int end = std::min(
                    this->tree[i].name.end,
                    static_cast<int>(this->lines[lineIndex].length()));

                for (int j = 0; j < start; j++)
                    cout << ' ';

                cout << Color::RED;
                for (int j = start; j < end; j++)
                    cout << '^';
                cout << Color::RESET;
            }

            cout << endl
                 << Color::CYAN << "overloading conflict" << endl
                 << endl;
            error = true;
        }
        else
            this->globals.append(f);
    }

    for (int i = 0; i < this->tree.size(); i++)
    {
        scope args;
        args.parent = &(this->globals);
        for (int j = 0; j < this->tree[i].args.size(); j++)
        {
            args.append(
                symbol(sType(this->types.getTypeId(this->rangeToString(
                           this->tree[i].args[j].type.value))),
                       this->rangeToString(this->tree[i].args[j].name)));
        }
        this->aScope(this->tree[i].name, this->tree[i].body, &args,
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
        if (body[i] == nullptr)
            continue;
        if (body[i]->type == StmtLet)
        {
            let *l = (let *)body[i];
            int ct = this->eScope(&l->value, &current);
            int lt = this->types.getTypeId(this->rangeToString(l->dtype.value));
            if (lt != 0)
            {
                if (!this->types.compare(ct, lt))
                {
                    this->fileErrorMessage(l->value.value);

                    cout << "|\t" << Color::BLUE << this->lines[fname.index]
                         << endl;

                    cout << Color::RESET << "|\t" << Color::BLUE;
                    for (int i = 0; i < l->value.value.start; i++)
                        cout << this->lines[l->value.value.index][i];
                    cout << Color::RESET;

                    cout << Color::RED;
                    for (int i = l->value.value.start; i < l->value.value.end;
                         i++)
                        cout << this->lines[l->value.value.index][i];
                    cout << Color::RESET;

                    cout << Color::BLUE;
                    for (int i = l->value.value.end;
                         i < this->lines[l->value.value.index].length(); i++)
                        cout << this->lines[l->value.value.index][i];
                    cout << Color::RESET;

                    cout << endl << "|\t";
                    for (int i = 0; i < l->value.value.start; i++)
                        cout << ' ';

                    cout << Color::RED;
                    for (int i = l->value.value.start; i < l->value.value.end;
                         i++)
                        cout << '^';
                    cout << Color::RESET;

                    cout << endl
                         << Color::CYAN << "wrong value type: type "
                         << Color::RED << this->types.types[ct] << Color::CYAN
                         << " but expected " << Color::RED
                         << this->types.types[lt] << Color::RESET << endl
                         << endl;
                    this->error = true;
                }
            }
            else
                lt = ct;
            current.append(symbol(sType(lt), this->rangeToString(l->name)));
        }
        if (body[i]->type == StmtReturn)
        {
            ret *r = (ret *)body[i];
            int ct = this->eScope(&r->value, &current);
            if (!this->types.compare(ct, rtype))
            {
                this->fileErrorMessage(r->r.index);

                cout << "|\t" << Color::BLUE << this->lines[fname.index]
                     << endl;

                cout << Color::RESET << "|\t" << Color::BLUE;
                for (int i = 0; i < r->r.start; i++)
                    cout << this->lines[r->r.index][i];
                cout << Color::RESET;

                cout << Color::RED;
                for (int i = r->r.start; i < r->r.end; i++)
                    cout << this->lines[r->r.index][i];
                cout << Color::RESET;

                cout << Color::BLUE;
                for (int i = r->r.end; i < this->lines[r->r.index].length();
                     i++)
                    cout << this->lines[r->r.index][i];
                cout << Color::RESET;

                cout << endl << "|\t";
                for (int i = 0; i < r->r.start; i++)
                    cout << ' ';

                cout << Color::RED;
                for (int i = r->r.start; i < r->r.end; i++)
                    cout << '^';
                cout << Color::RESET;

                cout << endl
                     << Color::CYAN << "wrong value type: type " << Color::RED
                     << this->types.types[ct] << Color::CYAN << " but expected "
                     << Color::RED << this->types.types[rtype] << Color::RESET
                     << endl
                     << endl;
                this->error = true;
            }
        }
        if (body[i]->type == StmtExpr)
        {
            expr *e = (expr *)body[i];
            eScope(&e->value, &current);
        }
    }
    return true;
}

std::string unit::op(range data, bool bin = false, bool un = false)
{
    string value = this->rangeToString(data);
    string result;
    if (value == "+")
    {
        result = "add";
    }
    else if (value == "-")
    {
        result = "sub";
    }
    else if (value == "/")
    {
        result = "div";
    }
    else if (value == "*")
    {
        result = "mul";
    }

    if (bin)
        result += "_binary";
    if (un)
        result += "_unary";
    return result;
}

int unit::eScope(node *eptr, GScope *parent)
{
    if (eptr == nullptr)
        return this->types.getTypeId("undefined");
    node &e = *eptr;

    if (e.type == Factor)
    {
        if (e.srcType == TokenName)
        {
            return parent->find(e.value, this);
        }
        if (e.srcType == TokenTrue || e.srcType == TokenFalse)
        {
            return this->types.getTypeId("bool");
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
        }
    }
    else if (e.type == Call)
    {
        string name;
        for (const range &part : e.path)
            name += this->rangeToString(part) + "::";
        name += this->rangeToString(e.value);
        name += '(';
        vector<int> types;
        for (int i = 0; i < e.childs.size(); i++)
        {
            if (i > 0)
                name += ' ';
            node *a = &(e.childs[i]);
            int ct = this->eScope(a, parent);
            name += this->types.types[ct];
            types.push_back(ct);
        }
        name += ')';


        symbol *f = this->globals.getSym(name, this);
        if (f == nullptr || !f->isFunction)
        {
            this->fileErrorMessage(e.value.index);

            cout << Color::RESET << "|\t" << Color::BLUE;
            for (int i = 0; i < e.value.start; i++)
                cout << this->lines[e.value.index][i];
            cout << Color::RESET;

            cout << Color::RED;
            for (int i = e.value.start; i < e.value.end; i++)
                cout << this->lines[e.value.index][i];
            cout << Color::RESET;

            cout << Color::BLUE;
            for (int i = e.value.end; i < this->lines[e.value.index].length();
                 i++)
                cout << this->lines[e.value.index][i];
            cout << Color::RESET;

            cout << endl << "|\t";
            for (int i = 0; i < e.value.start; i++)
                cout << ' ';

            cout << Color::RED;
            for (int i = e.value.start; i < e.value.end; i++)
                cout << '^';
            cout << Color::RESET;

            cout << endl
                 << Color::CYAN << "undefined function name" << endl
                 << endl;
            error = true;
            return this->types.getTypeId("undefined");
        }
        if (f->args.size() != e.childs.size())
        {
            this->fileErrorMessage(e.value.index);

            cout << Color::RESET << "|\t" << Color::BLUE;
            for (int i = 0; i < e.value.start; i++)
                cout << this->lines[e.value.index][i];
            cout << Color::RESET;

            cout << Color::RED;
            for (int i = e.value.start; i < e.value.end; i++)
                cout << this->lines[e.value.index][i];
            cout << Color::RESET;

            cout << Color::BLUE;
            for (int i = e.value.end; i < this->lines[e.value.index].length();
                 i++)
                cout << this->lines[e.value.index][i];
            cout << Color::RESET;

            cout << endl << "|\t";
            for (int i = 0; i < e.value.start; i++)
                cout << ' ';

            cout << Color::RED;
            for (int i = e.value.start; i < e.value.end; i++)
                cout << '^';
            cout << Color::RESET;

            cout << endl
                 << Color::CYAN << "wrong arguments count: count " << Color::RED
                 << e.childs.size() << Color::CYAN << " but expected "
                 << Color::RED << f->args.size() << Color::RESET << endl
                 << endl;
            error = true;
            goto end;
        }
        for (int i = 0; i < e.childs.size(); i++)
        {
            node *a = &(e.childs[i]);
            int ct = types[i];
            name += this->types.types[ct];
            if (!this->types.compare(ct, f->args[i].index))
            {
                this->fileErrorMessage(e.value.index);

                cout << Color::RESET << "|\t" << Color::BLUE;
                for (int i = 0; i < a->value.start; i++)
                    cout << this->lines[a->value.index][i];
                cout << Color::RESET;

                cout << Color::RED;
                for (int i = a->value.start; i < a->value.end; i++)
                    cout << this->lines[a->value.index][i];
                cout << Color::RESET;

                cout << Color::BLUE;
                for (int i = a->value.end;
                     i < this->lines[a->value.index].length(); i++)
                    cout << this->lines[a->value.index][i];
                cout << Color::RESET;

                cout << endl << "|\t";
                for (int i = 0; i < a->value.start; i++)
                    cout << ' ';

                cout << Color::RED;
                for (int i = a->value.start; i < a->value.end; i++)
                    cout << '^';
                cout << Color::RESET;

                cout << endl
                     << Color::CYAN << "wrong value type: type " << Color::RED
                     << this->types.types[ct] << Color::CYAN << " but expected "
                     << Color::RED << this->types.types[f->args[i].index]
                     << Color::RESET << endl
                     << endl;
                error = true;
            }
        }
    end:
        return f->type.index;
    }
    else if (e.type == Binary)
    {
        if (e.childs.size() != 2)
            return this->types.getTypeId("undefined");
        int t1 = this->eScope(&(e.childs[0]), parent);
        int t2 = this->eScope(&(e.childs[1]), parent);
        string n = this->types.types[t1] + "::" + '_' + this->op(e.value, true);
        symbol *f = this->globals.getSym(n, this);
        if (!f)
        {
            this->fileErrorMessage(e.value.index);

            cout << Color::RESET << "|\t" << Color::BLUE;
            for (int i = 0; i < e.value.start; i++)
                cout << this->lines[e.value.index][i];
            cout << Color::RESET;

            cout << Color::RED;
            for (int i = e.value.start; i < e.value.end; i++)
                cout << this->lines[e.value.index][i];
            cout << Color::RESET;

            cout << Color::BLUE;
            for (int i = e.value.end; i < this->lines[e.value.index].length();
                 i++)
                cout << this->lines[e.value.index][i];
            cout << Color::RESET;

            cout << endl << "|\t";
            for (int i = 0; i < e.value.start; i++)
                cout << ' ';

            cout << Color::RED;
            for (int i = e.value.start; i < e.value.end; i++)
                cout << '^';
            cout << Color::RESET;

            cout << endl
                 << Color::CYAN << "undefined function name: operator "
                 << Color::RED << this->rangeToString(e.value) << Color::CYAN
                 << " not found for type " << Color::RED
                 << this->types.types[t1] << Color::RESET << endl
                 << endl;
            error = true;
            return this->types.getTypeId("undefined");
        }
        if (f->args.empty())
        {
            this->error = true;
            return this->types.getTypeId("undefined");
        }
        if (!this->types.compare(t2, f->args[0].index))
        {
            this->fileErrorMessage(e.value.index);

            cout << Color::RESET << "|\t" << Color::BLUE;
            for (int i = 0; i < e.childs[1].value.start; i++)
                cout << this->lines[e.childs[1].value.index][i];
            cout << Color::RESET;

            cout << Color::RED;
            for (int i = e.childs[1].value.start; i < e.childs[1].value.end;
                 i++)
                cout << this->lines[e.childs[1].value.index][i];
            cout << Color::RESET;

            cout << Color::BLUE;
            for (int i = e.childs[1].value.end;
                 i < this->lines[e.childs[1].value.index].length(); i++)
                cout << this->lines[e.childs[1].value.index][i];
            cout << Color::RESET;

            cout << endl << "|\t";
            for (int i = 0; i < e.childs[1].value.start; i++)
                cout << ' ';

            cout << Color::RED;
            for (int i = e.childs[1].value.start; i < e.childs[1].value.end;
                 i++)
                cout << '^';
            cout << Color::RESET;

            cout << endl
                 << Color::CYAN << "wrong value type: type " << Color::RED
                 << this->types.types[t2] << Color::CYAN << " but expected "
                 << Color::RED << this->types.types[f->args[0].index]
                 << Color::RESET << endl
                 << endl;
            error = true;
        }
        return f->type.index;
    }
    else if (e.type == Void)
    {
        return this->types.getTypeId("void");
    }
    else if (e.type == Unary)
    {
        if (e.childs.empty())
            return this->types.getTypeId("undefined");
        int t1 = this->eScope(&(e.childs[0]), parent);
        string n =
            this->types.types[t1] + "::" + '_' + this->op(e.value, false, true);
        symbol *f = this->globals.getSym(n, this);
        if (!f)
        {
            this->fileErrorMessage(e.value.index);

            cout << Color::RESET << "|\t" << Color::BLUE;
            for (int i = 0; i < e.value.start; i++)
                cout << this->lines[e.value.index][i];
            cout << Color::RESET;

            cout << Color::RED;
            for (int i = e.value.start; i < e.value.end; i++)
                cout << this->lines[e.value.index][i];
            cout << Color::RESET;

            cout << Color::BLUE;
            for (int i = e.value.end; i < this->lines[e.value.index].length();
                 i++)
                cout << this->lines[e.value.index][i];
            cout << Color::RESET;

            cout << endl << "|\t";
            for (int i = 0; i < e.value.start; i++)
                cout << ' ';

            cout << Color::RED;
            for (int i = e.value.start; i < e.value.end; i++)
                cout << '^';
            cout << Color::RESET;

            cout << endl
                 << Color::CYAN << "undefined function name: operator "
                 << Color::RED << this->rangeToString(e.value) << Color::CYAN
                 << " not found for type " << Color::RED
                 << this->types.types[t1] << Color::RESET << endl
                 << endl;
            error = true;
            return this->types.getTypeId("undefined");
        }
        return f->type.index;
    }
    return 0;
}
