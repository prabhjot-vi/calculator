#pragma once

#include "token-type.hpp"

#include <ostream>

class Token
{
private:
    TokenType m_type;
    int m_value;

public:
    Token(TokenType type, int value = 0);

    TokenType getType() const;
    int getValue() const;
};

std::ostream &operator<<(
    std::ostream &oStr,
    const Token &tokens);