#include "cury/token.h"

#include <string.h>

const char *cury_token_kind_name(CuryTokenKind kind) {
  switch (kind) {
  case CURY_TOKEN_INVALID:
    return "INVALID";

  case CURY_TOKEN_EOF:
    return "EOF";

  case CURY_TOKEN_NEWLINE:
    return "NEWLINE";

  case CURY_TOKEN_IDENTIFIER:
    return "IDENTIFIER";

  case CURY_TOKEN_INTEGER:
    return "INTEGER";

  case CURY_TOKEN_FLOAT:
    return "FLOAT";

  case CURY_TOKEN_STRING:
    return "STRING";

  case CURY_TOKEN_CHARACTER:
    return "CHARACTER";

  case CURY_TOKEN_LET:
    return "LET";

  case CURY_TOKEN_MUT:
    return "MUT";

  case CURY_TOKEN_CONST:
    return "CONST";

  case CURY_TOKEN_FN:
    return "FN";

  case CURY_TOKEN_RETURN:
    return "RETURN";

  case CURY_TOKEN_IF:
    return "IF";

  case CURY_TOKEN_ELSE:
    return "ELSE";

  case CURY_TOKEN_FOR:
    return "FOR";

  case CURY_TOKEN_WHILE:
    return "WHILE";

  case CURY_TOKEN_IN:
    return "IN";

  case CURY_TOKEN_BREAK:
    return "BREAK";

  case CURY_TOKEN_CONTINUE:
    return "CONTINUE";

  case CURY_TOKEN_TRUE:
    return "TRUE";

  case CURY_TOKEN_FALSE:
    return "FALSE";

  case CURY_TOKEN_IMPORT:
    return "IMPORT";

  case CURY_TOKEN_PLUS:
    return "PLUS";

  case CURY_TOKEN_MINUS:
    return "MINUS";

  case CURY_TOKEN_STAR:
    return "STAR";

  case CURY_TOKEN_SLASH:
    return "SLASH";

  case CURY_TOKEN_PERCENT:
    return "PERCENT";

  case CURY_TOKEN_EQUAL:
    return "EQUAL";

  case CURY_TOKEN_PLUS_EQUAL:
    return "PLUS_EQUAL";

  case CURY_TOKEN_MINUS_EQUAL:
    return "MINUS_EQUAL";

  case CURY_TOKEN_STAR_EQUAL:
    return "STAR_EQUAL";

  case CURY_TOKEN_SLASH_EQUAL:
    return "SLASH_EQUAL";

  case CURY_TOKEN_PERCENT_EQUAL:
    return "PERCENT_EQUAL";

  case CURY_TOKEN_EQUAL_EQUAL:
    return "EQUAL_EQUAL";

  case CURY_TOKEN_BANG_EQUAL:
    return "BANG_EQUAL";

  case CURY_TOKEN_LESS:
    return "LESS";

  case CURY_TOKEN_LESS_EQUAL:
    return "LESS_EQUAL";

  case CURY_TOKEN_GREATER:
    return "GREATER";

  case CURY_TOKEN_GREATER_EQUAL:
    return "GREATER_EQUAL";

  case CURY_TOKEN_BANG:
    return "BANG";

  case CURY_TOKEN_AND_AND:
    return "AND_AND";

  case CURY_TOKEN_OR_OR:
    return "OR_OR";

  case CURY_TOKEN_LEFT_PAREN:
    return "LEFT_PAREN";

  case CURY_TOKEN_RIGHT_PAREN:
    return "RIGHT_PAREN";

  case CURY_TOKEN_LEFT_BRACE:
    return "LEFT_BRACE";

  case CURY_TOKEN_RIGHT_BRACE:
    return "RIGHT_BRACE";

  case CURY_TOKEN_LEFT_BRACKET:
    return "LEFT_BRACKET";

  case CURY_TOKEN_RIGHT_BRACKET:
    return "RIGHT_BRACKET";

  case CURY_TOKEN_COMMA:
    return "COMMA";

  case CURY_TOKEN_DOT:
    return "DOT";

  case CURY_TOKEN_COLON:
    return "COLON";

  case CURY_TOKEN_SEMICOLON:
    return "SEMICOLON";

  case CURY_TOKEN_ARROW:
    return "ARROW";

  case CURY_TOKEN_COUNT:
  default:
    return "UNKNOWN";
  }
}

bool cury_token_is_keyword(CuryTokenKind kind) {
  return kind >= CURY_TOKEN_LET && kind <= CURY_TOKEN_IMPORT;
}

bool cury_token_is_literal(CuryTokenKind kind) {
  switch (kind) {
  case CURY_TOKEN_INTEGER:
  case CURY_TOKEN_FLOAT:
  case CURY_TOKEN_STRING:
  case CURY_TOKEN_CHARACTER:
  case CURY_TOKEN_TRUE:
  case CURY_TOKEN_FALSE:
    return true;

  default:
    return false;
  }
}

bool cury_token_is_operator(CuryTokenKind kind) {
  return kind >= CURY_TOKEN_PLUS && kind <= CURY_TOKEN_OR_OR;
}

bool cury_string_view_equals(CuryStringView view, const char *text) {
  if (text == NULL) {
    return false;
  }

  size_t text_length = strlen(text);
  if (view.length != text_length) {
    return false;
  }

  if (view.length == 0) {
    return true;
  }

  if (view.data == NULL) {
    return false;
  }

  return memcmp(view.data, text, view.length) == 0;
}