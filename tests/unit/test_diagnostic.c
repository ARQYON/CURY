#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cury/diagnostic.h"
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
  CuryDiagnosticCode expected;

} DiagnosticTestCase;

int main(void) {
  const DiagnosticTestCase cases[] = {
      {"@", CURY_DIAG_UNEXPECTED_CHARACTER},
      {"&", CURY_DIAG_UNEXPECTED_CHARACTER},
      {"|", CURY_DIAG_UNEXPECTED_CHARACTER},
      {"\"Hello", CURY_DIAG_UNTERMINATED_STRING},
      {"\"Hello\\q\"", CURY_DIAG_INVALID_STRING_ESCAPE},
      {"1e+", CURY_DIAG_INVALID_EXPONENT},
      {"'A", CURY_DIAG_UNTERMINATED_CHARACTER},
      {"'\\q'", CURY_DIAG_INVALID_CHARACTER_ESCAPE},
      {"''", CURY_DIAG_INVALID_CHARACTER_LENGTH},
      {"'ABC'", CURY_DIAG_INVALID_CHARACTER_LENGTH},
      {"/* unfinished", CURY_DIAG_UNTERMINATED_COMMENT}};

  const size_t count = sizeof(cases) / sizeof(cases[0]);

  for (size_t i = 0; i < count; ++i) {
    CurySource source = {0};

    source.content = (char *)cases[i].input;
    source.length = strlen(cases[i].input);

    CuryLexer lexer;

    CHECK(cury_lexer_init(&lexer, &source));

    CHECK(cury_lexer_last_diagnostic(&lexer) == NULL);

    CuryToken token = cury_lexer_next_token(&lexer);

    CHECK(token.kind == CURY_TOKEN_INVALID);

    const CuryDiagnostic *diagnostic = cury_lexer_last_diagnostic(&lexer);

    CHECK(diagnostic != NULL);

    CHECK(diagnostic->severity == CURY_DIAGNOSTIC_ERROR);

    CHECK(diagnostic->code == cases[i].expected);

    CHECK(diagnostic->span.start.offset == token.span.start.offset);

    CHECK(diagnostic->span.end.offset == token.span.end.offset);

    CHECK(diagnostic->span.start.line == 1);

    CHECK(diagnostic->span.start.column == 1);

    cury_diagnostic_print(stdout, "test.cy", diagnostic);

    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_EOF);

    CHECK(cury_lexer_last_diagnostic(&lexer) == NULL);
  }

  /*
   * Embedded null diagnostic.
   */
  {
    char input[] = {'\0'};

    CurySource source = {0};

    source.content = input;
    source.length = sizeof(input);

    CuryLexer lexer;

    CHECK(cury_lexer_init(&lexer, &source));

    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_INVALID);

    const CuryDiagnostic *diagnostic = cury_lexer_last_diagnostic(&lexer);

    CHECK(diagnostic != NULL);

    CHECK(diagnostic->code == CURY_DIAG_EMBEDDED_NULL);
  }

  /*
   * Unsupported character byte diagnostic.
   */
  {
    char input[] = {'\'', (char)0xFF, '\''};

    CurySource source = {0};

    source.content = input;
    source.length = sizeof(input);

    CuryLexer lexer;

    CHECK(cury_lexer_init(&lexer, &source));

    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_INVALID);

    const CuryDiagnostic *diagnostic = cury_lexer_last_diagnostic(&lexer);

    CHECK(diagnostic != NULL);

    CHECK(diagnostic->code == CURY_DIAG_UNSUPPORTED_CHARACTER);
  }

  /*
   * Verify recovery and diagnostic reset.
   */
  {
    char input[] = "@ let";

    CurySource source = {0};

    source.content = input;
    source.length = sizeof(input) - 1;

    CuryLexer lexer;

    CHECK(cury_lexer_init(&lexer, &source));

    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_INVALID);

    CHECK(cury_lexer_last_diagnostic(&lexer) != NULL);

    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_LET);

    CHECK(cury_lexer_last_diagnostic(&lexer) == NULL);
  }

  /*
   * Verify diagnostic formatting.
   */
  {
    FILE *stream = tmpfile();

    CHECK(stream != NULL);

    CuryDiagnostic diagnostic = {0};

    diagnostic.severity = CURY_DIAGNOSTIC_ERROR;

    diagnostic.code = CURY_DIAG_INVALID_EXPONENT;

    diagnostic.span.start.line = 2;
    diagnostic.span.start.column = 5;

    cury_diagnostic_print(stream, "example.cy", &diagnostic);

    rewind(stream);

    char output[256];

    CHECK(fgets(output, sizeof(output), stream) != NULL);

    fclose(stream);

    CHECK(strcmp(output, "example.cy:2:5: error[E1004]: "
                         "malformed numeric exponent\n") == 0);
  }

  CHECK(cury_lexer_last_diagnostic(NULL) == NULL);

  printf("\nAll %zu diagnostic scenarios passed.\n", count + 4);

  return EXIT_SUCCESS;
}