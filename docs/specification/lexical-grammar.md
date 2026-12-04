# Cury Lexical Grammar

Status: Experimental
Version: 0.1.0-dev

## Character Set

The initial lexer supports ASCII identifiers.
Unicode identifiers are reserved for future development.

## Identifiers

identifier = identifier_start identifier_continue*

identifier_start = ASCII letter | "_"

identifier_continue = identifier_start | digit

Identifiers are case-sensitive.

## Reserved Keywords

let, mut, const, fn, return,
if, else, for, while, in,
break, continue, true, false, import

Reserved keywords cannot be used as ordinary identifiers.

## Integer Literals

integer = digit+

digit = "0" through "9"

Integer range validation will occur in a later
compiler stage.

## Boolean Literals

true
false

## Lexical Recognition

The lexer follows maximal munch.

Complete identifiers are scanned before keyword
classification.

## Source Positions

- Zero-based byte offsets.
- One-based line numbers.
- One-based byte columns.
- Half-open source spans.

## Current Limitations

- No Unicode identifiers.
- No floating-point literals.
- No string literals.
- No character literals.
- No comments.
- No complete syntax validation.