# Cury Diagnostic Architecture

## Overview

The Cury compiler provides structured diagnostics
for reporting errors, warnings, and informational notes.

## Diagnostic Structure

Every diagnostic contains:

- Severity
- Diagnostic code
- Source span

Diagnostic messages are obtained from stable codes.

## Diagnostic Code Ranges

| Range | Compiler Stage |
|---|---|
| 1000-1999 | Lexical analysis |
| 2000-2999 | Syntax analysis |
| 3000-3999 | Semantic analysis |
| 4000-4999 | Type checking |
| 5000-5999 | Memory safety |
| 6000-6999 | Code generation |

## Lexical Diagnostic Codes

| Code | Description |
|---|---|
| E1001 | Unexpected character |
| E1002 | Unterminated string |
| E1003 | Invalid string escape |
| E1004 | Invalid numeric exponent |
| E1005 | Unterminated character |
| E1006 | Invalid character escape |
| E1007 | Invalid character length |
| E1008 | Unterminated block comment |
| E1009 | Embedded null byte |
| E1010 | Unsupported character byte |

## Ownership

Diagnostics are stored directly inside the lexer.

No dynamic memory allocation is required.

The last diagnostic is available until the next
token request or lexer reinitialization.

## Error Recovery

Invalid tokens preserve their source spans.

The lexer continues scanning after recoverable errors.

## Current Limitations

- One diagnostic per invalid token.
- Diagnostic spans cover the complete invalid token.
- No source-line excerpts.
- No caret highlighting.
- No suggested corrections.
- No diagnostic collection or sorting.

These capabilities will be introduced in later
compiler development milestones.