#include "cury/lexer.h"
#include "cury/keyword.h"

bool cury_lexer_init(CuryLexer *lexer, const CurySource *source) {
  if (lexer == NULL) {
    return false;
  }

  *lexer = (CuryLexer){0};

  if (source == NULL || source->content == NULL) {
    return false;
  }

  lexer->source = source;
  lexer->line = 1;
  lexer->column = 1;
  return true;
}

bool cury_lexer_is_at_end(const CuryLexer *lexer) {
  return lexer == NULL || lexer->source == NULL ||
         lexer->offset >= lexer->source->length;
}

static char lexer_peek(const CuryLexer *lexer) {
  if (cury_lexer_is_at_end(lexer)) {
    return '\0';
  }
  return lexer->source->content[lexer->offset];
}

static char lexer_peek_next(const CuryLexer *lexer) {
  if (cury_lexer_is_at_end(lexer) ||
      lexer->source->length - lexer->offset <= 1) {
    return '\0';
  }
  return lexer->source->content[lexer->offset + 1];
}

static char lexer_advance(CuryLexer *lexer) {
  if (cury_lexer_is_at_end(lexer)) {
    return '\0';
  }

  char character = lexer->source->content[lexer->offset++];

  if (character == '\r') {
    if (!cury_lexer_is_at_end(lexer) && lexer_peek(lexer) == '\n') {
      ++lexer->offset;
    }
    ++lexer->line;
    lexer->column = 1;
  } else if (character == '\n') {
    ++lexer->line;
    lexer->column = 1;
  } else {
    ++lexer->column;
  }

  return character;
}

static bool lexer_match(CuryLexer *lexer, char expected) {
  if (cury_lexer_is_at_end(lexer) || lexer_peek(lexer) != expected) {
    return false;
  }
  lexer_advance(lexer);
  return true;
}

static bool lexer_is_digit(char character) {
  return character >= '0' && character <= '9';
}

static bool lexer_is_alpha(char character) {
  return (character >= 'a' && character <= 'z') ||
         (character >= 'A' && character <= 'Z');
}

static bool lexer_is_identifier_start(char character) {
  return lexer_is_alpha(character) || character == '_';
}

static bool lexer_is_identifier_continue(char character) {
  return lexer_is_identifier_start(character) || lexer_is_digit(character);
}

static void lexer_skip_whitespace(CuryLexer *lexer) {
  while (!cury_lexer_is_at_end(lexer)) {
    switch (lexer_peek(lexer)) {
    case ' ':
    case '\t':
    case '\v':
    case '\f':
      lexer_advance(lexer);
      break;
    default:
      return;
    }
  }
}

static CurySourcePosition lexer_position(const CuryLexer *lexer) {
  return (CurySourcePosition){
      .offset = lexer->offset, .line = lexer->line, .column = lexer->column};
}

static CuryToken lexer_make_token(const CuryLexer *lexer, CuryTokenKind kind,
                                  CurySourcePosition start) {
  CuryToken token = {0};
  token.kind = kind;
  token.lexeme.data = lexer->source->content + start.offset;
  token.lexeme.length = lexer->offset - start.offset;
  token.span.start = start;
  token.span.end = lexer_position(lexer);
  return token;
}

/* One diagnostic per invalid token; its span matches the token span. */
static CuryToken lexer_make_error(CuryLexer *lexer, CuryDiagnosticCode code,
                                  CurySourcePosition start) {
  CuryToken token = lexer_make_token(lexer, CURY_TOKEN_INVALID, start);
  lexer->diagnostic.severity = CURY_DIAGNOSTIC_ERROR;
  lexer->diagnostic.code = code;
  lexer->diagnostic.span = token.span;
  return token;
}

const CuryDiagnostic *cury_lexer_last_diagnostic(const CuryLexer *lexer) {
  if (lexer == NULL || lexer->diagnostic.code == CURY_DIAG_NONE) {
    return NULL;
  }
  return &lexer->diagnostic;
}

