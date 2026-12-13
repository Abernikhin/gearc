#ifndef B7A3FC75_7CF5_43A1_B4BD_1CC8B443364A
#define B7A3FC75_7CF5_43A1_B4BD_1CC8B443364A

#include <string>
enum TokenType
{
    TokenName,
    TokenNumber,

    TokenOpen,
    TokenClose,
    TokenBegin,
    TokenEnd,

    TokenAssign,

    TokenColon,
    TokenAccess,
    TokenSemicolon,
    TokenComma,

    TokenDef,
    TokenLet,
    TokenRet,
    TokenTrue,
    TokenFalse,

    TokenPlus,
    TokenMinus,
    TokenMultiply,
    TokenDivide
};

struct range
{
    int index, start, end;
    range(int, int, int);
    range(int, int);
    range(int);
    range();
    bool operator==(range);
    bool empty() const;
    void operator++();
};

struct token
{
    token(TokenType, range);

    TokenType type;
    range value;
};

#endif /* B7A3FC75_7CF5_43A1_B4BD_1CC8B443364A */
