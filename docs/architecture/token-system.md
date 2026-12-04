# Cury Token System

## Purpose

Defines the fundamental lexical units recognized by
the Cury compiler.

## Components

- CuryTokenKind
- CuryStringView
- CurySourcePosition
- CurySourceSpan
- CuryToken

## Token Categories

- Special tokens
- Identifiers
- Literals
- Keywords
- Arithmetic operators
- Assignment operators
- Comparison operators
- Logical operators
- Delimiters
- Punctuation

## Memory Ownership

Tokens contain non-owning string views into the
original source buffer.

The source buffer must remain valid while tokens
reference its memory.

Destroying or reloading the source invalidates
existing token views.

String views are not necessarily null-terminated.

## Source Positions

- Byte offsets are zero-based.
- Line numbers are one-based.
- Column numbers are one-based.
- Source spans use half-open ranges.

## Performance

Token classification uses constant-time operations.

String views avoid unnecessary token text allocation
and copying.

String comparison has linear time complexity.

## Current Limitations

- Automatic token recognition is not implemented.
- Unicode-aware column tracking is not implemented.
- Token definitions do not establish grammar rules.
- The token vocabulary remains provisional.

## Next Milestone

Implement the lexical analyzer foundation.