static CuryToken lexer_scan_number(CuryLexer *lexer, CurySourcePosition start) {
  CuryTokenKind kind = CURY_TOKEN_INTEGER;

  while (lexer_is_digit(lexer_peek(lexer))) {
    lexer_advance(lexer);
  }

  if (lexer_peek(lexer) == '.' && lexer_is_digit(lexer_peek_next(lexer))) {
    kind = CURY_TOKEN_FLOAT;
    lexer_advance(lexer);
    while (lexer_is_digit(lexer_peek(lexer))) {
      lexer_advance(lexer);
    }
  }

  char character = lexer_peek(lexer);
  if (character == 'e' || character == 'E') {
    kind = CURY_TOKEN_FLOAT;
    lexer_advance(lexer);
    character = lexer_peek(lexer);
    if (character == '+' || character == '-') {
      lexer_advance(lexer);
    }
    if (!lexer_is_digit(lexer_peek(lexer))) {
      return lexer_make_error(lexer, CURY_DIAG_INVALID_EXPONENT, start);
    }
    while (lexer_is_digit(lexer_peek(lexer))) {
      lexer_advance(lexer);
    }
  }
  return lexer_make_token(lexer, kind, start);
}

static CuryToken lexer_scan_identifier(CuryLexer *lexer,
                                       CurySourcePosition start) {
  while (lexer_is_identifier_continue(lexer_peek(lexer))) {
    lexer_advance(lexer);
  }
  CuryToken token = lexer_make_token(lexer, CURY_TOKEN_IDENTIFIER, start);
  token.kind = cury_keyword_lookup(token.lexeme);
  return token;
}

static bool lexer_is_valid_escape(char character) {
  switch (character) {
  case 'n':
  case 'r':
  case 't':
  case '\\':
  case '"':
  case '0':
    return true;
  default:
    return false;
  }
}

static bool lexer_is_valid_character_escape(char character) {
  return character == '\'' || lexer_is_valid_escape(character);
}

static CuryToken lexer_scan_string(CuryLexer *lexer, CurySourcePosition start) {
  CuryDiagnosticCode error = CURY_DIAG_NONE;

  while (!cury_lexer_is_at_end(lexer)) {
    char character = lexer_peek(lexer);

    if (character == '"') {
      lexer_advance(lexer);
      if (error != CURY_DIAG_NONE) {
        return lexer_make_error(lexer, error, start);
      }
      return lexer_make_token(lexer, CURY_TOKEN_STRING, start);
    }

    if (character == '\r' || character == '\n') {
      return lexer_make_error(lexer, CURY_DIAG_UNTERMINATED_STRING, start);
    }

    if (character == '\\') {
      lexer_advance(lexer);
      if (cury_lexer_is_at_end(lexer)) {
        break;
      }
      char escaped = lexer_peek(lexer);
      if (escaped == '\r' || escaped == '\n') {
        return lexer_make_error(lexer, CURY_DIAG_UNTERMINATED_STRING, start);
      }
      if (error == CURY_DIAG_NONE) {
        if (escaped == '\0') {
          error = CURY_DIAG_EMBEDDED_NULL;
        } else if (!lexer_is_valid_escape(escaped)) {
          error = CURY_DIAG_INVALID_STRING_ESCAPE;
        }
      }
      lexer_advance(lexer);
      continue;
    }

    if (character == '\0' && error == CURY_DIAG_NONE) {
      error = CURY_DIAG_EMBEDDED_NULL;
    }
    lexer_advance(lexer);
  }

  return lexer_make_error(lexer, CURY_DIAG_UNTERMINATED_STRING, start);
}

