#include "AST.hpp"
#include "Lexer.hpp"
#include <vector>

class Parser {
  std::vector<Token> tokens;
  size_t pos;
  std::string last_text;

  Token current() const;
  void advance();

  bool match(TokenType type);

  void expect(TokenType, const std::string &error);

  Expr parseExpr();

  Expr parseLet();

  Expr parseBinary(int min_precedence = 0);

  Expr parsePrimary();

  int getPrecedence(TokenType type);

public:
  Parser(const std::vector<Token> &tok) : tokens(tok) {}

  Expr parse() { return parseExpr(); }
};
