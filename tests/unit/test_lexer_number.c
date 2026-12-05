#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cury/lexer.h"
#include "cury/source.h"
#include "cury/token.h"

#define CHECK(condition)                                                       \
  do {                                                                         \
    if (!(condition)) {                                                        \
      fprintf(stderr, "Failed: %s at line %d\n", #condition, __LINE__);        \
      return EXIT_FAILURE;                                                     \
    }                                                                          \
  } while (0)

typedef struct {
  const char *input;
  CuryTokenKind expected;
} NumberTestCase;

int main(void) {
  const NumberTestCase cases[] = {
      {"0", CURY_TOKEN_INTEGER},      {"123", CURY_TOKEN_INTEGER},
      {"999999", CURY_TOKEN_INTEGER},
      {"3.14", CURY_TOKEN_FLOAT},     {"0.001", CURY_TOKEN_FLOAT},
      {"123.456", CURY_TOKEN_FLOAT},  {"0.0", CURY_TOKEN_FLOAT},
      {"1e10", CURY_TOKEN_FLOAT},     {"1E10", CURY_TOKEN_FLOAT},
      {"1e+10", CURY_TOKEN_FLOAT},    {"1e-10", CURY_TOKEN_FLOAT},
      {"3.14e10", CURY_TOKEN_FLOAT},  {"2.5E-8", CURY_TOKEN_FLOAT},
      {"1e", CURY_TOKEN_INVALID},     {"1e+", CURY_TOKEN_INVALID},
      {"1e-", CURY_TOKEN_INVALID},    {"3.14E+", CURY_TOKEN_INVALID}};

  const size_t count = sizeof(cases) / sizeof(cases[0]);

  for (size_t i = 0; i < count; ++i) {
    CurySource source = {0};

    source.content = (char *)cases[i].input;
    source.length = strlen(cases[i].input);

    CuryLexer lexer;

    CHECK(cury_lexer_init(&lexer, &source));

    CuryToken token = cury_lexer_next_token(&lexer);
    CHECK(token.kind == cases[i].expected);
    CHECK(token.lexeme.length == source.length);
    CHECK(token.span.start.offset == 0);
    CHECK(token.span.end.offset == source.length);
    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_EOF);
    printf("PASS: %s -> %s\n", cases[i].input,
           cury_token_kind_name(token.kind));
  }

  /*
   * Verify punctuation and operator boundaries.
   */
  {
    char input[] = "12. .5 -3.14 1.2.3";
    const CuryTokenKind expected[] = {CURY_TOKEN_INTEGER, CURY_TOKEN_DOT,
                                      CURY_TOKEN_DOT,     CURY_TOKEN_INTEGER,
                                      CURY_TOKEN_MINUS,   CURY_TOKEN_FLOAT,
                                      CURY_TOKEN_FLOAT,   CURY_TOKEN_DOT,
                                      CURY_TOKEN_INTEGER,
                                      CURY_TOKEN_EOF};
    CurySource source = {0};
    source.content = input;
    source.length = sizeof(input) - 1;
    CuryLexer lexer;
    CHECK(cury_lexer_init(&lexer, &source));
    const size_t expected_count = sizeof(expected) / sizeof(expected[0]);
    for (size_t i = 0; i < expected_count; ++i) {
      CuryToken token = cury_lexer_next_token(&lexer);
      CHECK(token.kind == expected[i]);
    }
    printf("PASS: Numeric token boundaries\n");
  }
  /*
   * Verify recovery after malformed exponents.
   */
  {
    char input[] = "1e+ let";
    CurySource source = {0};
    source.content = input;
    source.length = sizeof(input) - 1;
    CuryLexer lexer;
    CHECK(cury_lexer_init(&lexer, &source));
    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_INVALID);
    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_LET);
    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_EOF);
    printf("PASS: Malformed exponent recovery\n");
  }
  printf("\nAll %zu numeric test scenarios passed.\n", count + 2);
  return EXIT_SUCCESS;
}