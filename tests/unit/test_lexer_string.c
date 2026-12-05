#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cury/lexer.h"
#include "cury/source.h"
#include "cury/token.h"

#define CHECK(condition)                                                       \
  do {                                                                         \
    if (!(condition)) {                                                        \
      fprintf(stderr, "Test failed: %s at line %d\n", #condition, __LINE__);   \
      return EXIT_FAILURE;                                                     \
    }                                                                          \
  } while (0)

typedef struct {
  const char *input;
  CuryTokenKind expected_kind;
} StringTestCase;

int main(void) {
  const StringTestCase cases[] = {
      {"\"Hello, Cury!\"", CURY_TOKEN_STRING},
      {"\"\"", CURY_TOKEN_STRING},
      {"\"Hello\\nWorld\"", CURY_TOKEN_STRING},
      {"\"Hello\\rWorld\"", CURY_TOKEN_STRING},
      {"\"Hello\\tWorld\"", CURY_TOKEN_STRING},
      {"\"C:\\\\Users\"", CURY_TOKEN_STRING},
      {"\"He said \\\"Hello\\\"\"", CURY_TOKEN_STRING},
      {"\"Null\\0Character\"", CURY_TOKEN_STRING},
      {"\"Invalid\\q\"", CURY_TOKEN_INVALID},
      {"\"Unterminated", CURY_TOKEN_INVALID},
      {"\"Trailing backslash\\", CURY_TOKEN_INVALID},
      {"\"", CURY_TOKEN_INVALID}};

  const size_t case_count = sizeof(cases) / sizeof(cases[0]);

  for (size_t i = 0; i < case_count; ++i) {
    CurySource source = {0};

    source.content = (char *)cases[i].input;
    source.length = strlen(cases[i].input);

    CuryLexer lexer;

    CHECK(cury_lexer_init(&lexer, &source));

    CuryToken token = cury_lexer_next_token(&lexer);

    CHECK(token.kind == cases[i].expected_kind);
    CHECK(token.lexeme.length == source.length);
    CHECK(token.span.start.offset == 0);
    CHECK(token.span.end.offset == source.length);
    CHECK(token.span.start.line == 1);
    CHECK(token.span.start.column == 1);

    CuryToken eof = cury_lexer_next_token(&lexer);

    CHECK(eof.kind == CURY_TOKEN_EOF);

    printf("PASS: String case %zu (%s)\n", i + 1,
           cury_token_kind_name(token.kind));
  }

  /*
   * Verify that an invalid string does not
   * consume the following newline.
   */
  {
    char input[] = "\"Unterminated\nlet";

    CurySource source = {0};

    source.content = input;
    source.length = sizeof(input) - 1;

    CuryLexer lexer;

    CHECK(cury_lexer_init(&lexer, &source));

    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_INVALID);

    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_NEWLINE);

    CuryToken keyword = cury_lexer_next_token(&lexer);

    CHECK(keyword.kind == CURY_TOKEN_LET);
    CHECK(keyword.span.start.line == 2);
    CHECK(keyword.span.start.column == 1);

    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_EOF);

    printf("PASS: Newline error recovery\n");
  }

  /*
   * Verify recovery after an invalid escape.
   */
  {
    char input[] = "\"Invalid\\q\" let";

    CurySource source = {0};

    source.content = input;
    source.length = sizeof(input) - 1;

    CuryLexer lexer;

    CHECK(cury_lexer_init(&lexer, &source));

    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_INVALID);

    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_LET);

    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_EOF);

    printf("PASS: Invalid escape recovery\n");
  }

  /*
   * Verify embedded null byte detection.
   */
  {
    char input[] = {'"', 'a', '\0', 'b', '"'};

    CurySource source = {0};

    source.content = input;
    source.length = sizeof(input);

    CuryLexer lexer;

    CHECK(cury_lexer_init(&lexer, &source));

    CuryToken token = cury_lexer_next_token(&lexer);

    CHECK(token.kind == CURY_TOKEN_INVALID);
    CHECK(token.lexeme.length == sizeof(input));

    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_EOF);

    printf("PASS: Embedded null byte detection\n");
  }

  printf("\nAll %zu string test cases passed.\n", case_count + 3);

  return EXIT_SUCCESS;
}