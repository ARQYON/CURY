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

## String Literals

String literals are enclosed in double quotation marks.

### Grammar

    string_literal = '"' { string_character | escape_sequence } '"'

    escape_sequence = '\' ('n' | 'r' | 't' | '\' | '"' | '0')

A string character is a source byte other than a double
quotation mark, backslash, raw newline, or null byte.

### Rules

- Empty strings are permitted.
- Escape sequences must be valid.
- Raw newlines are prohibited.
- Embedded null bytes are prohibited.
- Unterminated strings produce invalid tokens.
- Invalid escape sequences produce invalid tokens.
- Token lexemes include the surrounding quotation marks.
- String tokens reference the original source buffer.
- Escape sequences are validated but not decoded.

### Current Limitations

- Unicode escape sequences are not supported.
- Raw strings are not supported.
- Multiline strings are not supported.
- String interpolation is not supported.
- Runtime string representation is not implemented.

## Numeric Literals

### Grammar

    digit = '0' ... '9'

    integer_literal = digit { digit }

    fraction = '.' digit { digit }

    exponent = ('e' | 'E') ['+' | '-'] digit { digit }

    float_literal =
        integer_literal fraction [exponent]
        | integer_literal exponent

### Rules

- Decimal integer literals are supported.
- Decimal floating-point literals are supported.
- Scientific notation is supported.
- Exponents must contain at least one digit.
- Decimal points require digits on both sides.
- Leading signs are separate operator tokens.
- Malformed exponents produce invalid tokens.
- Numeric values are not converted during lexing.

### Limitations

- Hexadecimal literals are not supported.
- Binary literals are not supported.
- Octal literals are not supported.
- Numeric separators are not supported.
- Numeric suffixes are not supported.
- Numeric overflow checking is deferred.


## Character Literals

Character literals are enclosed in single quotation marks.

### Rules

- Exactly one printable ASCII character or supported
  escape sequence is required.
- Empty character literals are invalid.
- Multiple characters are invalid.
- Raw newlines are prohibited.
- Embedded null bytes are prohibited.
- Unicode character literals are not yet supported.
- Escape sequences are validated but not decoded.

### Supported Escapes

    \n
    \r
    \t
    \0
    \\
    \"
    \'