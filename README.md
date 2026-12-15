# Minor-B Compiler Front-End

A C++17 implementation of the front end of the Minor-B programming language. The program performs lexical analysis, parsing, AST-based syntax highlighting, and renders the result as ANSI terminal output and standalone HTML/CSS.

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
./build/minorb                          # highlight the built-in example
./build/minorb program.minorb           # highlight a source file
./build/minorb program.minorb --html out.html --tokens --ast
```

On Windows, run `build\Debug\minorb.exe` or `build\minorb.exe`, depending on the generator.

With no source file, the program highlights a built-in example. In every case it prints the ANSI-colored source to the terminal and writes an HTML file (default: `output.html` in the current working directory). Open that HTML file in a browser to view the highlighted code.

### Options

| Option | Description |
|--------|-------------|
| `--html <path>` | Write the HTML output to `<path>` (default: `output.html`) |
| `--no-ansi` | Do not print the ANSI-colored source to stdout |
| `--tokens` | Print every token with its highlight category |
| `--ast` | Print the AST |
| `-h`, `--help` | Show usage |

Lexical and syntax errors are printed to stderr as `file:line:col: message`. Highlighted output is still produced when errors exist.

### Exit codes

| Code | Meaning |
|------|---------|
| `0` | Success, no errors |
| `1` | Lexical or syntax errors were found |
| `2` | The input file could not be read |
| `3` | The HTML file could not be written |
| `4` | Invalid command line |

## Tests

Configure and build as above, then run:

```bash
ctest --test-dir build --output-on-failure
```

The current automated smoke test runs the executable (with no arguments, so it uses the built-in example) in an isolated output directory and checks that it exits successfully and generates an HTML document containing the expected syntax-highlighting structure and categories. It is an execution/output smoke test, not yet a comprehensive unit or language-conformance test suite. Reading a source file from the command line is not yet covered by an automated test.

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
└── main.cpp                # Command-line entry point
```

## Documentation

- [Grammar and parser design](docs/grammar.md)
- [Lexical specification](docs/lexical_spec.md)

## Scope

This repository contains the compiler front-end components implemented for the project phase. Semantic analysis, symbol-table/type-checking functionality, and broader program-analysis features should not be assumed to be implemented unless they are explicitly present in the source code.