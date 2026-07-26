#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <sstream>
#include <ostream>

#include "token.hpp"

std::vector<Token> parse(const std::string &input)
{
    std::vector<Token> tokens;

    for (size_t index = 0; index < input.length(); ++index)
    {
        const char ch = input.at(index);

        switch (ch)
        {
        case '(':
            tokens.push_back(Token(TokenType::LPrame));
            break;
        case ')':
            tokens.push_back(Token(TokenType::RPrame));
            break;
        case '*':
            tokens.push_back(Token(TokenType::Mul));
            break;
        case '/':
            tokens.push_back(Token(TokenType::Div));
            break;
        case '+':
            tokens.push_back(Token(TokenType::Add));
            break;
        case '-':
            tokens.push_back(Token(TokenType::Sub));
            break;
        case ' ':
            break;
        default:
        {
            if (std::isdigit(ch))
            {
                std::stringstream numStr;

                while (index < input.length() && std::isdigit(input.at(index)))
                {
                    numStr << input.at(index);
                    ++index;
                }
                --index;

                try
                {
                    const int num{std::stoi(numStr.str())};
                    tokens.push_back(Token(TokenType::Number, num));
                }
                catch (std::invalid_argument &ex)
                {
                    std::cout << "Invalid char: " << ex.what() << '\n';
                }
                catch (std::out_of_range &ex)
                {
                    std::cout << "Out of range: " << ex.what() << '\n';
                }
            }
            else
            {
                std::cerr << "Unknown Char: " << ch << '\n';
            }
        }
        break;
        }
    }

    return tokens;
}

std::ostream &operator<<(
    std::ostream &oStr,
    const std::vector<Token> &tokens)
{
    oStr << "Vec<Token> [\n";
    for (size_t index = 0; index < tokens.size(); ++index)
    {
        const Token &token{tokens.at(index)};

        if (index == tokens.size() - 1)
        {
            oStr << '\t' << token << '\n';
        }
        else
        {
            oStr << '\t' << token << ',' << '\n';
        }
    }
    oStr << ']';

    return oStr;
}

enum class Operation {
    Addition,
    Subtraction,
    Multiplication,
    Division
};

struct Expression {
    std::variant<int, Expression*> operand1;
    Operation operation;
    std::variant<int, Expression*> operand2;
};

int main()
{
    // const std::string input{"10 + 2 - 3 ( 50 / 2)"};
    const std::string input{"2 + 2"};
    std::cout << input << '\n';

    const std::vector<Token> tokens = parse(input);
    std::cout << tokens << '\n';
    return 0;
}