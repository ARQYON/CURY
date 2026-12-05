#ifndef CURY_LEXER_H
#define CURY_LEXER_H

#include <stdbool.h>
#include <stddef.h>

#include "cury/diagnostic.h"
#include "cury/source.h"
#include "cury/token.h"

typedef struct {
  const CurySource *source;
  size_t offset;
  size_t line;
  size_t column;
  CuryDiagnostic diagnostic;
} CuryLexer;
bool cury_lexer_init(CuryLexer *lexer, const CurySource *source);
bool cury_lexer_is_at_end(const CuryLexer *lexer);
CuryToken cury_lexer_next_token(CuryLexer *lexer);
const CuryDiagnostic *cury_lexer_last_diagnostic(const CuryLexer *lexer);
#endif