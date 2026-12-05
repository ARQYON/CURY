# Cury Lexical Analyzer

## Purpose

Converts source bytes into meaningful lexical tokens.

## Architecture

The lexer depends on the source manager and token
system.

## Algorithms

- Single-pass scanning
- Character lookahead
- Maximal munch
- ASCII character classification
- Zero-copy token construction

## Supported Features

- Integer literals
- Arithmetic operators
- Assignment operators
- Comparison operators
- Logical operators
- Delimiters
- Punctuation
- Newline recognition
- End-of-file detection
- Invalid character detection

## Source Positions

Byte offsets start at zero.
Line and column numbers start at one.

CRLF is recognized as one logical newline.

## Memory Management

The lexer borrows the source buffer.
Tokens borrow their lexemes from the source buffer.

No dynamic allocation is required during basic
token recognition.

The source must remain alive and unchanged while
the lexer and its tokens reference it.

## Complexity

Time: O(n)
Additional lexer state memory: O(1)

## Current Limitations

- No identifier recognition.
- No keyword recognition.
- No string or character literal recognition.
- No floating-point recognition.
- No comment processing.
- No Unicode-aware columns.
- No compiler CLI integration.

## String Literal Recognition

The lexer recognizes double-quoted string literals using
a single-pass scanning algorithm.

Escape sequences are validated during lexical analysis.
Invalid strings produce CURY_TOKEN_INVALID.

The scanner preserves the zero-copy token architecture
and performs no additional dynamic memory allocation.

Malformed strings recover at a closing quotation mark,
a raw newline, or the end of the source buffer.

## Numeric and Character Recognition

The lexer supports decimal integer literals,
floating-point literals, scientific notation,
and ASCII character literals.

Numeric recognition uses bounded lookahead to
distinguish fractional components from punctuation.

Character recognition validates literal length
and escape sequences.

Both scanners preserve zero-copy token representation
and require no additional dynamic memory allocation.

Numeric conversion, character decoding, overflow
checking, and type resolution are deferred to later
compiler stages.

## Structured Lexical Diagnostics

The lexer records a structured diagnostic whenever
an invalid token is produced during normal scanning.

Diagnostics contain stable error codes, severity,
and source spans.

The compiler driver retrieves and prints diagnostics
without changing the token representation.

Diagnostic state is reset before each token request.

The diagnostic system requires constant additional
memory and no dynamic allocation.