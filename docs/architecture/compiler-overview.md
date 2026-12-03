# Cury Compiler Architecture

## Overview

Cury is an experimental, statically typed, general-purpose
programming language developed by ARQYON Tech.

The core compiler is implemented in C17 using a modular
architecture.

## Compiler Identity

- Language: Cury
- Compiler: curyc
- Source extension: .cy
- Version: 0.1.0-dev
- Implementation language: C17
- Build system: CMake

## Compilation Pipeline

Cury Source Code <br>
    -> Source Manager <br>
    -> Lexer <br>
    -> Parser <br>
    -> Abstract Syntax Tree <br>
    -> Semantic Analysis <br>
    -> Type Checking <br>
    -> Ownership Analysis <br>
    -> Intermediate Representation <br>
    -> Optimization <br>
    -> Code Generation <br>
    -> Linking <br>
    -> Executable <br>

## Implemented Components

- Compiler entry point
- Version information
- Command-line help
- Unsupported argument handling
- CMake build configuration

## Compiler Driver

The compiler driver is responsible for receiving command-line
arguments and coordinating compiler components.

Currently, it supports version and help commands.

## Memory Management

The initial compiler driver does not require dynamic memory
allocation.

Future compiler components will use explicit ownership rules,
checked allocations, bounds checking, and documented resource
cleanup.

## Testing

Automated CLI integration tests are registered using CTest.

Run tests using:

    ctest --preset debug

## Current Limitations

- Source file processing is not implemented.
- Lexical analysis is not implemented.
- Parsing is not implemented.
- Type checking is not implemented.
- Native code generation is not implemented.
- Language-level memory safety is not implemented.

## Next Component

Source Manager and Lexical Analyzer.