#ifndef LOX_TOKEN_KIND_HPP
#define LOX_TOKEN_KIND_HPP

namespace lox::token {

/// @brief The kind of a token.
enum class Kind {
    And,
    BangEqual,
    Class,
    Comma,
    Dot,
    Else,
    EndOfFile,
    Equal,
    EqualEqual,
    False,
    For,
    Fun,
    Greater,
    GreaterEqual,
    Identifier,
    If,
    LeftBrace,
    LeftParenthesis,
    Less,
    LessEqual,
    Minus,
    Nil,
    Not,
    Number,
    Or,
    Plus,
    Print,
    Return,
    RightBrace,
    RightParenthesis,
    Semicolon,
    Slash,
    Star,
    String,
    Super,
    This,
    True,
    Var,
    While,
};
} // namespace lox::token

#endif
