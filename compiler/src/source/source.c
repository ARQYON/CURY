#include "cury/source.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CURY_MAX_SOURCE_SIZE ((size_t)64 * 1024 * 1024)

void cury_source_init(CurySource *source) {
  if (source == NULL) {
    return;
  }

  source->path = NULL;
  source->content = NULL;
  source->length = 0;
}

void cury_source_destroy(CurySource *source) {
  if (source == NULL) {
    return;
  }

  free(source->path);
  free(source->content);

  cury_source_init(source);
}

CurySourceResult cury_source_load(CurySource *source, const char *path) {
  if (source == NULL || path == NULL || path[0] == '\0') {
    return CURY_SOURCE_INVALID_ARGUMENT;
  }

  FILE *file = fopen(path, "rb");

  if (file == NULL) {
    return CURY_SOURCE_OPEN_FAILED;
  }

  if (fseek(file, 0, SEEK_END) != 0) {
    fclose(file);
    return CURY_SOURCE_READ_FAILED;
  }

  long file_size = ftell(file);

  if (file_size < 0) {
    fclose(file);
    return CURY_SOURCE_READ_FAILED;
  }

  if ((uintmax_t)file_size > CURY_MAX_SOURCE_SIZE) {
    fclose(file);
    return CURY_SOURCE_TOO_LARGE;
  }

  if (fseek(file, 0, SEEK_SET) != 0) {
    fclose(file);
    return CURY_SOURCE_READ_FAILED;
  }

  size_t length = (size_t)file_size;

  char *content = malloc(length + 1);

  if (content == NULL) {
    fclose(file);
    return CURY_SOURCE_OUT_OF_MEMORY;
  }

  size_t bytes_read = fread(content, 1, length, file);

  int read_failed = ferror(file);
  int close_failed = fclose(file);

  if (bytes_read != length || read_failed || close_failed) {
    free(content);
    return CURY_SOURCE_READ_FAILED;
  }

  content[length] = '\0';

  size_t path_length = strlen(path);

  if (path_length == SIZE_MAX) {
    free(content);
    return CURY_SOURCE_TOO_LARGE;
  }

  char *path_copy = malloc(path_length + 1);

  if (path_copy == NULL) {
    free(content);
    return CURY_SOURCE_OUT_OF_MEMORY;
  }

  memcpy(path_copy, path, path_length + 1);

  cury_source_destroy(source);

  source->path = path_copy;
  source->content = content;
  source->length = length;

  return CURY_SOURCE_OK;
}

const char *cury_source_result_message(CurySourceResult result) {
  switch (result) {
  case CURY_SOURCE_OK:
    return "Success";

  case CURY_SOURCE_INVALID_ARGUMENT:
    return "Invalid source argument";

  case CURY_SOURCE_OPEN_FAILED:
    return "Unable to open source file";

  case CURY_SOURCE_READ_FAILED:
    return "Unable to read source file";

  case CURY_SOURCE_TOO_LARGE:
    return "Source file exceeds supported size";

  case CURY_SOURCE_OUT_OF_MEMORY:
    return "Unable to allocate source memory";

  default:
    return "Unknown source error";
  }
}