//! Lexical token definitions for the Lox programming language.

/// Represents a lexical token in the Lox language.
#[derive(Clone, Debug, PartialEq)]
pub struct Token {
    /// The lexical kind of the token.
    kind: TokenKind,

    /// The original source text from which the token was produced.
    lexeme: String,

    /// The one-based line number at which the token begins.
    line: usize,

    /// The one-based column number at which the token begins.
    column: usize,
}

impl Token {
    /// Creates a new token with the specified kind, lexeme, and source position.
    ///
    /// # Arguments
    ///
    /// * `kind` - The lexical kind of the token.
    /// * `lexeme` - The original source text of the token.
    /// * `line` - The one-based line number at which the token begins.
    /// * `column` - The one-based column number at which the token begins.
    ///
    /// # Returns
    ///
    /// A newly created [`Token`] containing the provided values.
    ///
    /// # Examples
    ///
    /// ```
    /// # use lox::token::{Keyword, Token, TokenKind};
    /// let token = Token::new(
    ///     TokenKind::Keyword(Keyword::Var),
    ///     String::from("var"),
    ///     12,
    ///     1,
    /// );
    /// ```
    pub fn new(kind: TokenKind, lexeme: String, line: usize, column: usize) -> Self {
        Self {
            kind,
            lexeme,
            line,
            column,
        }
    }

    /// Returns the lexical kind of the token.
    ///
    /// # Returns
    ///
    /// An immutable reference to the associated [`TokenKind`].
    ///
    /// # Examples
    ///
    /// ```
    /// # use lox::token::{Keyword, Token, TokenKind};
    /// let token = Token::new(TokenKind::Keyword(Keyword::Var), String::from("var"), 12, 1);
    ///
    /// assert_eq!(token.kind(), &TokenKind::Keyword(Keyword::Var));
    /// ```
    pub fn kind(&self) -> &TokenKind {
        &self.kind
    }

    /// Returns the original source text from which the token was produced.
    ///
    /// # Returns
    ///
    /// A borrowed string slice containing the original lexeme.
    ///
    /// # Examples
    ///
    /// ```
    /// # use lox::token::{Keyword, Token, TokenKind};
    /// let token = Token::new(TokenKind::Keyword(Keyword::Var), String::from("var"), 12, 1);
    ///
    /// assert_eq!(token.lexeme(), "var");
    /// ```
    pub fn lexeme(&self) -> &str {
        &self.lexeme
    }

    /// Returns the one-based line number at which the token begins.
    ///
    /// # Returns
    ///
    /// The one-based starting line number of the token.
    ///
    /// # Examples
    ///
    /// ```
    /// # use lox::token::{Keyword, Token, TokenKind};
    /// let token = Token::new(TokenKind::Keyword(Keyword::Var), String::from("var"), 12, 1);
    ///
    /// assert_eq!(token.line(), 12);
    /// ```
    pub fn line(&self) -> usize {
        self.line
    }

    /// Returns the one-based column number at which the token begins.
    ///
    /// # Returns
    ///
    /// The one-based starting column number of the token.
    ///
    /// # Examples
    ///
    /// ```
    /// # use lox::token::{Keyword, Token, TokenKind};
    /// let token = Token::new(TokenKind::Keyword(Keyword::Var), String::from("var"), 12, 1);
    ///
    /// assert_eq!(token.column(), 1);
    /// ```
    pub fn column(&self) -> usize {
        self.column
    }
}

/// Defines the lexical token kinds supported by the Lox language.
#[derive(Clone, Debug, PartialEq)]
pub enum TokenKind {
    /// Reserved words other than literal values.
    Keyword(Keyword),

    /// Symbolic operators.
    Operator(Operator),

    /// Delimiters and separators.
    Punctuation(Punctuation),

    /// Literal values recognized by the parser.
    Literal(Literal),

    /// A user-defined identifier.
    Identifier,

    /// Marks the end of the source input.
    Eof,
}

/// Reserved words other than literal values.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Keyword {
    /// The `and` keyword, representing logical conjunction.
    And,

    /// The `class` keyword, introducing a class declaration.
    Class,

    /// The `else` keyword, introducing an alternative branch of an `if` statement.
    Else,

    /// The `for` keyword, introducing a for loop.
    For,

    /// The `fun` keyword, introducing a function declaration.
    Fun,

    /// The `if` keyword, introducing a conditional statement.
    If,

    /// The `not` keyword, representing logical negation.
    Not,

    /// The `or` keyword, representing logical disjunction.
    Or,

    /// The `print` keyword, introducing a print statement.
    Print,

    /// The `return` keyword, returning control and an optional value from a function.
    Return,

    /// The `super` keyword, referring to the superclass.
    Super,

    /// The `this` keyword, referring to the current instance.
    This,

    /// The `var` keyword, introducing a variable declaration.
    Var,

    /// The `while` keyword, introducing a while loop.
    While,
}

/// Symbolic operators.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Operator {
    /// The inequality operator (`!=`).
    BangEqual,

    /// The assignment operator (`=`).
    Equal,

    /// The equality operator (`==`).
    EqualEqual,

    /// The greater-than operator (`>`).
    Greater,

    /// The greater-than-or-equal-to operator (`>=`).
    GreaterEqual,

    /// The less-than operator (`<`).
    Less,

    /// The less-than-or-equal-to operator (`<=`).
    LessEqual,

    /// A minus sign (`-`), representing subtraction or negation.
    Minus,

    /// A plus sign (`+`), representing addition or concatenation.
    Plus,

    /// A slash (`/`), representing division.
    Slash,

    /// An asterisk (`*`), representing multiplication.
    Star,
}

/// Delimiters and separators.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Punctuation {
    /// A comma (`,`).
    Comma,

    /// A dot (`.`).
    Dot,

    /// An opening brace (`{`).
    LeftBrace,

    /// An opening parenthesis (`(`).
    LeftParen,

    /// A closing brace (`}`).
    RightBrace,

    /// A closing parenthesis (`)`).
    RightParen,

    /// A semicolon (`;`), terminating a statement.
    Semicolon,
}

/// Literal values recognized by the parser.
#[derive(Clone, Debug, PartialEq)]
pub enum Literal {
    /// A boolean literal, representing its Boolean value.
    Bool(bool),

    /// The `nil` keyword, representing the absence of a value.
    Nil,

    /// A numeric literal containing its parsed floating-point value.
    Number(f64),

    /// A string literal containing its interpreted string value.
    String(String),
}