static CuryToken lexer_scan_character(CuryLexer *lexer,
                                      CurySourcePosition start) {
  size_t character_count = 0;
  CuryDiagnosticCode error = CURY_DIAG_NONE;

  while (!cury_lexer_is_at_end(lexer)) {
    char character = lexer_peek(lexer);

    if (character == '\'') {
      lexer_advance(lexer);
      if (error != CURY_DIAG_NONE) {
        return lexer_make_error(lexer, error, start);
      }
      if (character_count != 1) {
        return lexer_make_error(lexer, CURY_DIAG_INVALID_CHARACTER_LENGTH,
                                start);
      }
      return lexer_make_token(lexer, CURY_TOKEN_CHARACTER, start);
    }

    if (character == '\r' || character == '\n') {
      return lexer_make_error(lexer, CURY_DIAG_UNTERMINATED_CHARACTER, start);
    }

    if (character == '\\') {
      lexer_advance(lexer);
      if (cury_lexer_is_at_end(lexer)) {
        break;
      }
      char escaped = lexer_peek(lexer);
      if (escaped == '\r' || escaped == '\n') {
        return lexer_make_error(lexer, CURY_DIAG_UNTERMINATED_CHARACTER, start);
      }
      if (error == CURY_DIAG_NONE) {
        if (escaped == '\0') {
          error = CURY_DIAG_EMBEDDED_NULL;
        } else if (!lexer_is_valid_character_escape(escaped)) {
          error = CURY_DIAG_INVALID_CHARACTER_ESCAPE;
        }
      }
      lexer_advance(lexer);
      ++character_count;
      continue;
    }

    unsigned char byte = (unsigned char)character;
    if (error == CURY_DIAG_NONE) {
      if (byte == 0) {
        error = CURY_DIAG_EMBEDDED_NULL;
      } else if (byte < 32 || byte > 126) {
        error = CURY_DIAG_UNSUPPORTED_CHARACTER;
      }
    }
    lexer_advance(lexer);
    ++character_count;
  }

  return lexer_make_error(lexer, CURY_DIAG_UNTERMINATED_CHARACTER, start);
}

static void lexer_skip_line_comment(CuryLexer *lexer) {
  while (!cury_lexer_is_at_end(lexer)) {
    char character = lexer_peek(lexer);
    if (character == '\n' || character == '\r') {
      break;
    }
    lexer_advance(lexer);
  }
}

static bool lexer_skip_block_comment(CuryLexer *lexer) {
  size_t depth = 1;

  while (!cury_lexer_is_at_end(lexer)) {
    char current = lexer_peek(lexer);
    char next = lexer_peek_next(lexer);

    if (current == '/' && next == '*') {
      lexer_advance(lexer);
      lexer_advance(lexer);
      ++depth;
      continue;
    }
    if (current == '*' && next == '/') {
      lexer_advance(lexer);
      lexer_advance(lexer);
      --depth;
      if (depth == 0) {
        return true;
      }
      continue;
    }
    lexer_advance(lexer);
  }
  return false;
}

