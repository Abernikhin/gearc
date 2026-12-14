#ifndef EECECE5D_CBC6_4065_A658_A03D1F41E112
#define EECECE5D_CBC6_4065_A658_A03D1F41E112

#include <string>
#include <vector>

#include "lexer/lexing.h"

#include "parser/parsing.h"

#include "symantic/analyzing.h"

#include "TAC/repr.h"

enum LogModes
{
    Tokens,
    Tree,
    Symbols,
    IR
};

class unit
{
  friend class GScope;
  friend class scope;
  public:
    unit(std::string, std::string);
    ~unit();
    void compile();
    bool compare(range, range);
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

    TypeTable types;
    GScope globals;
    void analyze();

    std::vector<std::string> labels;
    std::vector<std::string> vars;
    std::vector<inst> ir;
    void translate();

    void appendToken(range);
    std::string rangeToString(range);

    bool rangeCompare(range, std::string);
    void peekToken(int);
    void appendNode(function);
    node parseType();
    statement *parseBlock(int);
    node parseExpression();
    void fileErrorMessage(range location);
    range getName();

    bool aScope(range, std::vector<statement*>, GScope*, int);
    int eScope(node, GScope*);
    std::string op(range, bool, bool);

    Operand genExpr(node, Operand);
    Instruction mathChoose(range);
    void genStmt(statement*);
    int getVarIndex(std::string);
    int getLabelIndex(std::string);
    int highLabel;
};

#endif /* EECECE5D_CBC6_4065_A658_A03D1F41E112 */
