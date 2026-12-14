#include "unit.h"
#include "colors.h"
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

unit::unit(std::string input, std::string output)
{
    this->input = input;
    this->output = output;

    std::ifstream in(input);
    if (!in.is_open())
    {
        this->error = true;
        cout << Color::RED << "[  failure] " << Color::RESET << "open file - "
             << input << endl;
        return;
    }

    std::string line;

    while (std::getline(in, line))
        this->lines.push_back(line);

    in.close();
}

void unit::log(LogModes m)
{
    if (m == LogModes::Tokens)
    {
        for (int i = 0; i < this->tokens.size(); i++)
        {
            cout << "Token(" << this->tokens[i].type << ", \""
                 << this->rangeToString(this->tokens[i].value) << "\" )"
                 << endl;
        }
    }
    else if (m == LogModes::Tree)
    {
        const auto logNode = [this](const node &n, const string &indent,
                                    auto &&logNodeRef) -> void
        {
            if (n.value.empty() && n.path.empty() && n.childs.empty())
            {
                cout << indent << "<empty>" << endl;
                return;
            }

            const char *type = "unknown";
            switch (n.type)
            {
            case NodeType::Factor:
                type = "Factor";
                break;
            case NodeType::Unary:
                type = "Unary";
                break;
            case NodeType::Binary:
                type = "Binary";
                break;
            case NodeType::Call:
                type = "Call";
                break;
            }

            cout << indent << type << ": ";
            if (n.value.empty())
                cout << "<empty>";
            else
                cout << this->rangeToString(n.value);
            if (!n.path.empty())
            {
                cout << " path: ";
                for (const range &part : n.path)
                    cout << this->rangeToString(part) << "::";
            }
            cout << endl;

            if (n.childs.empty())
            {
                cout << indent << "  children: <empty>" << endl;
                return;
            }

            for (const node &child : n.childs)
                logNodeRef(child, indent + "  ", logNodeRef);
        };

        cout << "Tree:" << endl;
        if (this->tree.empty())
        {
            cout << "  <empty>" << endl;
            return;
        }

        for (int i = 0; i < static_cast<int>(this->tree.size()); i++)
        {
            const function &f = this->tree[i];

            cout << "  Function:" << endl;
            cout << "    name: "
                 << (f.name.empty() ? "<empty>" : this->rangeToString(f.name))
                 << endl;

            cout << "    dtype:" << endl;
            logNode(f.dtype, "      ", logNode);

            cout << "    args:";
            if (f.args.empty())
            {
                cout << " <empty>";
            }
            else
            {
                for (int j = 0; j < static_cast<int>(f.args.size()); j++)
                {
                    cout << endl
                         << "      " << j << ": "
                         << (f.args[j].name.empty()
                                 ? "<empty>"
                                 : this->rangeToString(f.args[j].name));
                    cout << endl << "        type:" << endl;
                    logNode(f.args[j].type, "          ", logNode);
                }
            }
            cout << endl;

            cout << "    body:";
            if (f.body.empty())
            {
                cout << " <empty>";
            }
            else
            {
                for (int j = 0; j < static_cast<int>(f.body.size()); j++)
                {
                    cout << endl << "      " << j << ": ";
                    const statement *s = f.body[j];
                    if (s == nullptr)
                    {
                        cout << "<null statement>" << endl;
                        continue;
                    }

                    switch (s->type)
                    {
                    case StmtLet:
                    {
                        const let &stmt = static_cast<const let &>(*s);
                        cout << "let" << endl
                             << "        name: "
                             << (stmt.name.empty()
                                     ? "<empty>"
                                     : this->rangeToString(stmt.name))
                             << endl
                             << "        dtype:" << endl;
                        logNode(stmt.dtype, "          ", logNode);
                        cout << "        value:" << endl;
                        logNode(stmt.value, "          ", logNode);
                        break;
                    }
                    case StmtReturn:
                    {
                        const ret &stmt = static_cast<const ret &>(*s);
                        cout << "return" << endl << "        value:" << endl;
                        logNode(stmt.value, "          ", logNode);
                        break;
                    }
                    case StmtExpr:
                    {
                        const expr &stmt = static_cast<const expr &>(*s);
                        cout << "expression:" << endl;
                        logNode(stmt.value, "        ", logNode);
                        break;
                    }
                    default:
                        cout << "<unknown statement>" << endl;
                        break;
                    }
                }
            }
            cout << endl;
        }
    }
    else if (m == LogModes::Symbols)
    {
        cout << "Symbols:" << endl;
        if (this->globals.symbols.empty())
        {
            cout << "  <empty>" << endl;
            return;
        }

        for (const symbol &entry : this->globals.symbols)
        {
            cout << "  " << (entry.isFunction ? "function" : "variable") << " "
                 << (entry.name.empty() ? "<empty>"
                                        : entry.name)
                 << endl
                 << "    isFunction: " << (entry.isFunction ? "true" : "false")
                 << endl
                 << "    type: ";

            if (entry.type.index < 0 ||
                entry.type.index >= static_cast<int>(this->types.types.size()))
            {
                cout << "<unknown>";
            }
            else
            {
                cout << this->types.types[entry.type.index];
            }
            cout << " (id " << entry.type.index << ")" << endl;
        }
    }
    else if (m == LogModes::IR)
    {
        const auto instructionName = [](Instruction instruction) -> const char *
        {
            switch (instruction)
            {
            case Set:
                return "Set";
            case Add:
                return "Add";
            case Sub:
                return "Sub";
            case Mul:
                return "Mul";
            case Div:
                return "Div";
            case Label:
                return "Label";
            case Jump:
                return "Jump";
            case Arg:
                return "Arg";
            case CallInst:
                return "Call";
            case Return:
                return "Return";
            }
            return "<unknown instruction>";
        };

        const auto logOperand = [this](const Operand &operand)
        {
            switch (operand.mode)
            {
            case None:
                cout << "<unused>";
                break;
            case Digit:
                cout << Color::CYAN;
                cout << operand.data;
                cout << Color::RESET;
                break;
            case Variable:
                cout << Color::GREEN;
                cout << "var[" << operand.data << "]";
                if (operand.data >= 0 &&
                    operand.data < static_cast<int>(this->vars.size()))
                    cout << "(" << this->vars[operand.data] << ")";
                cout << Color::RESET;
                break;
            case Address:
                cout << Color::CYAN;
                cout << "label[" << operand.data << "]";
                if (operand.data >= 0 &&
                    operand.data < static_cast<int>(this->labels.size()))
                    cout << "(" << this->labels[operand.data] << ")";
                cout << Color::RESET;
                break;
            case Special:
                cout << Color::YELLOW;
                cout << "special(" << operand.data << ")";
                cout << Color::RESET;
                break;
            default:
                cout << Color::RED;
                cout << "<unknown operand mode>";
                cout << Color::RESET;
                break;
            }
        };

        const auto logLabel = [this](int index)
        {
            cout << Color::CYAN;
            cout << "label[" << index << "]";
            if (index >= 0 && index < static_cast<int>(this->labels.size()))
                cout << "(" << this->labels[index] << ")";
            else
                cout << "(<unknown>)";
            cout << Color::RESET;
        };

        cout << "IR:" << endl;
        if (this->ir.empty())
        {
            cout << "  <empty>" << endl;
            return;
        }

        for (int i = 0; i < static_cast<int>(this->ir.size()); i++)
        {
            const inst &instruction = this->ir[i];
            cout << "  " << Color::CYAN << i << Color::RESET << ": "
                 << Color::YELLOW << instructionName(instruction.i)
                 << Color::RESET;
            if (instruction.i == Label)
            {
                cout << " " << Color::BLUE << "name=" << Color::RESET;
                logLabel(instruction.dst.data);
            }
            else if (instruction.i == CallInst)
            {
                cout << " " << Color::BLUE << "target=" << Color::RESET;
                logLabel(instruction.dst.data);
            }
            else
            {
                cout << " " << Color::BLUE << "dst=" << Color::RESET;
                logOperand(instruction.dst);
                cout << " " << Color::BLUE << "src1=" << Color::RESET;
                logOperand(instruction.src1);
                cout << " " << Color::BLUE << "src0=" << Color::RESET;
                logOperand(instruction.src0);
            }
            cout << endl;
        }
    }
}

