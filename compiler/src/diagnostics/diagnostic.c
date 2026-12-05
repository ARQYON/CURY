#include "cury/diagnostic.h"

const char *cury_diagnostic_message(CuryDiagnosticCode code) {
  switch (code) {
  case CURY_DIAG_NONE:
    return "no diagnostic";

  case CURY_DIAG_UNEXPECTED_CHARACTER:
    return "unexpected character";

  case CURY_DIAG_UNTERMINATED_STRING:
    return "unterminated string literal";

  case CURY_DIAG_INVALID_STRING_ESCAPE:
    return "invalid string escape sequence";

  case CURY_DIAG_INVALID_EXPONENT:
    return "malformed numeric exponent";

  case CURY_DIAG_UNTERMINATED_CHARACTER:
    return "unterminated character literal";

  case CURY_DIAG_INVALID_CHARACTER_ESCAPE:
    return "invalid character escape sequence";

  case CURY_DIAG_INVALID_CHARACTER_LENGTH:
    return "character literal must contain exactly one character";

  case CURY_DIAG_UNTERMINATED_COMMENT:
    return "unterminated block comment";

  case CURY_DIAG_EMBEDDED_NULL:
    return "unexpected embedded null byte";

  case CURY_DIAG_UNSUPPORTED_CHARACTER:
    return "unsupported character literal byte";

  default:
    return "unknown diagnostic";
  }
}

const char *cury_diagnostic_severity_name(CuryDiagnosticSeverity severity) {
  switch (severity) {
  case CURY_DIAGNOSTIC_NOTE:
    return "note";

  case CURY_DIAGNOSTIC_WARNING:
    return "warning";

  case CURY_DIAGNOSTIC_ERROR:
    return "error";

  default:
    return "unknown";
  }
}

void cury_diagnostic_print(FILE *stream, const char *path,
                           const CuryDiagnostic *diagnostic) {
  if (stream == NULL || diagnostic == NULL) {
    return;
  }

  if (diagnostic->code == CURY_DIAG_NONE) {
    return;
  }

  if (path == NULL) {
    path = "<source>";
  }

  char prefix = 'E';

  switch (diagnostic->severity) {
  case CURY_DIAGNOSTIC_WARNING:
    prefix = 'W';
    break;

  case CURY_DIAGNOSTIC_NOTE:
    prefix = 'N';
    break;

  default:
    break;
  }

  fprintf(stream, "%s:%zu:%zu: %s[%c%04d]: %s\n", path,
          diagnostic->span.start.line, diagnostic->span.start.column,
          cury_diagnostic_severity_name(diagnostic->severity), prefix,
          (int)diagnostic->code, cury_diagnostic_message(diagnostic->code));
}