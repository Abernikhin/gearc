#ifndef BFB19002_91BC_43DE_8BA1_ED48A5485169
#define BFB19002_91BC_43DE_8BA1_ED48A5485169

#include "lexer/lexing.h"
#include <vector>

enum NodeType
{
    Factor,
    Unary,
    Binary,
    Call,
    Void
};

struct node
{
    node(NodeType);
    node();
    ~node();

    NodeType type;
    TokenType srcType;
    range value;
    std::vector<range> path;
    std::vector<node> childs;
};

enum StmtTypes
{
    StmtLet,
    StmtReturn,
    StmtExpr
};

struct statement
{
    StmtTypes type;
    virtual ~statement() = default;
};

struct let : statement
{
    range name;
    node dtype;
    node value;
    ~let() = default;
};

struct ret : statement
{
    range r;
    node value;
    ~ret() = default;
};

struct expr : statement
{
    node value;
    ~expr() = default;
};

enum GlobalTypes
{
    Def
};

struct global
{
    global(GlobalTypes);
    ~global();

    GlobalTypes type;
};

struct argument
{
    argument(range, node);
    ~argument();
    range name;
    node type;
};

struct function : public global
{
    function();
    ~function();
    void free();

    std::vector<range> path;
    range name;
    node dtype;
    std::vector<argument> args;
    std::vector<statement *> body;

    void appendArgument(range, node);
    void appendStatement(statement *);
};

#endif /* BFB19002_91BC_43DE_8BA1_ED48A5485169 */
