#include "../include/Parser.hpp"

char opToChar(TokenType type) {
  switch (type) {
  case TokenType::OPERATOR_PLUS:
    return '+';
  case TokenType::OPERATOR_MINUS:
    return '-';
  case TokenType::OPERATOR_MUL:
    return '*';
  case TokenType::OPERATOR_DIV:
    return '/';
  case TokenType::OPERATOR_EQ:
    return '=';
  default:
    throw std::runtime_error("Not a binary operator");
  }
}

Token Parser::current() const { return tokens[pos]; }

void Parser::advance() {
  if (pos < tokens.size()) {
    last_text = tokens[pos].text;
    ++pos;
  }
}

bool Parser::match(TokenType type) {
  if (current().type == type) {
    advance();
    return true;
  }
  return false;
}

void Parser::expect(TokenType type, const std::string &error) {
  if (!match(type))
    throw std::runtime_error(error);
}

Expr Parser::parseExpr() {
  if (current().type == TokenType::KEYWORD_LET) {
    return parseLet();
  }
  return parseBinary();
}

Expr Parser::parseLet() {
  expect(TokenType::KEYWORD_LET, "expected 'let'");

  std::string name = current().text;
  expect(TokenType::IDENTIFIER, "expected identifier after let");

  expect(TokenType::OPERATOR_EQ, "expected '=' after identifier");

  Expr value = parseExpr();

  expect(TokenType::KEYWORD_IN, "expected 'in' after value");

  Expr body = parseExpr();

  return std::make_shared<Let>(name, value, body);
}

Expr Parser::parseBinary(int min_precedence) {
  Expr left = parsePrimary();

  while (true) {
    int prec = getPrecedence(current().type);
    if (prec < min_precedence)
      break;

    TokenType op = current().type;
    advance();

    Expr right = parseBinary(prec + 1);

    left = std::make_shared<Binary>(opToChar(op), left, right);
  }

  return left;
}

Expr Parser::parsePrimary() {
  if (match(TokenType::NUMBER)) {
    return Int{std::stoi(last_text)};
  }
  if (match(TokenType::IDENTIFIER)) {
    return Var(last_text);
  }
  if (match(TokenType::LPAREN)) {
    Expr e = parseExpr();
    expect(TokenType::RPAREN, "expected ')'");
    return e;
  }

  throw std::runtime_error("unexpected token");
}
