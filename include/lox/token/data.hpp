#ifndef LOX_TOKEN_DATA_HPP
#define LOX_TOKEN_DATA_HPP

#include <string>
#include <string_view>

#include "lox/source/position.hpp"
#include "lox/token/kind.hpp"

namespace lox::token {

/// @brief The data associated with a token.
class Data {
public:
    /// @brief Creates token data with the given kind, lexeme, and source position.
    /// @param kind The kind of the token.
    /// @param lexeme The token's text, which is copied into this object.
    /// @param line The token's file position, stored as given.
    Data(lox::token::Kind kind, std::string_view lexeme, lox::source::Position position);

    /// @brief Gets the kind of the token.
    /// @return The token's kind.
    lox::token::Kind getKind() const noexcept;

    /// @brief Gets the text of the token.
    /// @return A view of the token's lexeme.
    std::string_view getLexeme() const noexcept;

    /// @brief Gets the file position of the token.
    /// @return The position supplied when this object was created.
    lox::source::Position getPosition() const noexcept;

    /// @brief Gets a string representation of this token.
    /// @return The token represented as a string.
    std::string toString() const;

    /// @brief Writes this token to an output stream.
    /// @param os The output stream to write to.
    /// @return A reference to the output stream.
    std::ostream& lox::token::Data::operator<<(std::ostream& os) const;

private:
    /// @brief The kind of this token.
    lox::token::Kind kind_;

    /// @brief The text of this token.
    std::string lexeme_;

    /// @brief The file position of this token.
    lox::source::Position position_;
};

} // namespace lox::token

#endif
