#include <unit.h>

void unit::analyze()
{
    for (int i = 0; i < this->tree.size(); i++)
    {
        this->globals.append(
            symbol(sType(this->types.getTypeId(
                       this->rangeToString(this->tree[i].dtype.value))),
                   this->tree[i].name));
    }
}
