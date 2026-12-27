#ifndef LOX_TOKEN_CURSOR_HPP
#define LOX_TOKEN_CURSOR_HPP

#include <concepts>
#include <cstddef>
#include <optional>
#include <span>

#include "lox/token/data.hpp"
#include "lox/token/kind.hpp"

namespace lox::token {

/// @brief Reads tokens from a non-owning view of a token sequence.
/// @details Copies share the same tokens but track their positions independently.
/// @note The tokens must remain alive and unchanged while any cursor or returned reference
/// is in use.
class Cursor {
public:
    /// @brief Creates a cursor for the given token sequence.
    /// @param tokens The tokens to read, ending with an `EndOfFile` token.
    explicit Cursor(std::span<const lox::token::Data> tokens) noexcept;

    /// @brief Gets the index of the next token to read.
    /// @return The zero-based index of the next token.
    std::size_t getCurrent() const noexcept;

    /// @brief Consumes and returns the next token.
    /// @return The consumed token, or `EndOfFile` without advancing at the end of the input.
    const lox::token::Data& advance() noexcept;

    /// @brief Consumes the next token if it matches one of the given token kinds.
    /// @param tokenKinds The token kinds to match.
    /// @return Whether a token was consumed. The `EndOfFile` token is never consumed.
    template <std::same_as<lox::token::Kind>... TokenKinds>
    bool match(TokenKinds... tokenKinds) noexcept;

    /// @brief Checks whether the next token has the given kind without consuming it.
    /// @param tokenKind The token kind to check.
    /// @return Whether the next token has the given kind, including `EndOfFile`.
    bool check(lox::token::Kind tokenKind) const noexcept;

    /// @brief Gets the next token without consuming it.
    /// @return The next token, or `EndOfFile` at the end of the input.
    const lox::token::Data& peek() const noexcept;

    /// @brief Gets the token after the next one without consuming it.
    /// @return The following token, or `EndOfFile` if the cursor is already at the end.
    const lox::token::Data& peekNext() const noexcept;

    /// @brief Gets the last consumed token without moving the cursor.
    /// @return The last consumed token, or an empty value if no token has been consumed.
    std::optional<const lox::token::Data&> peekPrevious() const noexcept;

    /// @brief Consumes the next token if it has the given kind.
    /// @param tokenKind The token kind to match.
    /// @return The matching token, or an empty value if it does not match. `EndOfFile` is
    /// returned without advancing the cursor.
    std::optional<const lox::token::Data&> consumeIf(lox::token::Kind tokenKind) noexcept;

    /// @brief Checks whether the next token is the `EndOfFile` token.
    /// @return Whether the cursor has reached the end of the input.
    bool isAtEnd() const noexcept;

    /// @brief Resets the next-token index to zero.
    void reset() noexcept;

private:
    /// @brief The token sequence being read.
    std::span<const lox::token::Data> tokens_;

    /// @brief The zero-based index of the next token to read.
    std::size_t index_ = 0;
};

template <std::same_as<lox::token::Kind>... TokenKinds>
bool lox::token::Cursor::match(TokenKinds... tokenKinds) noexcept {
    if (!this->isAtEnd() && (this->check(tokenKinds) || ...)) {
        this->advance();
        return true;
    }

    return false;
}

} // namespace lox::token

#endif
