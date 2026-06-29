#include <cstdint>
#include <iostream>
#include <optional>
#include <ostream>
#include <sstream>
#include <variant>
#include <vector>
#include <cctype>

enum class TokenType
{
  Number,
  LPrame,
  RPrame,
  Mul,
  Div,
  Plus,
  Minus
};

class Token
{
private:
  int m_value;
  TokenType m_type;

public:
  Token(TokenType type, int value = 0) : m_type(type), m_value(value) {}

  const std::string toStr() const
  {
    std::stringstream ss;
    ss << "Token(";

    switch (m_type)
    {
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
                                     const Token &tkn)
{
  out << tkn.toStr();
  return out;
}

std::vector<Token> lexer(const std::string &expr)
{
  std::vector<Token> tokens;

  for (const char &ch : expr)
  {
    if (std::isdigit(ch))
    {
      tokens.push_back(Token(TokenType::Number, ch - '0'));
    }
    else
    {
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
                                     const std::vector<Token> &tokens)
{
  out << "[ ";
  for (size_t i = 0; i < tokens.size(); ++i)
  {
    const Token &t = tokens.at(i);

    if (i == tokens.size() - 1)
    {
      out << t.toStr();
    }
    else
    {
      out << t.toStr() << ", ";
    }
  }
  out << " ]";

  return out;
}

// TODO: parser
// expr := (opr num1 num1) | (opr expr expr)
// opr := mul | dev | add | sub

enum class Operation
{
  Mul,
  Div,
  Add,
  Sub
};

std::basic_ostream<char> &operator<<(std::basic_ostream<char> &out,
                                     const Operation &oper)
{
  out << "Operation(";
  switch (oper)
  {
  case Operation::Mul:
    out << "Mul";
    break;
  case Operation::Div:
    out << "Div";
    break;
  case Operation::Add:
    out << "Add";
    break;
  case Operation::Sub:
    out << "Sub";
    break;

  default:
    out << "Unknown";
    break;
  }
  out << ")";

  return out;
}

class Expression
{
private:
  Operation m_oper;
  std::variant<int, Expression *> m_lVal;
  std::variant<int, Expression *> m_rVal;

public:
  Expression(Operation oper, std::variant<int, Expression *> lVal,
             std::variant<int, Expression *> rVal)
      : m_oper(oper), m_lVal(lVal), m_rVal(rVal) {}

  std::string toStr(int depth = 0) const
  {
    std::stringstream ss;

    if (depth == 0)
    {
      ss << "(";
    }
    else
    {
      ss << "\n";
      for (int i = 0; i < depth; ++i)
      {
        ss << '\t';
      }
      ss << "(";
    }

    ss << m_oper << ", ";

    std::vector<std::variant<int, Expression *>> valList = {m_rVal, m_lVal};

    for (int i = 0; i < 2; ++i)
    {
      auto val = valList.at(i);
      if (std::holds_alternative<int>(val))
      {
        if (i == 1)
        {
          ss << std::get<int>(val);
        }
        else
        {
          ss << std::get<int>(val) << ", ";
        }
      }
      else if (std::holds_alternative<Expression *>(val))
      {
        if (i == 1)
        {
          ss << std::get<Expression *>(val)->toStr(depth + 1) << "\n";
          for (int i = 0; i < depth; ++i)
          {
            ss << '\t';
          }
        }
        else
        {
          ss << std::get<Expression *>(val)->toStr(depth + 1) << ",";
        }
      }
      else
      {
        std::cerr << "vale is not valid\n";
        exit(0);
      }
    }

    ss << ")";
    
    return ss.str();
  }

  // TODO: free the vals
};

Expression parser(const std::vector<Token> tokens)
{
  Expression root(Operation::Add,
                  new Expression(Operation::Sub,
                                 new Expression(Operation::Div, 10, 2),
                                 new Expression(Operation::Add, 2, 3)),
                  new Expression(Operation::Mul, 20, 7));

  return root;
}

// TODO: interpretator

int main()
{
  auto tokens = lexer("2 + 2");
  std::cout << tokens << std::endl;
  auto root = parser(tokens);
  std::cout << root.toStr() << '\n';
  return 0;
}
