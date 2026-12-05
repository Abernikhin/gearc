#include "colors.h"
#include <iostream>

using namespace std;

int main(int argc, char **argv)
{

    int i = 1;
    while (i < argc)
    {
        string input = argv[i];
        string output = "a.out";

        cout << Color::GREEN << "[compile] " << Color::RESET << input << " >> "
             << output << endl;

        i++;
    }

    return 0;
}