CuryToken cury_lexer_next_token(CuryLexer *lexer) {
  if (lexer == NULL) {
    return (CuryToken){0};
  }

  lexer->diagnostic = (CuryDiagnostic){0};
  if (lexer->source == NULL || lexer->source->content == NULL) {
    return (CuryToken){0};
  }

  /* Preserve newlines while skipping whitespace and comments. */
  for (;;) {
    lexer_skip_whitespace(lexer);
    if (cury_lexer_is_at_end(lexer)) {
      break;
    }

    char current = lexer_peek(lexer);
    char next = lexer_peek_next(lexer);

    if (current == '/' && next == '/') {
      lexer_advance(lexer);
      lexer_advance(lexer);
      lexer_skip_line_comment(lexer);
      continue;
    }
    if (current == '/' && next == '*') {
      CurySourcePosition comment_start = lexer_position(lexer);
      lexer_advance(lexer);
      lexer_advance(lexer);
      if (!lexer_skip_block_comment(lexer)) {
        return lexer_make_error(lexer, CURY_DIAG_UNTERMINATED_COMMENT,
                                comment_start);
      }
      /* A multiline block comment represents one logical newline. */
      if (lexer->line != comment_start.line) {
        return lexer_make_token(lexer, CURY_TOKEN_NEWLINE, comment_start);
      }
      continue;
    }
    break;
  }

  CurySourcePosition start = lexer_position(lexer);
  if (cury_lexer_is_at_end(lexer)) {
    return lexer_make_token(lexer, CURY_TOKEN_EOF, start);
  }

  char character = lexer_advance(lexer);
  if (lexer_is_digit(character)) {
    return lexer_scan_number(lexer, start);
  }
  if (lexer_is_identifier_start(character)) {
    return lexer_scan_identifier(lexer, start);
  }

  switch (character) {
  case '\r':
  case '\n':
    return lexer_make_token(lexer, CURY_TOKEN_NEWLINE, start);
  case '"':
    return lexer_scan_string(lexer, start);
  case '\'':
    return lexer_scan_character(lexer, start);
  case '+':
    return lexer_make_token(lexer,
                            lexer_match(lexer, '=') ? CURY_TOKEN_PLUS_EQUAL
                                                    : CURY_TOKEN_PLUS,
                            start);
  case '-':
    if (lexer_match(lexer, '>')) {
      return lexer_make_token(lexer, CURY_TOKEN_ARROW, start);
    }
    return lexer_make_token(lexer,
                            lexer_match(lexer, '=') ? CURY_TOKEN_MINUS_EQUAL
                                                    : CURY_TOKEN_MINUS,
                            start);
  case '*':
    return lexer_make_token(lexer,
                            lexer_match(lexer, '=') ? CURY_TOKEN_STAR_EQUAL
                                                    : CURY_TOKEN_STAR,
                            start);
  case '/':
    return lexer_make_token(lexer,
                            lexer_match(lexer, '=') ? CURY_TOKEN_SLASH_EQUAL
                                                    : CURY_TOKEN_SLASH,
                            start);
  case '%':
    return lexer_make_token(lexer,
                            lexer_match(lexer, '=') ? CURY_TOKEN_PERCENT_EQUAL
                                                    : CURY_TOKEN_PERCENT,
                            start);
  case '=':
    return lexer_make_token(lexer,
                            lexer_match(lexer, '=') ? CURY_TOKEN_EQUAL_EQUAL
                                                    : CURY_TOKEN_EQUAL,
                            start);
  case '!':
    return lexer_make_token(lexer,
                            lexer_match(lexer, '=') ? CURY_TOKEN_BANG_EQUAL
                                                    : CURY_TOKEN_BANG,
                            start);
  case '<':
    return lexer_make_token(lexer,
                            lexer_match(lexer, '=') ? CURY_TOKEN_LESS_EQUAL
                                                    : CURY_TOKEN_LESS,
                            start);
  case '>':
    return lexer_make_token(lexer,
                            lexer_match(lexer, '=') ? CURY_TOKEN_GREATER_EQUAL
                                                    : CURY_TOKEN_GREATER,
                            start);
  case '&':
    if (lexer_match(lexer, '&')) {
      return lexer_make_token(lexer, CURY_TOKEN_AND_AND, start);
    }
    return lexer_make_error(lexer, CURY_DIAG_UNEXPECTED_CHARACTER, start);
  case '|':
    if (lexer_match(lexer, '|')) {
      return lexer_make_token(lexer, CURY_TOKEN_OR_OR, start);
    }
    return lexer_make_error(lexer, CURY_DIAG_UNEXPECTED_CHARACTER, start);
  case '(':
    return lexer_make_token(lexer, CURY_TOKEN_LEFT_PAREN, start);
  case ')':
    return lexer_make_token(lexer, CURY_TOKEN_RIGHT_PAREN, start);
  case '{':
    return lexer_make_token(lexer, CURY_TOKEN_LEFT_BRACE, start);
  case '}':
    return lexer_make_token(lexer, CURY_TOKEN_RIGHT_BRACE, start);
  case '[':
    return lexer_make_token(lexer, CURY_TOKEN_LEFT_BRACKET, start);
  case ']':
    return lexer_make_token(lexer, CURY_TOKEN_RIGHT_BRACKET, start);
  case ',':
    return lexer_make_token(lexer, CURY_TOKEN_COMMA, start);
  case '.':
    return lexer_make_token(lexer, CURY_TOKEN_DOT, start);
  case ':':
    return lexer_make_token(lexer, CURY_TOKEN_COLON, start);
  case ';':
    return lexer_make_token(lexer, CURY_TOKEN_SEMICOLON, start);
  default:
    return lexer_make_error(lexer,
                            character == '\0' ? CURY_DIAG_EMBEDDED_NULL
                                              : CURY_DIAG_UNEXPECTED_CHARACTER,
                            start);
  }
}
