#include <cctype>
#include <string>
#include <vector>

enum class TokenType {
  KEYWORD_LET,
  KEYWORD_IN,
  KEYWORD_REC,
  IDENTIFIER,
  NUMBER,
  OPERATOR_EQ,
  OPERATOR_PLUS,
  OPERATOR_MINUS,
  OPERATOR_MUL,
  OPERATOR_DIV,
  LPAREN,
  RPAREN,
  COMMA,
  ARROW,
  PIPE,
  INDENT,
  DEDENT,
  END
};

struct Token {
  TokenType type;
  std::string text;
  int line, column;
};

class Lexer {
  std::string source;
  size_t pos = 0;
  int line = 1, col = 1;

  char peek() const;
  char advance();

  void skipWhitespace();

  Token readIdentifier();

  Token readNumber();

public:
  Lexer(const std::string &src) : source(src) {}

  std::vector<Token> tokenize();
};
