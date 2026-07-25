#pragma once

#include <ostream>

enum class TokenType
{
    Number,
    LPrame,
    RPrame,
    Mul,
    Div,
    Add,
    Sub
};


std::ostream &operator<<(
    std::ostream &oStr,
    const TokenType &tType);