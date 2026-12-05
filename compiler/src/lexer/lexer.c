#include "cury/lexer.h"
#include "cury/keyword.h"

/* ========================================
 * Lexer Initialization
 * ======================================== */

bool cury_lexer_init(CuryLexer *lexer, const CurySource *source) {
  if (lexer == NULL) {
    return false;
  }

  *lexer = (CuryLexer){0};

  if (source == NULL || source->content == NULL) {
    return false;
  }

  lexer->source = source;
  lexer->offset = 0;
  lexer->line = 1;
  lexer->column = 1;

  return true;
}

/* ========================================
 * End-of-File Detection
 * ======================================== */

bool cury_lexer_is_at_end(const CuryLexer *lexer) {
  return lexer == NULL || lexer->source == NULL ||
         lexer->offset >= lexer->source->length;
}

/* ========================================
 * Character Operations
 * ======================================== */

static char lexer_peek(const CuryLexer *lexer) {
  if (cury_lexer_is_at_end(lexer)) {
    return '\0';
  }

  return lexer->source->content[lexer->offset];
}

static char lexer_peek_next(const CuryLexer *lexer) {
  if (cury_lexer_is_at_end(lexer)) {
    return '\0';
  }
  if (lexer->source->length - lexer->offset <= 1) {
    return '\0';
  }
  return lexer->source->content[lexer->offset + 1];
}

static char lexer_advance(CuryLexer *lexer) {
  if (cury_lexer_is_at_end(lexer)) {
    return '\0';
  }

  char character = lexer_peek(lexer);

  lexer->offset++;

  if (character == '\r') {
    /*
     * Treat Windows CRLF as one newline.
     */

    if (!cury_lexer_is_at_end(lexer) && lexer_peek(lexer) == '\n') {
      lexer->offset++;
    }

    lexer->line++;
    lexer->column = 1;
  } else if (character == '\n') {
    lexer->line++;
    lexer->column = 1;
  } else {
    lexer->column++;
  }

  return character;
}

static bool lexer_match(CuryLexer *lexer, char expected) {
  if (cury_lexer_is_at_end(lexer)) {
    return false;
  }

  if (lexer_peek(lexer) != expected) {
    return false;
  }

  lexer_advance(lexer);

  return true;
}

