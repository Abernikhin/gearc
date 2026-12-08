#include <unit.h>

node unit::parseExpression() {
    node n(Factor);
    if(this->peek->type == TokenName) {
        n.value = this->peek->value;
        this->peekToken(1);
        if(this->peek->type == TokenSemicolon) {
            return n;
        }
    }
    return n;
}
