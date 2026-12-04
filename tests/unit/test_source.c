#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cury/source.h"

#define CHECK(condition)                                                       \
  do {                                                                         \
    if (!(condition)) {                                                        \
      fprintf(stderr, "Failed: %s\n", #condition);                             \
      cury_source_destroy(&source);                                            \
      return EXIT_FAILURE;                                                     \
    }                                                                          \
  } while (0)

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Expected source file path.\n");
    return EXIT_FAILURE;
  }

  CurySource source;

  cury_source_init(&source);

  CHECK(source.path == NULL);
  CHECK(source.content == NULL);
  CHECK(source.length == 0);

  CurySourceResult result = cury_source_load(&source, argv[1]);

  CHECK(result == CURY_SOURCE_OK);
  CHECK(source.path != NULL);
  CHECK(source.content != NULL);
  CHECK(source.length > 0);
  CHECK(strcmp(source.path, argv[1]) == 0);
  CHECK(source.content[source.length] == '\0');

  CHECK(strstr(source.content, "Hello, Cury!") != NULL);

  char *previous_content = source.content;

  result = cury_source_load(&source, NULL);

  CHECK(result == CURY_SOURCE_INVALID_ARGUMENT);
  CHECK(source.content == previous_content);

  result = cury_source_load(&source, argv[1]);

  CHECK(result == CURY_SOURCE_OK);
  CHECK(source.content != NULL);

  printf("Source file: %s\n", source.path);
  printf("Source size: %zu bytes\n", source.length);
  printf("Source content:\n%s\n", source.content);

  cury_source_destroy(&source);

  CHECK(source.path == NULL);
  CHECK(source.content == NULL);
  CHECK(source.length == 0);

  cury_source_destroy(&source);

  printf("Source manager tests passed.\n");

  return EXIT_SUCCESS;
}