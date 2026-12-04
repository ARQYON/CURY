#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cury/lexer.h"
#include "cury/source.h"
#include "cury/token.h"
#include "cury/version.h"

/* ========================================
 * Compiler Version
 * ======================================== */

static void print_version(void) {
  printf("Cury Compiler v%d.%d.%d%s\n", CURY_VERSION_MAJOR, CURY_VERSION_MINOR,
         CURY_VERSION_PATCH, CURY_VERSION_SUFFIX);

  printf("ARQYON Tech\n");
  printf("Compiler Standard: C17\n\n");
  printf("%s\n", CURY_TAGLINE);
}

/* ========================================
 * Compiler Help
 * ======================================== */

static void print_help(void) {
  printf("Cury Programming Language Compiler\n\n");

  printf("Usage:\n");
  printf("  curyc [options]\n");
  printf("  curyc --tokens <source-file>\n\n");

  printf("Available options:\n");

  printf("  -h, --help       Display compiler help\n");
  printf("  -v, --version    Display compiler version\n");
  printf("  --tokens         Display lexical tokens\n");

  printf("\nExamples:\n");

  printf("  curyc --version\n");
  printf("  curyc --tokens main.cy\n");

  printf("\n");
  printf("Source compilation is not implemented yet.\n");
}

/* ========================================
 * Safe Lexeme Display
 * ======================================== */

static void print_lexeme(CuryStringView lexeme) {
  putchar('"');

  for (size_t i = 0; i < lexeme.length; ++i) {
    unsigned char character = (unsigned char)lexeme.data[i];

    switch (character) {
    case '\n':
      printf("\\n");
      break;

    case '\r':
      printf("\\r");
      break;

    case '\t':
      printf("\\t");
      break;

    case '\\':
      printf("\\\\");
      break;

    case '"':
      printf("\\\"");
      break;

    case '\0':
      printf("\\0");
      break;

    default:

      if (character >= 32 && character <= 126) {
        putchar((int)character);
      } else {
        printf("\\x%02X", (unsigned int)character);
      }

      break;
    }
  }

  putchar('"');
}
/* ========================================
 * Token Display
 * ======================================== */
static void print_token(CuryToken token) {
  printf("%-18s %-6zu %-6zu ", cury_token_kind_name(token.kind),
         token.span.start.line, token.span.start.column);
  print_lexeme(token.lexeme);
  putchar('\n');
}

/* ========================================
 * Lexical Analysis Command
 * ======================================== */
static int run_token_command(const char *path) {
  CurySource source;
  cury_source_init(&source);
  CurySourceResult result = cury_source_load(&source, path);
  if (result != CURY_SOURCE_OK) {
    fprintf(stderr, "error: %s: %s\n", path,
            cury_source_result_message(result));
    cury_source_destroy(&source);
    return EXIT_FAILURE;
  }
  CuryLexer lexer;
  if (!cury_lexer_init(&lexer, &source)) {
    fprintf(stderr, "error: unable to initialize lexer\n");
    cury_source_destroy(&source);
    return EXIT_FAILURE;
  }
  printf("Cury Lexical Analyzer\n");
  printf("---------------------\n");
  printf("Source: %s\n", source.path);
  printf("Size: %zu bytes\n\n", source.length);
  printf("%-18s %-6s %-6s %s\n", "TOKEN", "LINE", "COLUMN", "LEXEME");
  printf("---------------------------------------------\n");
  size_t token_count = 0;
  size_t error_count = 0;
  for (;;) {
    CuryToken token = cury_lexer_next_token(&lexer);
    print_token(token);
    token_count++;
    if (token.kind == CURY_TOKEN_INVALID) {
      error_count++;
      fprintf(stderr, "%s:%zu:%zu: error: invalid token\n", source.path,
              token.span.start.line, token.span.start.column);
    }

    if (token.kind == CURY_TOKEN_EOF) {
      break;
    }
  }
  printf("\nTotal tokens: %zu\n", token_count);
  printf("Lexical errors: %zu\n", error_count);
  cury_source_destroy(&source);
  return error_count == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

/* ========================================
 * Compiler Entry Point
 * ======================================== */

int main(int argc, char *argv[]) {
  if (argc == 1) {
    print_help();
    return EXIT_SUCCESS;
  }

  if (argc == 2) {
    if (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0) {
      print_help();
      return EXIT_SUCCESS;
    }

    if (strcmp(argv[1], "--version") == 0 || strcmp(argv[1], "-v") == 0) {
      print_version();
      return EXIT_SUCCESS;
    }

    if (strcmp(argv[1], "--tokens") == 0) {
      fprintf(stderr, "error: --tokens requires a source file\n");
      return EXIT_FAILURE;
    }
  }
  if (argc == 3 && strcmp(argv[1], "--tokens") == 0) {
    return run_token_command(argv[2]);
  }
  fprintf(stderr, "error: unsupported command or arguments\n");
  fprintf(stderr, "Use 'curyc --help' for available commands.\n");
  return EXIT_FAILURE;
}