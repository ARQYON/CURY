#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cury/token.h"

#define CHECK(condition)                                                       \
  do {                                                                         \
    if (!(condition)) {                                                        \
      fprintf(stderr, "Failed at line %d: %s\n", __LINE__, #condition);        \
      return EXIT_FAILURE;                                                     \
    }                                                                          \
  } while (0)

int main(void) {
  /* Token names */

  CHECK(strcmp(cury_token_kind_name(CURY_TOKEN_LET), "LET") == 0);

  CHECK(strcmp(cury_token_kind_name(CURY_TOKEN_EOF), "EOF") == 0);

  CHECK(strcmp(cury_token_kind_name(CURY_TOKEN_COUNT), "UNKNOWN") == 0);

  /* Every valid token must have a name */

  for (int i = 0; i < (int)CURY_TOKEN_COUNT; ++i) {
    CHECK(strcmp(cury_token_kind_name((CuryTokenKind)i), "UNKNOWN") != 0);
  }

  /* Keyword classification */

  CHECK(cury_token_is_keyword(CURY_TOKEN_LET));
  CHECK(cury_token_is_keyword(CURY_TOKEN_FN));
  CHECK(cury_token_is_keyword(CURY_TOKEN_IMPORT));

  CHECK(!cury_token_is_keyword(CURY_TOKEN_INTEGER));
  CHECK(!cury_token_is_keyword(CURY_TOKEN_IDENTIFIER));

  /* Literal classification */

  CHECK(cury_token_is_literal(CURY_TOKEN_INTEGER));
  CHECK(cury_token_is_literal(CURY_TOKEN_FLOAT));
  CHECK(cury_token_is_literal(CURY_TOKEN_STRING));
  CHECK(cury_token_is_literal(CURY_TOKEN_TRUE));

  CHECK(!cury_token_is_literal(CURY_TOKEN_LET));

  /* Operator classification */

  CHECK(cury_token_is_operator(CURY_TOKEN_PLUS));
  CHECK(cury_token_is_operator(CURY_TOKEN_EQUAL_EQUAL));
  CHECK(cury_token_is_operator(CURY_TOKEN_OR_OR));

  CHECK(!cury_token_is_operator(CURY_TOKEN_IDENTIFIER));
  CHECK(!cury_token_is_operator(CURY_TOKEN_LEFT_PAREN));

  /* Non-owning string views */

  const char source[] = "let age = 21";

  CuryStringView view = {.data = source + 4, .length = 3};

  CHECK(cury_string_view_equals(view, "age"));
  CHECK(!cury_string_view_equals(view, "ages"));
  CHECK(!cury_string_view_equals(view, "Age"));
  CHECK(!cury_string_view_equals(view, NULL));

  /* Empty string views */

  CuryStringView empty = {.data = NULL, .length = 0};

  CHECK(cury_string_view_equals(empty, ""));
  CHECK(!cury_string_view_equals(empty, "a"));

  /* Invalid non-empty view */

  CuryStringView invalid = {.data = NULL, .length = 3};

  CHECK(!cury_string_view_equals(invalid, "age"));

  /* Complete token representation */

  CuryToken token = {.kind = CURY_TOKEN_IDENTIFIER,

                     .lexeme = {.data = source + 4, .length = 3},

                     .span = {.start = {.offset = 4, .line = 1, .column = 5},

                              .end = {.offset = 7, .line = 1, .column = 8}}};

  CHECK(token.kind == CURY_TOKEN_IDENTIFIER);

  CHECK(cury_string_view_equals(token.lexeme, "age"));

  CHECK(token.span.start.offset == 4);
  CHECK(token.span.end.offset == 7);

  CHECK(token.span.end.offset - token.span.start.offset == token.lexeme.length);

  printf("Cury token system tests passed.\n");

  return EXIT_SUCCESS;
}