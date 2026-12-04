# Cury Source Manager

## Purpose

Loads Cury source files into memory for compiler processing.

## Implementation

- Language: C17
- Header: compiler/include/cury/source.h
- Source: compiler/src/source/source.c

## Responsibilities

- Open source files.
- Determine file sizes.
- Allocate source buffers.
- Read source bytes.
- Preserve original line endings.
- Report loading errors.
- Release owned resources.

## Memory Ownership

CurySource owns its path and content allocations.

Initialize each source object before loading.
Destroy it after use.
Do not copy owning source objects by value.

A failed load preserves the previous source object.

## Complexity

Time: O(n + p)
Space: O(n + p)

Where n is the source size and p is the path length.

## Current Limitations

- Maximum source size: 64 MiB.
- Regular seekable files only.
- No Unicode validation.
- No source line indexing.
- No concurrent file modification guarantees.
- No compiler CLI integration yet.

## Future Improvements

- Source spans.
- Line and column mapping.
- Multiple source files.
- Diagnostic rendering.
- UTF-8 validation.