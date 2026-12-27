#ifndef LOX_PARSER_HPP
#define LOX_PARSER_HPP

#include <memory>
#include <span>

#include "lox/ast/expression/node.hpp"
#include "lox/error/reporter.hpp"
#include "lox/token/cursor.hpp"
#include "lox/token/data.hpp"

namespace lox {

/// @brief Builds a Lox expression tree from tokens using recursive descent.
class Parser {
public:
    /// @brief Owns the root of an immutable expression tree.
    using Expression = std::unique_ptr<const lox::ast::expression::Node>;

    /// @brief Creates a parser for the given token sequence.
    /// @param tokens The tokens to parse, ending with an `EndOfFile` token.
    /// @param reporter The error reporter for syntax errors.
    /// @pre The tokens must remain alive and unchanged while the parser uses them.
    /// @pre The reporter must outlive the parser.
    explicit Parser(
        std::span<const lox::token::Data> tokens,
        lox::error::Reporter& reporter
    ) noexcept;

    /// @brief Parses one expression followed by the end of the input.
    /// @details Reports the first syntax error and stops parsing.
    /// @return The expression tree, or `nullptr` on failure.
    Expression run();

private:
    /// @brief Reports syntax errors and tracks whether any have occurred.
    lox::error::Reporter& reporter_;

    /// @brief Tracks the next token to parse.
    lox::token::Cursor cursor_;

    /// @brief Parses an expression without requiring the end of the token sequence.
    /// @return The expression tree, or `nullptr` on failure.
    Expression parseExpression_();

    /// @brief Parses comparisons joined by `==` or `!=`.
    /// @return The left-associative expression tree, or `nullptr` on failure.
    Expression parseEquality_();

    /// @brief Parses terms joined by `<`, `<=`, `>`, or `>=`.
    /// @return The left-associative expression tree, or `nullptr` on failure.
    Expression parseComparison_();

    /// @brief Parses factors joined by `+` or `-`.
    /// @return The left-associative expression tree, or `nullptr` on failure.
    Expression parseTerm_();

    /// @brief Parses unary expressions joined by `*` or `/`.
    /// @return The left-associative expression tree, or `nullptr` on failure.
    Expression parseFactor_();

    /// @brief Parses a primary expression preceded by zero or more prefix operators.
    /// @return The tree with the rightmost prefix applied first, or `nullptr` on failure.
    Expression parseUnary_();

    /// @brief Parses a literal or a parenthesized expression.
    /// @return The literal or grouping node, or `nullptr` on failure.
    Expression parsePrimary_();

    /// @brief Advances to a statement boundary to recover from a syntax error.
    /// @details Stops after a semicolon or before a token that can begin a statement.
    void synchronize_();
};

} // namespace lox

#endif
