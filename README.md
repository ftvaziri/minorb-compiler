# Minor-B Compiler Front-End

A C++17 implementation of the front end of the Minor-B programming language. The current program demonstrates lexical analysis, parsing, AST-based syntax highlighting, and two renderers: ANSI terminal output and standalone HTML/CSS.

## Requirements

- CMake 3.20 or newer
- A C++17-compatible compiler (for example, GCC, Clang, or MSVC)

## Build

From the repository root:

```bash
cmake -S . -B build
cmake --build build
```

## Run

```bash
./build/minorb
```

On Windows, run `build\\Debug\\minorb.exe` or `build\\minorb.exe`, depending on the generator.

The current `main.cpp` runs a built-in syntax-highlighting example. It prints the ANSI-colored source and token categories to the terminal, and writes `output.html` in the process's current working directory. Open that HTML file in a browser to view the highlighted example.

> **Current interface limitation:** the executable does not yet accept a source-file path or command-line options. The example source is currently embedded in `main.cpp`.

## Tests

Configure and build as above, then run:

```bash
ctest --test-dir build --output-on-failure
```

The current automated smoke test runs the executable in an isolated output directory and checks that it exits successfully and generates an HTML document containing the expected syntax-highlighting structure and categories. It is an execution/output smoke test, not yet a comprehensive unit or language-conformance test suite.

## Project structure

```text
.
├── docs/
│   ├── grammar.md          # Minor-B grammar and parser-design notes
│   └── lexical_spec.md     # Token definitions and lexical rules
├── src/
│   ├── highlighter/        # AST-aware highlighting and ANSI/HTML renderers
│   ├── lexer/              # Tokens, diagnostics, and lexical analysis
│   └── parser/             # AST nodes, recursive-descent parser, AST printer
├── tests/                  # Automated smoke test
├── CMakeLists.txt
└── main.cpp                # Built-in demonstration entry point
```

## Documentation

- [Grammar and parser design](docs/grammar.md)
- [Lexical specification](docs/lexical_spec.md)

## Scope

This repository contains the compiler front-end components implemented for the project phase. Semantic analysis, symbol-table/type-checking functionality, and broader program-analysis features should not be assumed to be implemented unless they are explicitly present in the source code.
