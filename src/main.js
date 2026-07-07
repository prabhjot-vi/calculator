const TokenType = {
  Number: 0,
  LPrame: 1,
  RPrame: 2,
  Mul: 3,
  Div: 4,
  Add: 5,
  Sub: 6,
}

class Token {
  type;
  value;

  constructor(type, value = 0) {
    this.type = type;
    this.value = value;
  }
}

function parse(input) {
  const tokens = [];

  for (let index = 0; index < input.length; ++index) {
    const ch = input.at(index);

    switch (ch) {
      case '(':
        tokens.push(new Token(TokenType.LPrame));
        break;
      case ')':
        tokens.push(new Token(TokenType.RPrame));
        break;
      case '*':
        tokens.push(new Token(TokenType.Mul));
        break;
      case '/':
        tokens.push(new Token(TokenType.Div));
        break;
      case '+':
        tokens.push(new Token(TokenType.Add));
        break;
      case '-':
        tokens.push(new Token(TokenType.Sub));
        break;
      case ' ':
        break;
      default:
        {
          if (!Number.isNaN(parseInt(ch))) {
            let numStr = "";

            while (
              index < input.length
              && !Number.isNaN(parseInt(input.at(index)))
            ) {
              numStr += input.at(index);
              ++index;
            }
            --index;

            tokens.push(new Token(TokenType.Number, parseInt(numStr)));
          }
          else {
            console.error("Unknown Char: " + ch);
          }
        }
        break;
    }
  }

  return tokens;
}

function main() {
  const input = "10 + 2 - 3 ( 50 / 2)";
  console.log("input: " + input);

  const tokens = parse(input);
  console.log("tokens: ");
  console.log(tokens);
}
main();