#include <unit.h>

node unit::parseExpression()
{
    const auto parsePrimary = [this]() -> node
    {
        if (this->peek == nullptr)
        {
            this->error = true;
            return node(Factor);
        }

        if (this->peek->type == TokenName)
        {
            std::vector<range> names;
            names.push_back(this->peek->value);
            this->peekToken(1);

            while (this->peek != nullptr &&
                   this->peek->type == TokenAccess)
            {
                this->peekToken(1);
                if (this->peek == nullptr ||
                    this->peek->type != TokenName)
                {
                    this->error = true;
                    return node(Factor);
                }

                names.push_back(this->peek->value);
                this->peekToken(1);
            }

            const bool isCall =
                this->peek != nullptr && this->peek->type == TokenOpen;
            node result(isCall ? Call : Factor);
            result.srcType = TokenName;
            result.value = names.back();
            result.path.assign(names.begin(), names.end() - 1);

            if (!isCall)
                return result;

            this->peekToken(1);
            if (this->peek == nullptr)
            {
                this->error = true;
                return result;
            }

            while (this->peek->type != TokenClose)
            {
                const int argumentStart = this->i;
                result.childs.push_back(this->parseExpression());
                if (this->error || this->i == argumentStart)
                    return result;

                if (this->peek == nullptr ||
                    this->peek->type == TokenClose)
                    break;

                if (this->peek->type != TokenComma)
                {
                    this->error = true;
                    return result;
                }

                this->peekToken(1);
                if (this->peek == nullptr ||
                    this->peek->type == TokenClose)
                {
                    this->error = true;
                    return result;
                }
            }

            if (this->peek == nullptr ||
                this->peek->type != TokenClose)
            {
                this->error = true;
                return result;
            }
            this->peekToken(1);
            return result;
        }

        if (this->peek->type == TokenNumber ||
            this->peek->type == TokenTrue ||
            this->peek->type == TokenFalse)
        {
            node result(Factor);
            result.srcType = this->peek->type;
            result.value = this->peek->value;
            this->peekToken(1);
            return result;
        }

        if (this->peek->type == TokenOpen)
        {
            this->peekToken(1);
            node result = this->parseExpression();
            if (this->peek == nullptr || this->peek->type != TokenClose)
            {
                this->error = true;
                return node(Factor);
            }
            this->peekToken(1);
            return result;
        }

        this->error = true;
        return node(Factor);
    };

    const auto parseUnary =
        [this, &parsePrimary](auto &&parseUnaryRef) -> node
    {
        if (this->peek == nullptr)
        {
            this->error = true;
            return node(Factor);
        }

        if (this->peek->type == TokenMinus ||
            this->peek->type == TokenPlus)
        {
            const range op = this->peek->value;
            this->peekToken(1);

            node result(Unary);
            result.value = op;
            result.childs.push_back(parseUnaryRef(parseUnaryRef));
            return result;
        }

        return parsePrimary();
    };

    const auto parseTerm = [this, &parseUnary]() -> node
    {
        node left = parseUnary(parseUnary);
        while (this->peek != nullptr &&
               (this->peek->type == TokenMultiply ||
                this->peek->type == TokenDivide))
        {
            const range op = this->peek->value;
            this->peekToken(1);
            node right = parseUnary(parseUnary);

            node result(Binary);
            result.value = op;
            result.childs.push_back(left);
            result.childs.push_back(right);
            left = result;
        }
        return left;
    };

    node left = parseTerm();
    while (this->peek != nullptr &&
           (this->peek->type == TokenPlus || this->peek->type == TokenMinus))
    {
        const range op = this->peek->value;
        this->peekToken(1);
        node right = parseTerm();

        node result(Binary);
        result.value = op;
        result.childs.push_back(left);
        result.childs.push_back(right);
        left = result;
    }

    return left;
}
