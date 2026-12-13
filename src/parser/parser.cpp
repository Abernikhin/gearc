#include "colors.h"
#include "lexer/lexing.h"
#include <iostream>
#include <unit.h>

using namespace std;

bool unit::rangeCompare(range r, string s)
{
    if (this->rangeToString(r) == s)
        return true;
    return false;
}

void unit::appendNode(function f) { this->tree.push_back(f); }

void unit::peekToken(int step)
{
    this->i += step;
    if (this->i < 0 || this->i >= static_cast<int>(this->tokens.size()))
    {
        this->peek = nullptr;
        this->next = nullptr;
        return;
    }

    this->peek = &this->tokens[this->i];
    this->next = this->i + 1 < static_cast<int>(this->tokens.size())
                     ? &this->tokens[this->i + 1]
                     : nullptr;
}

node unit::parseType()
{
    if (this->peek->type == TokenName)
    {
        node n(Factor);
        n.value = this->peek->value;
        return n;
    }
    node n(Factor);
    n.value = this->peek->value;
    return n;
}

void unit::fileErrorMessage(range location)
{
    cout << Color::CYAN << this->input << ':' << location.index + 1
         << Color::RESET << endl;
}

statement *unit::parseBlock(int index)
{
    statement *s = nullptr;

    if (this->peek->type == TokenRet)
    {
        ret *r = new ret;
        r->r = this->peek->value;
        this->peekToken(1);
        if(this->peek->type != TokenSemicolon) r->value = parseExpression();
        else r->value.type = NodeType::Void;
        s = r;
        s->type = StmtReturn;
    }

    else if (this->peek->type == TokenLet)
    {
        if (this->next->type != TokenName)
        {
            this->fileErrorMessage(this->next->value);

            cout << "|\t" << Color::BLUE;
            cout << this->lines[index];
            cout << Color::RESET << endl;
            cout << "|\t" << Color::BLUE;
            for (int i = 0; i < this->next->value.start; i++)
                cout << this->lines[this->next->value.index][i];
            cout << Color::RESET;

            cout << Color::RED;
            for (int i = this->next->value.start; i < this->next->value.end;
                 i++)
                cout << this->lines[this->next->value.index][i];
            cout << Color::RESET;

            cout << Color::BLUE;
            for (int i = this->next->value.end;
                 i < this->lines[this->next->value.index].length(); i++)
                cout << this->lines[this->next->value.index][i];
            cout << Color::RESET << endl;

            cout << "|\t";
            for (int i = 0; i < this->next->value.start; i++)
                cout << ' ';

            cout << Color::RED;
            for (int i = this->next->value.start; i < this->next->value.end;
                 i++)
                cout << '^';
            cout << Color::RESET;

            cout << endl
                 << Color::CYAN << "wrong name for variable: '"
                 << this->rangeToString(this->next->value) << Color::RED
                 << Color::CYAN << '\'' << Color::RESET << endl
                 << endl;
            this->error = true;
            return nullptr;
        }
        let *l = new let;
        this->peekToken(1);
        l->dtype.value = range(0, 0, 0);
        l->name = this->peek->value;
        if (this->next->type == TokenColon)
        {
            this->peekToken(2);
            l->dtype = this->parseType();
        }
        if (this->next->type == TokenAssign)
        {
            this->peekToken(2);
            l->value = this->parseExpression();
        }
        s = l;
        s->type = StmtLet;
    }

    else
    {
        expr *e = new expr;
        e->value = this->parseExpression();
        s = e;
        s->type = StmtExpr;
    }

    return s;
}

void unit::parse()
{
    this->peekToken(0);
    while (this->i < this->tokens.size())
    {
        if (this->peek->type == TokenDef)
        {
            function f;
            if (this->next->type != TokenName)
            {
                this->fileErrorMessage(this->next->value);

                cout << "|\t" << Color::BLUE;
                for (int i = 0; i < this->next->value.start; i++)
                    cout << this->lines[this->next->value.index][i];
                cout << Color::RESET;

                cout << Color::RED;
                for (int i = this->next->value.start; i < this->next->value.end;
                     i++)
                    cout << this->lines[this->next->value.index][i];
                cout << Color::RESET;

                cout << Color::BLUE;
                for (int i = this->next->value.end;
                     i < this->lines[this->next->value.index].length(); i++)
                    cout << this->lines[this->next->value.index][i];
                cout << Color::RESET << endl;

                cout << "|\t";
                for (int i = 0; i < this->next->value.start; i++)
                    cout << ' ';

                cout << Color::RED;
                for (int i = this->next->value.start; i < this->next->value.end;
                     i++)
                    cout << '^';
                cout << Color::RESET;

                cout << endl
                     << Color::CYAN << "wrong name for function: '"
                     << Color::RED << this->rangeToString(this->next->value)
                     << Color::CYAN << '\'' << Color::RESET << endl
                     << endl;
                this->error = true;
                return;
            }
            this->peekToken(1);
            if (this->next->type == TokenAccess)
            {
                while (true)
                {
                    if (this->next->type == TokenAccess)
                    {
                        f.path.push_back(this->peek->value);
                        peekToken(2);
                        continue;
                    }
                    f.name = this->peek->value;
                    break;
                }
            } else {
                f.name = this->peek->value;
            }

            if (this->next->type == TokenOpen)
            {
                this->peekToken(2);
                vector<range> names;
                while (this->peek->type != TokenClose)
                {
                    if (this->peek->type == TokenName)
                    {
                        names.push_back(this->peek->value);
                        if (this->next->type == TokenComma)
                        {
                            peekToken(2);
                            continue;
                        }
                        if (this->next->type == TokenColon)
                        {
                            peekToken(2);
                            node type = parseType();
                            for (int j = 0; j < names.size(); j++)
                            {
                                f.appendArgument(names[j], type);
                            }
                            peekToken(1);
                            if (this->peek->type == TokenComma)
                            {
                                names.clear();
                                peekToken(1);
                            }
                        }
                    }
                }
            }

            if (this->next->type == TokenColon)
            {
                this->peekToken(2);
                f.dtype = this->parseType();
                this->peekToken(1);
            }
            else
                this->peekToken(1);

            if (this->peek->type == TokenBegin)
            {
                this->peekToken(1);
                while (this->peek != nullptr && this->peek->type != TokenEnd)
                {
                    f.appendStatement(this->parseBlock(f.name.index));
                    this->peekToken(1);
                }
                if (this->peek == nullptr)
                {
                    this->error = true;
                    return;
                }
            }

            appendNode(f);
        }
        this->peekToken(1);
    }
}
