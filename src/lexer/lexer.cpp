#include <algorithm>
#include <cctype>
#include <unit.h>

using namespace std;

string unit::rangeToString(range r)
{
    if (r.index < 0 || r.index >= static_cast<int>(this->lines.size()) ||
        r.start < 0 || r.end < r.start)
        return "<empty>";

    string result = this->lines[r.index].substr(r.start, r.end - r.start);
    return result;
}

void unit::appendToken(range r)
{
    string s = this->rangeToString(r);
    if (s == "def")
        this->tokens.push_back(token(TokenDef, r));
    else if (s == "let")
        this->tokens.push_back(token(TokenLet, r));
    else if (s == "return")
        this->tokens.push_back(token(TokenRet, r));
    else if (s == "true")
        this->tokens.push_back(token(TokenTrue, r));
    else if (s == "false")
        this->tokens.push_back(token(TokenFalse, r));
    else if (!s.empty() && std::all_of(s.begin(), s.end(), [](unsigned char c)
                                       { return std::isdigit(c); }))
        this->tokens.push_back(token(TokenNumber, r));
    else
        this->tokens.push_back(token(TokenName, r));
}

void unit::tokenize()
{
    range buffer = range(this->current);
    for (int i = 0; i < this->lines[this->current].length(); i++)
    {
        char c = this->lines[this->current][i];
        if (isspace(c))
        {
            if (!buffer.empty())
                this->appendToken(buffer);
            buffer = range(this->current, i + 1);
            continue;
        }
        if (c == '(')
        {
            if (!buffer.empty())
                this->appendToken(buffer);
            buffer = range(this->current, i + 1);
            this->tokens.push_back(
                token(TokenOpen, range(this->current, i, i + 1)));
            continue;
        }
        if (c == ')')
        {
            if (!buffer.empty())
                this->appendToken(buffer);
            buffer = range(this->current, i + 1);
            this->tokens.push_back(
                token(TokenClose, range(this->current, i, i + 1)));
            continue;
        }
        if (c == '{')
        {
            if (!buffer.empty())
                this->appendToken(buffer);
            buffer = range(this->current, i + 1);
            this->tokens.push_back(
                token(TokenBegin, range(this->current, i, i + 1)));
            continue;
        }
        if (c == '}')
        {
            if (!buffer.empty())
                this->appendToken(buffer);
            buffer = range(this->current, i + 1);
            this->tokens.push_back(
                token(TokenEnd, range(this->current, i, i + 1)));
            continue;
        }
        if (c == ':')
        {
            if (!buffer.empty())
                this->appendToken(buffer);
            if (i + 1 < static_cast<int>(this->lines[this->current].size()) &&
                this->lines[this->current][i + 1] == ':')
            {
                buffer = range(this->current, i + 2);
                this->tokens.push_back(
                    token(TokenAccess, range(this->current, i, i + 2)));
                i++;
            }
            else
            {
                buffer = range(this->current, i + 1);
                this->tokens.push_back(
                    token(TokenColon, range(this->current, i, i + 1)));
            }
            continue;
        }
        if (c == ';')
        {
            if (!buffer.empty())
                this->appendToken(buffer);
            buffer = range(this->current, i + 1);
            this->tokens.push_back(
                token(TokenSemicolon, range(this->current, i, i + 1)));
            continue;
        }
        if (c == ',')
        {
            if (!buffer.empty())
                this->appendToken(buffer);
            buffer = range(this->current, i + 1);
            this->tokens.push_back(
                token(TokenComma, range(this->current, i, i + 1)));
            continue;
        }
        if (c == '=')
        {
            if (!buffer.empty())
                this->appendToken(buffer);
            buffer = range(this->current, i + 1);
            this->tokens.push_back(
                token(TokenAssign, range(this->current, i, i + 1)));
            continue;
        }
        if (c == '+' || c == '-' || c == '*' || c == '/')
        {
            if (!buffer.empty())
                this->appendToken(buffer);
            buffer = range(this->current, i + 1);

            TokenType type = TokenPlus;
            if (c == '-')
                type = TokenMinus;
            else if (c == '*')
                type = TokenMultiply;
            else if (c == '/')
                type = TokenDivide;

            this->tokens.push_back(
                token(type, range(this->current, i, i + 1)));
            continue;
        }
        else
        {
            ++buffer;
        }
    }
    if (!buffer.empty())
        this->appendToken(buffer);
    this->current++;
}
