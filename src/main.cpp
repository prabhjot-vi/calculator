#include <cstdint>
#include <iostream>
#include <ostream>
#include <sstream>
#include <vector>
#include <cctype>

enum class TokenType { Number, LPrame, RPrame, Mul, Div, Plus, Minus };

class Token {
private:
  uint16_t m_value;
  TokenType m_type;

public:
  Token(TokenType type, uint16_t value = 0) : m_type(type), m_value(value) {}

  const std::string toStr() const {
    std::stringstream ss;
    ss << "Token(";

    switch (m_type) {
    case TokenType::Number:
      ss << "Number, " << m_value;
      break;
    case TokenType::LPrame:
      ss << "LPrame";
      break;
    case TokenType::RPrame:
      ss << "RPrame";
      break;
    case TokenType::Div:
      ss << "Div";
      break;
    case TokenType::Mul:
      ss << "Mul";
      break;
    case TokenType::Plus:
      ss << "Plus";
      break;
    case TokenType::Minus:
      ss << "Minus";
      break;
    default:
      ss << "Unknown";
      break;
    }

    ss << ")";

    return ss.str();
  }
};

std::basic_ostream<char> &operator<<(std::basic_ostream<char> &out,
                                      const Token &tkn) {
  out << tkn.toStr();
  return out;
}

std::vector<Token> lexer(const std::string &expr) {
  std::vector<Token> tokens;

  for (const char &ch : expr) {
    if (std::isdigit(ch)) {
      tokens.push_back(Token(TokenType::Number, ch - '0'));
    } else {
      switch (ch) {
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
        tokens.push_back(Token(TokenType::Plus));
        break;
      case '-':
        tokens.push_back(Token(TokenType::Minus));
        break;
      case ' ':
	break;
      default:
	std::cerr << "Unexprected Char: " << ch << std::endl;
	break;
      }
    }
  }

  return tokens;
}

std::basic_ostream<char> &operator<<(std::basic_ostream<char> &out,
                                     const std::vector<Token> &tokens) {
  out << "[ ";
  for (size_t i = 0; i < tokens.size(); ++i) {
    const Token &t = tokens.at(i);

    if (i == tokens.size() - 1) {
      out << t.toStr();
    } else {
      out << t.toStr() << ", ";
    }
  }
  out << " ]";
  
  return out;
}

int main() {
  auto tokens = lexer("2 + 2");
  std::cout << tokens << std::endl;
  return 0;
}
