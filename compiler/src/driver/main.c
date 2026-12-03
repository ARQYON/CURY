#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cury/version.h"

static void print_version(void) {
  printf("%s Compiler v%d.%d.%d%s\n", CURY_LANGUAGE_NAME, CURY_VERSION_MAJOR,
         CURY_VERSION_MINOR, CURY_VERSION_PATCH, CURY_VERSION_SUFFIX);

  printf("%s\n", CURY_ORGANIZATION);
  printf("Compiler Standard: C17\n\n");
  printf("%s\n", CURY_TAGLINE);
}

static void print_help(void) {
  printf("Cury Programming Language Compiler\n\n");

  printf("Usage:\n");
  printf("  curyc [options]\n\n");

  printf("Available options:\n");
  printf("  -h, --help       Display help information\n");
  printf("  -v, --version    Display compiler version\n");

  printf("\n");
  printf("Source compilation is not implemented yet.\n");
}

int main(int argc, char *argv[]) {
  if (argc == 1) {
    print_help();
    return EXIT_SUCCESS;
  }

  if (argc == 2) {
    if (strcmp(argv[1], "--version") == 0 || strcmp(argv[1], "-v") == 0) {
      print_version();
      return EXIT_SUCCESS;
    }

    if (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0) {
      print_help();
      return EXIT_SUCCESS;
    }
  }

  fprintf(stderr, "error: unsupported command or arguments\n");
  fprintf(stderr, "Use 'curyc --help' for available options.\n");

  return EXIT_FAILURE;
}