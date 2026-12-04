#include <stdio.h>
#include <stdlib.h>

#include "cury/lexer.h"

#define CHECK(condition)                                                       \
  do {                                                                         \
    if (!(condition)) {                                                        \
      fprintf(stderr, "Failed at line %d: %s\n", __LINE__, #condition);        \
      return EXIT_FAILURE;                                                     \
    }                                                                          \
  } while (0)

int main(void) {
  char content[] = "12 + 34 >= 20\r\n(5 * 2)";

  CurySource source = {
      .path = NULL, .content = content, .length = sizeof(content) - 1};

  CuryLexer lexer;

  CHECK(cury_lexer_init(&lexer, &source));

  const CuryTokenKind expected[] = {
      CURY_TOKEN_INTEGER,       CURY_TOKEN_PLUS,        CURY_TOKEN_INTEGER,
      CURY_TOKEN_GREATER_EQUAL, CURY_TOKEN_INTEGER,     CURY_TOKEN_NEWLINE,
      CURY_TOKEN_LEFT_PAREN,    CURY_TOKEN_INTEGER,     CURY_TOKEN_STAR,
      CURY_TOKEN_INTEGER,       CURY_TOKEN_RIGHT_PAREN, CURY_TOKEN_EOF};

  size_t count = sizeof(expected) / sizeof(expected[0]);

  for (size_t i = 0; i < count; ++i) {
    CuryToken token = cury_lexer_next_token(&lexer);

    CHECK(token.kind == expected[i]);

    CHECK(token.span.end.offset - token.span.start.offset ==
          token.lexeme.length);

    printf("%-18s Line: %zu Column: %zu\n", cury_token_kind_name(token.kind),
           token.span.start.line, token.span.start.column);

    if (token.kind == CURY_TOKEN_NEWLINE) {
      CHECK(token.lexeme.length == 2);
      CHECK(token.span.end.line == 2);
      CHECK(token.span.end.column == 1);
    }
  }

  CHECK(cury_lexer_is_at_end(&lexer));

  /* Repeated EOF */

  CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_EOF);

  /* Invalid character */

  char invalid_content[] = "@";

  CurySource invalid_source = {.path = NULL,
                               .content = invalid_content,
                               .length = sizeof(invalid_content) - 1};

  CHECK(cury_lexer_init(&lexer, &invalid_source));

  CuryToken invalid = cury_lexer_next_token(&lexer);

  CHECK(invalid.kind == CURY_TOKEN_INVALID);
  CHECK(invalid.lexeme.length == 1);

  CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_EOF);

  /* Empty source */

  char empty_content[] = "";

  CurySource empty_source = {
      .path = NULL, .content = empty_content, .length = 0};

  CHECK(cury_lexer_init(&lexer, &empty_source));

  CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_EOF);

  /* Invalid initialization */

  CHECK(!cury_lexer_init(NULL, &source));
  CHECK(!cury_lexer_init(&lexer, NULL));

  printf("\nCury lexer foundation tests passed.\n");

  return EXIT_SUCCESS;
}