#include "unit.h"

using namespace std;

int main(int argc, char **argv)
{

    int i = 1;
    while (i < argc)
    {
        string input = argv[i];
        string output = "a.out";

        unit u(input, output);
        
        u.compile();
        u.log(LogModes::Symbols);

        i++;
    }

    return 0;
}
