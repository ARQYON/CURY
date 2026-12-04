## Compiler Usage

### Display Compiler Version

curyc --version

### Display Help

curyc --help

### Perform Lexical Analysis

curyc --tokens examples/fundamentals/variables.cy

The lexical analyzer currently supports:

- ASCII identifiers
- Reserved keywords
- Integer literals
- Boolean literals
- Arithmetic operators
- Assignment operators
- Comparison operators
- Logical operators
- Delimiters and punctuation
- Source position tracking
- Invalid token detection

Cury is currently experimental and does not yet
support program execution or native compilation.