# Lox

An unofficial C++ implementation of the Lox programming language, based on
[*Crafting Interpreters*](https://craftinginterpreters.com/) by Robert Nystrom.

## About

This project serves as a hands-on exploration of programming language design
and implementation. Its goal is to implement the Lox language while
exploring alternative implementation approaches and extending the language
beyond its original specification.

## References

- [Crafting Interpreters](https://craftinginterpreters.com/)
- [Original source code](https://github.com/munificent/craftinginterpreters)

## Implementation Differences

This implementation differs from the reference implementation in the
following ways:

- It uses the `not` keyword instead of the `!` operator for boolean negation.
- It reports column positions in error messages.

## Usage

### Requirements

- Clang (`clang++`) with support for `-std=c++26`
- GNU Make and a POSIX shell with `find`, `mkdir`, and `rm`
- LLVM libc++ with `std::expected` support

| Platform | Build environment                                                |
| -------- | ---------------------------------------------------------------- |
| Linux    | Install LLD and the Clang sanitizer runtimes alongside LLVM.     |
| BSD      | Use GNU Make (`gmake`) for all commands below.                   |
| macOS    | Install Xcode Command Line Tools and add LLVM's `bin` to `PATH`. |
| Windows  | Use MSYS `make` and CLANG64 LLVM in the MSYS2 CLANG64 shell.     |

### Build and Run

| Command                 | Description                                    |
| ----------------------- | ---------------------------------------------- |
| `make` or `make build`  | Build the debug executable without running it. |
| `make run`              | Build and run in debug mode.                   |
| `make release`          | Build an optimized release executable.         |
| `make run MODE=release` | Build and run in release mode.                 |
| `make clean`            | Remove all generated build files.              |

The executable is `build/<mode>/bin/lox` (`lox.exe` on Windows).
Object and dependency files mirror the layout of `src/` under
`build/<mode>/obj/`.

The following build modes are available and can be passed via `MODE`:

- **Debug** builds include debug symbols. Linux and macOS also enable
  AddressSanitizer and UndefinedBehaviorSanitizer by default.
- **Release** builds use `-O3` and remove unused code. Linux, macOS,
  and Windows also enable link-time optimization by default.

Use `make SANITIZERS=` to disable sanitizers or `make release LTO=`
to disable link-time optimization. Run `make clean` before changing
these settings or switching toolchains.

```sh
make MODE=debug
```

Command-line arguments can be passed to the executable using `ARGS`:

```sh
make run ARGS="path/to/script.lox"
```

### Running Lox

Lox supports two execution modes: interactive mode (REPL) and script mode.

Run the executable without arguments to start the interactive
Read-Eval-Print Loop (REPL):

```sh
./build/release/bin/lox
```

Pass the path to a Lox script as a command-line argument:

```sh
./build/release/bin/lox path/to/script.lox
```

Replace `build/release/bin/lox` with `build/debug/bin/lox` to run the
debug executable.

## Architecture

The Makefile compiles all C++ sources under `src/` and links the
resulting object files into a single executable.

- `src/main.cpp` is the entry point.
- `include/lox/` contains the project headers. Include them relative
  to `include/`, as in `#include "lox/interpreter.hpp"`.
- `src/lox/` mirrors the header layout. The `cli/` subdirectory in
  each tree contains the file handling and REPL code in `lox::cli`.

## Style

The project aims to follow object-oriented programming (OOP) and Clean Code
principles. When trade-offs arise, prioritize readability and maintainability
over runtime performance and speed of implementation.

The project's [`.clang-format`](.clang-format) defines the following
formatting rules for C++ code:

- Keep opening braces on the same line as the declaration or control
  statement, as in `class Token {` and `if (done) {`.
- Always put a line break after the opening brace of a function
  definition, even for empty functions and inline methods.
- Put a space before the opening parenthesis in control statements
  such as `if (done)`, but omit it in function declarations and calls
  such as `run(source)`.
- Leave the contents of namespaces at the surrounding indentation level.
- Align `case` and `default` labels with the enclosing `switch` and indent
  the statements under each label.
- Limit lines to 99 columns and indent each level with four spaces.
- Place pointer and reference symbols next to the type, as in `int* ptr`
  and `const std::string& name`.
- Group `<...>` includes before `"..."` includes, with a blank line
  between the groups. Sort includes within each group using
  case-sensitive ordering.
- When a parameter list, argument list, or braced initializer spans
  multiple lines, break after the opening delimiter, put each item on
  its own line, and place the closing delimiter on a separate line.
- Add a trailing comma after the last enumerator in each `enum` or
  `enum class`.

The following conventions apply beyond what `clang-format` enforces.

- Use `///` Doxygen comments for every declaration except local
  variables and local functions. Start with `@brief` and summarize the
  purpose in one line whenever possible. For functions and methods,
  document each parameter with `@param` and any return value with
  `@return`. Describe observable behavior and details the signature
  leaves open, such as whether line numbers start at zero or one.
- Use `snake_case` for file names, as in `token_type.hpp`.
- Use `camelCase` for variables and parameters, as in `sourcePath`.
- Append `_` to private member names, as in `currentToken_`.
- Fully qualify names with their namespaces, even inside the same
  namespace. For example, use `lox::error::Kind` inside `namespace lox`.
- Use `this->` to access non-static members of the current object, as
  in `this->currentToken_` and `this->run(source)`.
