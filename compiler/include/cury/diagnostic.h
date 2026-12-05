#ifndef CURY_DIAGNOSTIC_H
#define CURY_DIAGNOSTIC_H

#include <stdio.h>

#include "cury/token.h"

typedef enum {
  CURY_DIAGNOSTIC_NOTE = 0,
  CURY_DIAGNOSTIC_WARNING,
  CURY_DIAGNOSTIC_ERROR
} CuryDiagnosticSeverity;

typedef enum {
  CURY_DIAG_NONE = 0,
  CURY_DIAG_UNEXPECTED_CHARACTER = 1001,
  CURY_DIAG_UNTERMINATED_STRING = 1002,
  CURY_DIAG_INVALID_STRING_ESCAPE = 1003,
  CURY_DIAG_INVALID_EXPONENT = 1004,
  CURY_DIAG_UNTERMINATED_CHARACTER = 1005,
  CURY_DIAG_INVALID_CHARACTER_ESCAPE = 1006,
  CURY_DIAG_INVALID_CHARACTER_LENGTH = 1007,
  CURY_DIAG_UNTERMINATED_COMMENT = 1008,
  CURY_DIAG_EMBEDDED_NULL = 1009,
  CURY_DIAG_UNSUPPORTED_CHARACTER = 1010
} CuryDiagnosticCode;
typedef struct {
  CuryDiagnosticSeverity severity;
  CuryDiagnosticCode code;
  CurySourceSpan span;
} CuryDiagnostic;
const char *cury_diagnostic_message(CuryDiagnosticCode code);
const char *cury_diagnostic_severity_name(CuryDiagnosticSeverity severity);
void cury_diagnostic_print(FILE *stream, const char *path,
                           const CuryDiagnostic *diagnostic);
#endif