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
    void compile();
    void log(LogModes);

  private:
    bool error = false;
    std::string input, output;
    
    std::vector<std::string> lines;
    int current = 0;

    std::vector<token> tokens;
    void tokenize();

    std::vector<global> tree;
    void parse();

    void appendToken(range);
    std::string rangeToString(range);
};

#endif /* EECECE5D_CBC6_4065_A658_A03D1F41E112 */
