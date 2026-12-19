# Lox

This is an unofficial Rust implementation of the Lox programming language from
Robert Nystrom’s [*Crafting Interpreters*](https://craftinginterpreters.com/).
The project explores how to build an interpreter in Rust and how to extend
the original language.

## References

- [Crafting Interpreters](https://craftinginterpreters.com/)
- [Original source code](https://github.com/munificent/craftinginterpreters)

## Getting Started

Install [Rust and Cargo](https://www.rust-lang.org/tools/install) with
support for the Rust 2024 edition. From the repository root, run

```sh
cargo run
```

Cargo builds the debug executable and runs it.

### Cargo Commands

| Command                 | Description                                          |
| ----------------------- | ---------------------------------------------------- |
| `cargo check`           | Check the code without building an executable.       |
| `cargo build`           | Build the debug executable in `target/debug/`.       |
| `cargo run`             | Build and run the debug executable.                  |
| `cargo build --release` | Build the optimized executable in `target/release/`. |
| `cargo run --release`   | Build and run the optimized executable.              |
| `cargo clean`           | Remove generated build artifacts.                    |
