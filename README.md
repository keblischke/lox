# Lox

An unofficial Rust implementation of the Lox programming language, based on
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

- UTF-8 encoding is supported for text files ans strings.
- The lexer recognizes `not` for boolean negation and rejects a standalone `!`.
- The error reporter also reports column positions in error messages.

## Usage

Install a [Rust toolchain](https://www.rust-lang.org/tools/install) with
Cargo and support for Rust 2024 (Rust 1.101 or newer).

| Cargo command           | Description                       |
| ----------------------- | --------------------------------- |
| `cargo build`           | Build the library and executable. |
| `cargo run`             | Build and run in debug mode.      |
| `cargo build --release` | Build both in release mode.       |
| `cargo run --release`   | Build and run in release mode.    |
| `cargo check`           | Check the code without linking.   |
| `cargo test`            | Run the tests.                    |
| `cargo clean`           | Remove Cargo build artifacts.     |

Use `cargo build --release --lib` to build the Rust library
(`target/release/liblox.rlib`) or `cargo build --release --bin lox` to build
the executable (`target/release/lox`, or `lox.exe` on Windows).

## Grammar

The grammar is described using Extended Backus–Naur Form (EBNF), a formal
notation used to define the structure and syntax of programming languages.
Each rule describes how individual characters, tokens, or other grammar
rules can be combined.

The following notation is used:

| Notation  | Description                            |
| --------- | -------------------------------------- |
| `=`       | Defines a rule.                        |
| `;`       | Terminates a rule.                     |
| `"..."`   | Represents literal text.               |
| `'...'`   | Represents literal text.               |
| `,`       | Combines elements in sequence.         |
| `\|`      | Separates alternative elements.        |
| `( ... )` | Groups elements together.              |
| `[ ... ]` | Represents an optional element.        |
| `{ ... }` | Represents zero or more repetitions.   |
| `-`       | Excludes elements from a rule.         |
| `? ... ?` | Describes a special sequence in words. |

For example, the following rule describes a sequence of one or more digits
with an optional fractional part:

```ebnf
number = digit, { digit }, [ ".", digit, { digit } ] ;
```

### Lexical Grammar

The lexical grammar defines how individual characters are combined into
tokens, such as numbers, strings, identifiers, keywords, and operators.
Whitespace and line comments are ignored between tokens.

```ebnf
LEFT_PAREN  = "(" ;
RIGHT_PAREN = ")" ;
LEFT_BRACE  = "{" ;
RIGHT_BRACE = "}" ;
COMMA       = "," ;
DOT         = "." ;
MINUS       = "-" ;
PLUS        = "+" ;
SEMICOLON   = ";" ;
SLASH       = "/" ;
STAR        = "*" ;

BANG_EQUAL    = "!=" ;
EQUAL         = "=" ;
EQUAL_EQUAL   = "==" ;
GREATER       = ">" ;
GREATER_EQUAL = ">=" ;
LESS          = "<" ;
LESS_EQUAL    = "<=" ;

NUMBER     = digit, { digit }, [ ".", digit, { digit } ] ;
STRING     = '"', { character - '"' }, '"' ;
IDENTIFIER = ( ( letter | "_" ), { letter | "_" | digit } ) - keyword ;

AND    = "and" ;
CLASS  = "class" ;
ELSE   = "else" ;
FALSE  = "false" ;
FUN    = "fun" ;
FOR    = "for" ;
IF     = "if" ;
NIL    = "nil" ;
NOT    = "not" ;
OR     = "or" ;
PRINT  = "print" ;
RETURN = "return" ;
SUPER  = "super" ;
THIS   = "this" ;
TRUE   = "true" ;
VAR    = "var" ;
WHILE  = "while" ;

END_OF_FILE = ? end of input ? ;

digit      = "0" | "1" | "2" | "3" | "4" | "5" | "6" | "7" | "8" | "9" ;
character  = ? any UTF-8 character ? ;
letter     = ? UTF-8 character in the range A-Z or a-z ? ;
keyword    = AND | CLASS | ELSE | FALSE | FUN | FOR | IF | NIL | NOT | OR |
             PRINT | RETURN | SUPER | THIS | TRUE | VAR | WHILE ;
whitespace = " " | "\n" | "\r" | "\t" ;
comment    = "//", { character - ( "\n" | "\r" | ( "\r", "\n" ) ) } ;
```

### Syntactic Grammar

The syntactic grammar defines how tokens are combined into valid language
constructs, such as expressions, statements, and declarations. It describes
the structural rules that Lox programs must follow.

```ebnf
expression = equality ;
equality   = comparison, { ( EQUAL_EQUAL | BANG_EQUAL ), comparison } ;
comparison = term, { ( LESS | LESS_EQUAL | GREATER | GREATER_EQUAL ), term } ;
term       = factor, { ( MINUS | PLUS ), factor } ;
factor     = unary, { ( SLASH | STAR ), unary } ;
unary      = ( NOT | MINUS ), unary | primary ;
primary    = ( literal | grouping ) ;
literal    = NUMBER | STRING | TRUE | FALSE | NIL ;
grouping   = LEFT_PAREN, expression, RIGHT_PAREN ;
```
