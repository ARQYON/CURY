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

## Next Milestone

Keyword and identifier recognition.