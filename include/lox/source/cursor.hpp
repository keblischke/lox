#ifndef LOX_SOURCE_CURSOR_HPP
#define LOX_SOURCE_CURSOR_HPP

#include <cstddef>
#include <string>
#include <string_view>

#include "lox/source/position.hpp"

namespace lox::source {

/// @brief Reads characters from a source text while tracking its position.
/// @details Reading, matching and peeking treat LF, CR and CRLF as a single `\n`.
/// All other bytes are read individually. Lexemes and byte offsets preserve the original text.
class Cursor {
public:
    /// @brief Creates a cursor for the given source text.
    /// @param source The source text to read.
    explicit Cursor(std::string source) noexcept;

    /// @brief Copies the source text and both positions.
    /// @param other The cursor to copy.
    Cursor(const lox::source::Cursor& other) = default;

    /// @brief Replaces the source text and both positions with copies from another cursor.
    /// @param other The cursor to copy.
    /// @return A reference to this cursor.
    lox::source::Cursor& operator=(const lox::source::Cursor& other) = default;

    /// @brief Disallows move construction to keep positions valid in the original cursor.
    Cursor(lox::source::Cursor&&) = delete;

    /// @brief Disallows move assignment for the same reason as move construction.
    lox::source::Cursor& operator=(lox::source::Cursor&&) = delete;

    /// @brief Gets the start position of the current lexeme.
    /// @return A copy of the marked start position.
    lox::source::Position getStart() const noexcept;

    /// @brief Gets the current position in the source.
    /// @return A copy of the cursor's current position.
    lox::source::Position getCurrent() const noexcept;

    /// @brief Consumes and returns the next character.
    /// @return The consumed character, or `\0` at the end of the source.
    char advance() noexcept;

    /// @brief Consumes the next character if it matches the given character.
    /// @param character The character to match. Use `\n` for any line ending.
    /// @return Whether the next character matched and was consumed.
    bool match(char character) noexcept;

    /// @brief Gets the next character without consuming it.
    /// @return The next character in the source, or `\0` when the index is out of bounds.
    char peek() const noexcept;

    /// @brief Gets the character after the next one without consuming it.
    /// @return The character after the next one, or `\0` if there is none.
    char peekNext() const noexcept;

    /// @brief Looks back without moving the cursor.
    /// @return The last consumed character, or `\0` at the start of the source.
    char peekPrevious() const noexcept;

    /// @brief Marks the current position as the start of a lexeme.
    void markStart() noexcept;

    /// @brief Gets the original bytes consumed since the last mark or reset.
    /// @return A view into the source owned by this cursor.
    /// @note Advancing or resetting preserves the view. Assigning to the cursor can invalidate
    /// the view. Destroying the cursor invalidates it.
    std::string_view getLexeme() const noexcept;

    /// @brief Checks whether the cursor has reached the end of the source.
    /// @return Whether there are no more characters to read.
    bool isAtEnd() const noexcept;

    /// @brief Resets both positions to the start of the source.
    void reset() noexcept;

private:
    /// @brief The source text being read.
    std::string source_;

    /// @brief The position where the current lexeme starts.
    lox::source::Position start_ = {};

    /// @brief The current position in the source.
    lox::source::Position current_ = {};

    /// @brief Reads a character with normalized line endings.
    /// @param index The zero-based byte offset in the original source.
    /// @return The normalized character, or `\0` if the offset is out of bounds.
    char getChar_(std::size_t index) const noexcept;

    /// @brief Calculates the byte offset after one character, treating CRLF as one line ending.
    /// @param index The starting byte offset in the original source.
    /// @return The next byte offset, capped at the source length.
    std::size_t getNextIndex_(std::size_t index) const noexcept;
};

} // namespace lox::source

#endif
