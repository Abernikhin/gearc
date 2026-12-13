#ifndef C4E7B14E_1008_4260_999E_C34A7A513AEA
#define C4E7B14E_1008_4260_999E_C34A7A513AEA

#include <lexer/lexing.h>
#include <parser/parsing.h>
#include <string>
#include <vector>

class unit;

struct TypeTable
{
    std::vector<std::string> types = {
        "auto", "i8",  "i16", "i32",  "i64",  "f16",
        "f32",  "f64", "c8",  "bool", "void", "undefined",
    };
    bool realType(std::string);
    void append(std::string);
    int getTypeId(std::string);
    bool compare(int, int);
};

struct sType
{
    int index = 0;
    sType(int);

    sType() : index(0) {}
};

struct symbol
{
    std::string name;
    bool isFunction = false;
    sType type;
    symbol(sType, std::string);
    symbol(sType, std::string, bool);
    std::vector<sType> args;
};

struct GScope
{
    std::vector<symbol> symbols;
    void append(symbol);
    virtual int find(range, unit *);
    symbol *getSym(range, unit *);
    symbol *getSym(std::string, unit *);
};

struct scope : GScope
{
    GScope *parent;
    int find(range, unit *);
};

#endif /* C4E7B14E_1008_4260_999E_C34A7A513AEA */
