#include "cury/keyword.h"

#include <string.h>

typedef struct {
  const char *text;
  size_t length;
  CuryTokenKind kind;

} CuryKeywordEntry;

#define KEYWORD(text, kind) {text, sizeof(text) - 1, kind}

static const CuryKeywordEntry keywords[] = {
    KEYWORD("break", CURY_TOKEN_BREAK),
    KEYWORD("const", CURY_TOKEN_CONST),
    KEYWORD("continue", CURY_TOKEN_CONTINUE),
    KEYWORD("else", CURY_TOKEN_ELSE),
    KEYWORD("false", CURY_TOKEN_FALSE),
    KEYWORD("fn", CURY_TOKEN_FN),
    KEYWORD("for", CURY_TOKEN_FOR),
    KEYWORD("if", CURY_TOKEN_IF),
    KEYWORD("import", CURY_TOKEN_IMPORT),
    KEYWORD("in", CURY_TOKEN_IN),
    KEYWORD("let", CURY_TOKEN_LET),
    KEYWORD("mut", CURY_TOKEN_MUT),
    KEYWORD("return", CURY_TOKEN_RETURN),
    KEYWORD("true", CURY_TOKEN_TRUE),
    KEYWORD("while", CURY_TOKEN_WHILE)};

#undef KEYWORD

CuryTokenKind cury_keyword_lookup(CuryStringView lexeme) {
  if (lexeme.data == NULL || lexeme.length == 0) {
    return CURY_TOKEN_INVALID;
  }

  const size_t count = sizeof(keywords) / sizeof(keywords[0]);

  for (size_t i = 0; i < count; ++i) {
    const CuryKeywordEntry *entry = &keywords[i];

    if (lexeme.length != entry->length) {
      continue;
    }

    if (memcmp(lexeme.data, entry->text, entry->length) == 0) {
      return entry->kind;
    }
  }
  return CURY_TOKEN_IDENTIFIER;
}