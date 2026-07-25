#include "token.hpp"

Token::Token(TokenType type, int value)
    : m_type(type), m_value(value)
{
}

TokenType Token::getType() const
{
    return m_type;
}

int Token::getValue() const
{
    return m_value;
}

std::ostream &operator<<(
    std::ostream &oStr,
    const Token &token)
{
    if (token.getType() == TokenType::Number)
    {
        oStr << "Token(" << token.getType() << ", " << token.getValue() << ')';
    }
    else
    {
        oStr << "Token(" << token.getType() << ')';
    }

    return oStr;
}