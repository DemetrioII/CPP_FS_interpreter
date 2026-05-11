#include "../include/Lexer.hpp"
#include <stdexcept>

char Lexer::peek() const { return pos < source.size() ? source[pos] : '\0'; }

char Lexer::advance() {
  char c = peek();
  ++pos;
  ++col;
  return c;
}

void Lexer::skipWhitespace() {
  while (isspace(peek())) {
    if (peek() == '\n') {
      ++line;
      col = 1;
    }
    advance();
  }
}

Token Lexer::readIdentifier() {
  std::string text;
  while (isalnum(peek()) || peek() == '_') {
    text += advance();
  }

  if (text == "let")
    return {TokenType::KEYWORD_LET, text, line, col};
  if (text == "in")
    return {TokenType::KEYWORD_IN, text, line, col};
  if (text == "rec")
    return {TokenType::KEYWORD_REC, text, line, col};
  if (text == "+")
    return {TokenType::OPERATOR_PLUS, text, line, col};

  return {TokenType::IDENTIFIER, text, line, col};
}

Token Lexer::readNumber() {
  std::string text;
  while (isdigit(peek())) {
    text += advance();
  }
  return {TokenType::NUMBER, text, line, col};
}

std::vector<Token> Lexer::tokenize() {
  std::vector<Token> tokens;

  while (pos < source.size()) {
    skipWhitespace();
    if (pos >= source.size())
      break;

    char c = peek();

    if (isalpha(c) || c == '_') {
      tokens.push_back(readIdentifier());
    } else if (isdigit(c)) {
      tokens.push_back(readNumber());
    } else {
      switch (c) {
      case '=':
        tokens.push_back({TokenType::OPERATOR_EQ, "="});
        advance();
        break;
      case '+':
        tokens.push_back({TokenType::OPERATOR_PLUS, "+"});
        advance();
        break;
      case '-': {
        advance();
        if (peek() == '>') {
          advance();
          tokens.push_back({TokenType::ARROW, "->"});
        } else {
          tokens.push_back({TokenType::OPERATOR_MINUS, "-"});
        }
        break;
      }
      case '*':
        tokens.push_back({TokenType::OPERATOR_MUL, "*"});
        advance();
        break;
      case '(':
        tokens.push_back({TokenType::LPAREN, "("});
        advance();
        break;
      case ')':
        tokens.push_back({TokenType::RPAREN, ")"});
        advance();
        break;
      case ',':
        tokens.push_back({TokenType::COMMA, ","});
        advance();
        break;
      case '|':
        tokens.push_back({TokenType::PIPE, "|"});
        advance();
        break;
      default:
        throw std::runtime_error("Unknown character: " + std::string(1, c));
      }
    }
  }
  tokens.push_back({TokenType::END, "", line, col});
  return tokens;
}
