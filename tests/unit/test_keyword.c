#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cury/keyword.h"
#include "cury/lexer.h"

#define CHECK(condition)                                                       \
  do {                                                                         \
    if (!(condition)) {                                                        \
      fprintf(stderr, "Failed at line %d: %s\n", __LINE__, #condition);        \
      return EXIT_FAILURE;                                                     \
    }                                                                          \
  } while (0)

typedef struct {
  const char *text;
  CuryTokenKind expected;

} KeywordTest;

int main(void) {
  const KeywordTest cases[] = {{"let", CURY_TOKEN_LET},
                               {"mut", CURY_TOKEN_MUT},
                               {"const", CURY_TOKEN_CONST},
                               {"fn", CURY_TOKEN_FN},
                               {"return", CURY_TOKEN_RETURN},

                               {"if", CURY_TOKEN_IF},
                               {"else", CURY_TOKEN_ELSE},
                               {"for", CURY_TOKEN_FOR},
                               {"while", CURY_TOKEN_WHILE},
                               {"in", CURY_TOKEN_IN},

                               {"break", CURY_TOKEN_BREAK},
                               {"continue", CURY_TOKEN_CONTINUE},

                               {"true", CURY_TOKEN_TRUE},
                               {"false", CURY_TOKEN_FALSE},
                               {"import", CURY_TOKEN_IMPORT},

                               {"age", CURY_TOKEN_IDENTIFIER},
                               {"student_name", CURY_TOKEN_IDENTIFIER},
                               {"_private", CURY_TOKEN_IDENTIFIER},
                               {"student21", CURY_TOKEN_IDENTIFIER},
                               {"calculateSum", CURY_TOKEN_IDENTIFIER},
                               {"MAX_SIZE", CURY_TOKEN_IDENTIFIER},

                               {"letter", CURY_TOKEN_IDENTIFIER},
                               {"returnValue", CURY_TOKEN_IDENTIFIER},
                               {"trueValue", CURY_TOKEN_IDENTIFIER},
                               {"ifElse", CURY_TOKEN_IDENTIFIER},
                               {"Let", CURY_TOKEN_IDENTIFIER},
                               {"RETURN", CURY_TOKEN_IDENTIFIER}};

  size_t count = sizeof(cases) / sizeof(cases[0]);

  /* Keyword lookup tests */

  for (size_t i = 0; i < count; ++i) {
    CuryStringView view = {.data = cases[i].text,
                           .length = strlen(cases[i].text)};

    CHECK(cury_keyword_lookup(view) == cases[i].expected);
  }

  /* Invalid views */

  CuryStringView empty = {.data = NULL, .length = 0};

  CHECK(cury_keyword_lookup(empty) == CURY_TOKEN_INVALID);

  CuryStringView invalid = {.data = NULL, .length = 3};

  CHECK(cury_keyword_lookup(invalid) == CURY_TOKEN_INVALID);

  /* Non-null-terminated keyword */

  const char raw_keyword[] = {'l', 'e', 't'};

  CuryStringView raw_view = {.data = raw_keyword,
                             .length = sizeof(raw_keyword)};

  CHECK(cury_keyword_lookup(raw_view) == CURY_TOKEN_LET);

  /* Full lexer integration */

  char content[] = "let age = 21\n"
                   "mut score = 100\n"
                   "fn main() { return 0 }\n"
                   "true false returnValue _name2";

  CurySource source = {
      .path = NULL, .content = content, .length = sizeof(content) - 1};

  CuryLexer lexer;

  CHECK(cury_lexer_init(&lexer, &source));

  const CuryTokenKind expected[] = {
      CURY_TOKEN_LET,         CURY_TOKEN_IDENTIFIER,  CURY_TOKEN_EQUAL,
      CURY_TOKEN_INTEGER,     CURY_TOKEN_NEWLINE,

      CURY_TOKEN_MUT,         CURY_TOKEN_IDENTIFIER,  CURY_TOKEN_EQUAL,
      CURY_TOKEN_INTEGER,     CURY_TOKEN_NEWLINE,

      CURY_TOKEN_FN,          CURY_TOKEN_IDENTIFIER,  CURY_TOKEN_LEFT_PAREN,
      CURY_TOKEN_RIGHT_PAREN, CURY_TOKEN_LEFT_BRACE,  CURY_TOKEN_RETURN,
      CURY_TOKEN_INTEGER,     CURY_TOKEN_RIGHT_BRACE, CURY_TOKEN_NEWLINE,

      CURY_TOKEN_TRUE,        CURY_TOKEN_FALSE,       CURY_TOKEN_IDENTIFIER,
      CURY_TOKEN_IDENTIFIER,

      CURY_TOKEN_EOF};

  size_t token_count = sizeof(expected) / sizeof(expected[0]);

  for (size_t i = 0; i < token_count; ++i) {
    CuryToken token = cury_lexer_next_token(&lexer);

    CHECK(token.kind == expected[i]);

    CHECK(token.span.end.offset - token.span.start.offset ==
          token.lexeme.length);

    printf("%-18s %.*s\n", cury_token_kind_name(token.kind),
           (int)token.lexeme.length, token.lexeme.data);
  }

  CHECK(cury_lexer_is_at_end(&lexer));

  printf("\nKeyword and identifier tests passed.\n");

  return EXIT_SUCCESS;
}