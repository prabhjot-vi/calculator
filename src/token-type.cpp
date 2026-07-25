#include "token-type.hpp"


std::ostream &operator<<(
    std::ostream &oStr,
    const TokenType &tType)
{
    switch (tType)
    {
    case TokenType::Number:
        oStr << "Number";
        break;
    case TokenType::LPrame:
        oStr << "LPrame";
        break;
    case TokenType::RPrame:
        oStr << "RPrame";
        break;
    case TokenType::Mul:
        oStr << "Mul";
        break;
    case TokenType::Div:
        oStr << "Div";
        break;
    case TokenType::Add:
        oStr << "Add";
        break;
    case TokenType::Sub:
        oStr << "Sub";
        break;
    
    default:
        oStr << "Unknown";
        break;
    }

    return oStr;
}