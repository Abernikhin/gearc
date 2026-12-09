#ifndef EECECE5D_CBC6_4065_A658_A03D1F41E112
#define EECECE5D_CBC6_4065_A658_A03D1F41E112

#include <string>
#include <vector>

#include "lexer/lexing.h"

#include "parser/parsing.h"

enum LogModes
{
    Tokens,
    Tree,
    Symbols
};

class unit
{
  public:
    unit(std::string, std::string);
    ~unit();
    void compile();
    void log(LogModes);

  private:
    bool error = false;
    std::string input, output;

    std::vector<std::string> lines;
    int current = 0;

    std::vector<token> tokens;
    void tokenize();

    token *peek, *next;
    int i = 0;
    std::vector<function> tree;
    void parse();

    void appendToken(range);
    std::string rangeToString(range);

    bool rangeCompare(range, std::string);
    void peekToken(int);
    void appendNode(function);
    node parseType();
    statement* parseBlock(int);
    node parseExpression();
    void fileErrorMessage();
};

#endif /* EECECE5D_CBC6_4065_A658_A03D1F41E112 */