void unit::compile()
{
    if (this->error)
        return;

    cout << Color::CYAN << "[compiling] " << Color::RESET << input << endl;

    while (this->current < static_cast<int>(this->lines.size()))
        this->tokenize();
    cout << Color::BLUE << "[   lexing] " << Color::RESET;

    if (this->error)
    {
        cout << Color::RED << "failure" << Color::RESET << endl << endl;
        return;
    }

    cout << Color::GREEN << "passed" << Color::RESET << endl;

    this->parse();
    cout << Color::BLUE << "[  parsing] " << Color::RESET;

    if (this->error)
    {
        cout << Color::RED << "failure" << Color::RESET << endl << endl;
    }

    else
        cout << Color::GREEN << "passed" << Color::RESET << endl;

    this->analyze();
    cout << Color::BLUE << "[analyzing] " << Color::RESET;

    if (this->error)
    {
        cout << Color::RED << "failure" << Color::RESET << endl << endl;
        return;
    }

    cout << Color::GREEN << "passed" << Color::RESET << endl;

    this->translate();
    cout << Color::BLUE << "[       IR] " << Color::RESET;

    if (this->error)
    {
        cout << Color::RED << "failure" << Color::RESET << endl << endl;
        return;
    }

    cout << Color::GREEN << "passed" << Color::RESET << endl;

    cout << Color::GREEN << "[  compile] " << Color::RESET << input << " >> "
         << output << endl
         << endl;
}

unit::~unit()
{
    for (int i = 0; i < this->tree.size(); i++)
    {
        this->tree[i].free();
    }
}

bool unit::compare(range s1, range s0)
{
    return rangeToString(s1) == rangeToString(s0);
}
