#ifndef CURY_TOKEN_H
#define CURY_TOKEN_H

#include <stdbool.h>
#include <stddef.h>

typedef enum {
  /* Special tokens */
  CURY_TOKEN_INVALID = 0,
  CURY_TOKEN_EOF,
  CURY_TOKEN_NEWLINE,

  /* Identifiers and literals */
  CURY_TOKEN_IDENTIFIER,
  CURY_TOKEN_INTEGER,
  CURY_TOKEN_FLOAT,
  CURY_TOKEN_STRING,
  CURY_TOKEN_CHARACTER,

  /* Keywords */
  CURY_TOKEN_LET,
  CURY_TOKEN_MUT,
  CURY_TOKEN_CONST,
  CURY_TOKEN_FN,
  CURY_TOKEN_RETURN,

  CURY_TOKEN_IF,
  CURY_TOKEN_ELSE,
  CURY_TOKEN_FOR,
  CURY_TOKEN_WHILE,
  CURY_TOKEN_IN,
  CURY_TOKEN_BREAK,
  CURY_TOKEN_CONTINUE,

  CURY_TOKEN_TRUE,
  CURY_TOKEN_FALSE,

  CURY_TOKEN_IMPORT,

  /* Arithmetic operators */
  CURY_TOKEN_PLUS,
  CURY_TOKEN_MINUS,
  CURY_TOKEN_STAR,
  CURY_TOKEN_SLASH,
  CURY_TOKEN_PERCENT,

  /* Assignment operators */
  CURY_TOKEN_EQUAL,
  CURY_TOKEN_PLUS_EQUAL,
  CURY_TOKEN_MINUS_EQUAL,
  CURY_TOKEN_STAR_EQUAL,
  CURY_TOKEN_SLASH_EQUAL,
  CURY_TOKEN_PERCENT_EQUAL,

  /* Comparison operators */
  CURY_TOKEN_EQUAL_EQUAL,
  CURY_TOKEN_BANG_EQUAL,
  CURY_TOKEN_LESS,
  CURY_TOKEN_LESS_EQUAL,
  CURY_TOKEN_GREATER,
  CURY_TOKEN_GREATER_EQUAL,

  /* Logical operators */
  CURY_TOKEN_BANG,
  CURY_TOKEN_AND_AND,
  CURY_TOKEN_OR_OR,

  /* Delimiters */
  CURY_TOKEN_LEFT_PAREN,
  CURY_TOKEN_RIGHT_PAREN,

  CURY_TOKEN_LEFT_BRACE,
  CURY_TOKEN_RIGHT_BRACE,

  CURY_TOKEN_LEFT_BRACKET,
  CURY_TOKEN_RIGHT_BRACKET,

  /* Punctuation */
  CURY_TOKEN_COMMA,
  CURY_TOKEN_DOT,
  CURY_TOKEN_COLON,
  CURY_TOKEN_SEMICOLON,
  CURY_TOKEN_ARROW,

  /* Enumeration boundary */
  CURY_TOKEN_COUNT
} CuryTokenKind;

/* Non-owning view of source text */
typedef struct {
  const char *data;
  size_t length;
} CuryStringView;

/* Position inside a source file */
typedef struct {
  size_t offset;
  size_t line;
  size_t column;
} CurySourcePosition;

/* Half-open source range: [start, end) */
typedef struct {
  CurySourcePosition start;
  CurySourcePosition end;

} CurySourceSpan;

/* Complete token representation */
typedef struct {
  CuryTokenKind kind;
  CuryStringView lexeme;
  CurySourceSpan span;
} CuryToken;

/* Public token operations */
const char *cury_token_kind_name(CuryTokenKind kind);
bool cury_token_is_keyword(CuryTokenKind kind);
bool cury_token_is_literal(CuryTokenKind kind);
bool cury_token_is_operator(CuryTokenKind kind);
bool cury_string_view_equals(CuryStringView view, const char *text);
#endif