/* ========================================
 * Character Classification
 * ======================================== */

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
    char character = lexer_peek(lexer);

    switch (character) {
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

/* ========================================
 * Source Position
 * ======================================== */

static CurySourcePosition lexer_position(const CuryLexer *lexer) {
  return (CurySourcePosition){
      .offset = lexer->offset, .line = lexer->line, .column = lexer->column};
}

/* ========================================
 * Token Construction
 * ======================================== */

static CuryToken lexer_make_token(const CuryLexer *lexer, CuryTokenKind kind,
                                  CurySourcePosition start) {
  return (CuryToken){.kind = kind,
                     .lexeme = {.data = lexer->source->content + start.offset,
                                .length = lexer->offset - start.offset},
                     .span = {.start = start, .end = lexer_position(lexer)}};
}

/* ========================================
 * Integer Recognition
 * ======================================== */

static CuryToken lexer_scan_number(CuryLexer *lexer, CurySourcePosition start) {
  CuryTokenKind kind = CURY_TOKEN_INTEGER;
  /*
   * Consume the remaining integer digits.
   * The first digit has already been consumed.
   */
  while (lexer_is_digit(lexer_peek(lexer))) {
    lexer_advance(lexer);
  }

  /* Recognize a fractional component only
   when the decimal point is followed by a digit.*/
  if (lexer_peek(lexer) == '.' && lexer_is_digit(lexer_peek_next(lexer))) {
    kind = CURY_TOKEN_FLOAT;
    lexer_advance(lexer);
    while (lexer_is_digit(lexer_peek(lexer))) {
      lexer_advance(lexer);
    }
  }
  /* Recognize scientific notation. */
  char character = lexer_peek(lexer);
  if (character == 'e' || character == 'E') {
    kind = CURY_TOKEN_FLOAT;
    lexer_advance(lexer);
    character = lexer_peek(lexer);
    if (character == '+' || character == '-') {
      lexer_advance(lexer);
    }
    /* An exponent must contain at least one digit.*/
    if (!lexer_is_digit(lexer_peek(lexer))) {
      return lexer_make_token(lexer, CURY_TOKEN_INVALID, start);
    }
    while (lexer_is_digit(lexer_peek(lexer))) {
      lexer_advance(lexer);
    }
  }
  return lexer_make_token(lexer, kind, start);
}

static CuryToken lexer_scan_identifier(CuryLexer *lexer,
                                       CurySourcePosition start) {
  while (!cury_lexer_is_at_end(lexer) &&
         lexer_is_identifier_continue(lexer_peek(lexer))) {
    lexer_advance(lexer);
  }
  CuryToken token = lexer_make_token(lexer, CURY_TOKEN_IDENTIFIER, start);
  token.kind = cury_keyword_lookup(token.lexeme);
  return token;
}

/* ========================================
 * Main Token Recognition
 * ======================================== */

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
static CuryToken lexer_scan_string(CuryLexer *lexer, CurySourcePosition start) {
  bool valid = true;

  while (!cury_lexer_is_at_end(lexer)) {
    char character = lexer_peek(lexer);

    /*
     * A closing quotation mark completes
     * the string literal.
     */
    if (character == '"') {
      lexer_advance(lexer);

      return lexer_make_token(
          lexer, valid ? CURY_TOKEN_STRING : CURY_TOKEN_INVALID, start);
    }

    /*
     * Raw newlines are not permitted inside
     * ordinary string literals.
     */
    if (character == '\n' || character == '\r') {
      return lexer_make_token(lexer, CURY_TOKEN_INVALID, start);
    }

    /* Validate escape sequences. */
    if (character == '\\') {
      lexer_advance(lexer);
      if (cury_lexer_is_at_end(lexer)) {
        break;
      }
      char escaped = lexer_peek(lexer);
      if (escaped == '\n' || escaped == '\r') {
        return lexer_make_token(lexer, CURY_TOKEN_INVALID, start);
      }
      if (!lexer_is_valid_escape(escaped)) {
        valid = false;
      }
      lexer_advance(lexer);
      continue;
    }
    /* Reject embedded null bytes. */
    if (character == '\0') {
      valid = false;
    }
    lexer_advance(lexer);
  }

  /*
   * End of source reached before a closing quote.
   */
  return lexer_make_token(lexer, CURY_TOKEN_INVALID, start);
}

static bool lexer_is_valid_character_escape(char character) {
  return character == '\'' || lexer_is_valid_escape(character);
}
static CuryToken lexer_scan_character(CuryLexer *lexer,
                                      CurySourcePosition start) {
  size_t character_count = 0;
  bool valid = true;
  while (!cury_lexer_is_at_end(lexer)) {
    char character = lexer_peek(lexer);
    /* Closing single quotation mark.*/
    if (character == '\'') {
      lexer_advance(lexer);
      return lexer_make_token(lexer,
                              valid && character_count == 1
                                  ? CURY_TOKEN_CHARACTER
                                  : CURY_TOKEN_INVALID,
                              start);
    }
    /* Raw newlines are prohibited. */
    if (character == '\n' || character == '\r') {
      return lexer_make_token(lexer, CURY_TOKEN_INVALID, start);
    }
    /*
     * Recognize escaped characters.
     */
    if (character == '\\') {
      lexer_advance(lexer);
      if (cury_lexer_is_at_end(lexer)) {
        break;
      }
      char escaped = lexer_peek(lexer);
      if (escaped == '\n' || escaped == '\r') {
        return lexer_make_token(lexer, CURY_TOKEN_INVALID, start);
      }
      if (!lexer_is_valid_character_escape(escaped)) {
        valid = false;
      }
      lexer_advance(lexer);
      character_count++;
      continue;
    }
    /* Character literals currently support
     * printable ASCII bytes. */
    unsigned char byte = (unsigned char)character;
    if (byte < 32 || byte > 126) {
      valid = false;
    }
    lexer_advance(lexer);
    character_count++;
  }
  /* Unterminated character literal.*/
  return lexer_make_token(lexer, CURY_TOKEN_INVALID, start);
}

CuryToken cury_lexer_next_token(CuryLexer *lexer) {
  if (lexer == NULL || lexer->source == NULL) {
    return (CuryToken){.kind = CURY_TOKEN_INVALID};
  }

  lexer_skip_whitespace(lexer);
  CurySourcePosition start = lexer_position(lexer);
  if (cury_lexer_is_at_end(lexer)) {
    return lexer_make_token(lexer, CURY_TOKEN_EOF, start);
  }

  char character = lexer_advance(lexer);

  /* Integer literals */

  if (lexer_is_digit(character)) {
    return lexer_scan_number(lexer, start);
  }

  /* Identifiers and reserved keywords */

  if (lexer_is_identifier_start(character)) {
    return lexer_scan_identifier(lexer, start);
  }

  CuryTokenKind kind = CURY_TOKEN_INVALID;

  switch (character) {
    /* Newlines */
  case '"':
    return lexer_scan_string(lexer, start);
  case '\n':
  case '\r':
    kind = CURY_TOKEN_NEWLINE;
    break;
    /* Arithmetic and assignment */
  case '+':
    kind = lexer_match(lexer, '=') ? CURY_TOKEN_PLUS_EQUAL : CURY_TOKEN_PLUS;
    break;

  case '-':
    if (lexer_match(lexer, '>')) {
      kind = CURY_TOKEN_ARROW;
    } else {
      kind =
          lexer_match(lexer, '=') ? CURY_TOKEN_MINUS_EQUAL : CURY_TOKEN_MINUS;
    }
    break;

  case '*':
    kind = lexer_match(lexer, '=') ? CURY_TOKEN_STAR_EQUAL : CURY_TOKEN_STAR;
    break;
  case '/':
    kind = lexer_match(lexer, '=') ? CURY_TOKEN_SLASH_EQUAL : CURY_TOKEN_SLASH;
    break;
  case '%':
    kind =
        lexer_match(lexer, '=') ? CURY_TOKEN_PERCENT_EQUAL : CURY_TOKEN_PERCENT;
    break;
    /* Comparison */
  case '=':
    kind = lexer_match(lexer, '=') ? CURY_TOKEN_EQUAL_EQUAL : CURY_TOKEN_EQUAL;
    break;
  case '!':
    kind = lexer_match(lexer, '=') ? CURY_TOKEN_BANG_EQUAL : CURY_TOKEN_BANG;
    break;
  case '<':
    kind = lexer_match(lexer, '=') ? CURY_TOKEN_LESS_EQUAL : CURY_TOKEN_LESS;
    break;
  case '>':
    kind =
        lexer_match(lexer, '=') ? CURY_TOKEN_GREATER_EQUAL : CURY_TOKEN_GREATER;
    break;
    /* Logical operators */
  case '&':
    kind = lexer_match(lexer, '&') ? CURY_TOKEN_AND_AND : CURY_TOKEN_INVALID;
    break;

  case '|':
    kind = lexer_match(lexer, '|') ? CURY_TOKEN_OR_OR : CURY_TOKEN_INVALID;
    break;

    /* Delimiters */

  case '(':
    kind = CURY_TOKEN_LEFT_PAREN;
    break;

  case ')':
    kind = CURY_TOKEN_RIGHT_PAREN;
    break;

  case '{':
    kind = CURY_TOKEN_LEFT_BRACE;
    break;

  case '}':
    kind = CURY_TOKEN_RIGHT_BRACE;
    break;

  case '[':
    kind = CURY_TOKEN_LEFT_BRACKET;
    break;

  case ']':
    kind = CURY_TOKEN_RIGHT_BRACKET;
    break;

    /* Punctuation */
  case ',':
    kind = CURY_TOKEN_COMMA;
    break;

  case '.':
    kind = CURY_TOKEN_DOT;
    break;

  case ':':
    kind = CURY_TOKEN_COLON;
    break;

  case ';':
    kind = CURY_TOKEN_SEMICOLON;
    break;

  case '\'':
    return lexer_scan_character(lexer, start);

  default:
    kind = CURY_TOKEN_INVALID;
    break;
  }

  return lexer_make_token(lexer, kind, start);
}