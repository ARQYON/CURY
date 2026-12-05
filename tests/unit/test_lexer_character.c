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
} CharacterTestCase;

int main(void) {
  const CharacterTestCase cases[] = {
      {"'A'", CURY_TOKEN_CHARACTER},   {"'z'", CURY_TOKEN_CHARACTER},
      {"'7'", CURY_TOKEN_CHARACTER},   {"'@'", CURY_TOKEN_CHARACTER},
      {"' '", CURY_TOKEN_CHARACTER},   {"'\\n'", CURY_TOKEN_CHARACTER},
      {"'\\r'", CURY_TOKEN_CHARACTER}, {"'\\t'", CURY_TOKEN_CHARACTER},
      {"'\\0'", CURY_TOKEN_CHARACTER}, {"'\\\\'", CURY_TOKEN_CHARACTER},
      {"'\\''", CURY_TOKEN_CHARACTER}, {"'\\\"'", CURY_TOKEN_CHARACTER},
      {"''", CURY_TOKEN_INVALID},      {"'AB'", CURY_TOKEN_INVALID},
      {"'ABC'", CURY_TOKEN_INVALID},   {"'\\q'", CURY_TOKEN_INVALID},
      {"'A", CURY_TOKEN_INVALID},      {"'", CURY_TOKEN_INVALID},
      {"'\\", CURY_TOKEN_INVALID},     {"'\\nA'", CURY_TOKEN_INVALID}};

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
    printf("PASS: Character case %zu (%s)\n", i + 1,
           cury_token_kind_name(token.kind));
  }

  /*
   * Verify newline recovery.
   */
  {
    char input[] = "'A\nlet";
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
    printf("PASS: Character newline recovery\n");
  }

  /*
   * Verify embedded null byte detection.
   */
  {
    char input[] = {'\'', '\0', '\''};
    CurySource source = {0};
    source.content = input;
    source.length = sizeof(input);
    CuryLexer lexer;
    CHECK(cury_lexer_init(&lexer, &source));
    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_INVALID);
    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_EOF);
    printf("PASS: Embedded null byte detection\n");
  }

  /*
   * Reject unsupported non-ASCII bytes.
   */
  {
    char input[] = {'\'', (char)0xC3, (char)0xA9, '\''};
    CurySource source = {0};
    source.content = input;
    source.length = sizeof(input);
    CuryLexer lexer;
    CHECK(cury_lexer_init(&lexer, &source));
    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_INVALID);
    CHECK(cury_lexer_next_token(&lexer).kind == CURY_TOKEN_EOF);
    printf("PASS: Unsupported non-ASCII character\n");
  }
  printf("\nAll %zu character test scenarios passed.\n", count + 3);
  return EXIT_SUCCESS;
}