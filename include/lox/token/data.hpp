#ifndef LOX_TOKEN_DATA_HPP
#define LOX_TOKEN_DATA_HPP

#include <cstddef>
#include <string>
#include <string_view>

#include "lox/token/kind.hpp"

namespace lox::token {

/// @brief The data associated with a token.
class Data {
public:
    /// @brief Creates token data with the given kind, lexeme, and source position.
    /// @param kind The kind of the token.
    /// @param lexeme The token's text, which is copied into this object.
    /// @param line The token's line number, stored as given.
    /// @param column The token's column number, stored as given.
    Data(lox::token::Kind kind, std::string_view lexeme, std::size_t line, std::size_t column);

    /// @brief Gets the kind of the token.
    /// @return The token's kind.
    lox::token::Kind getKind() const noexcept;

    /// @brief Gets the text of the token.
    /// @return A view of the token's lexeme.
    std::string_view getLexeme() const noexcept;

    /// @brief Gets the line number of the token.
    /// @return The line number supplied when this object was created.
    std::size_t getLine() const noexcept;

    /// @brief Gets the column number of the token.
    /// @return The column number supplied when this object was created.
    std::size_t getColumn() const noexcept;

private:
    /// @brief The kind of this token.
    lox::token::Kind kind_;

    /// @brief The text of this token.
    std::string lexeme_;

    /// @brief The line number of this token.
    std::size_t line_;

    /// @brief The column number of this token.
    std::size_t column_;
};

} // namespace lox::token

#endif
