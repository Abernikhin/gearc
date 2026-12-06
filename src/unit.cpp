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
        cout << Color::RED << "[failure] " << Color::RESET << "open file - "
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
}

void unit::compile()
{
    cout << Color::CYAN << "[compiling] " << Color::RESET << input << endl;

    if (this->error)
        return;
    cout << Color::BLUE << "[   lexing] " << Color::RESET;
    while (this->current < static_cast<int>(this->lines.size()))
        this->tokenize();
    cout << Color::GREEN << "passed" << Color::RESET << endl;
    if (this->error)
        return;
    cout << Color::BLUE << "[  parsing] " << Color::RESET;
    this->parse();
    cout << Color::GREEN << "passed" << Color::RESET << endl;

    cout << Color::GREEN << "[  compile] " << Color::RESET << input << " >> "
         << output << endl << endl;
}
