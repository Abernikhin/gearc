#ifndef BFB19002_91BC_43DE_8BA1_ED48A5485169
#define BFB19002_91BC_43DE_8BA1_ED48A5485169

#include "lexer/lexing.h"
#include <vector>

enum NodeType
{
    Factor,
    Unary,
    Binary
};

struct node
{
    node(NodeType);
    node();
    ~node();

    NodeType type;
    range value;
    std::vector<node> childs;
};

enum StmtTypes
{
    StmtLet,
    StmtReturn
};

struct statement
{
    statement(StmtTypes);
    ~statement();

    StmtTypes type;
};

struct Return : public statement
{
    Return();
    ~Return();
    node value;
};

struct let : public statement
{
    let();
    ~let();
    range name;
    node dtype;
    node value;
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

    range name;
    node dtype;
    std::vector<argument> args;
    std::vector<statement> body;

    void appendArgument(range, node);
    void appendStatement(statement);
};

#endif /* BFB19002_91BC_43DE_8BA1_ED48A5485169 */
