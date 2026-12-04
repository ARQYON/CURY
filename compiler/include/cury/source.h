#ifndef CURY_SOURCE_H
#define CURY_SOURCE_H

#include <stddef.h>

typedef enum {
  CURY_SOURCE_OK = 0,
  CURY_SOURCE_INVALID_ARGUMENT,
  CURY_SOURCE_OPEN_FAILED,
  CURY_SOURCE_READ_FAILED,
  CURY_SOURCE_TOO_LARGE,
  CURY_SOURCE_OUT_OF_MEMORY

} CurySourceResult;

typedef struct {
  char *path;
  char *content;
  size_t length;

} CurySource;

void cury_source_init(CurySource *source);

CurySourceResult cury_source_load(CurySource *source, const char *path);

void cury_source_destroy(CurySource *source);

const char *cury_source_result_message(CurySourceResult result);

#endif