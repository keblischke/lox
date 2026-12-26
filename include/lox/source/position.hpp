#ifndef LOX_SOURCE_POSITION_HPP
#define LOX_SOURCE_POSITION_HPP

#include <cstddef>
#include <string>

namespace lox::source {

/// @brief Tracks a zero-based byte offset and a one-based line and column.
class Position {
public:
    /// @brief Creates a position at the start of the source.
    Position() noexcept = default;

    /// @brief Gets the byte offset.
    /// @return The current byte offset.
    std::size_t getIndex() const noexcept;

    /// @brief Gets the line number.
    /// @return The current line number.
    std::size_t getLine() const noexcept;

    /// @brief Gets the column number.
    /// @return The current column number.
    std::size_t getColumn() const noexcept;

    /// @brief Advances the byte offset and moves to the next column.
    /// @param byteSize The number of bytes consumed.
    void advanceColumn(std::size_t byteSize) noexcept;

    /// @brief Advances the byte offset, moves to the next line and resets the column to one.
    /// @param byteSize The number of bytes consumed by the line ending.
    void advanceLine(std::size_t byteSize) noexcept;

    /// @brief Gets a string representation of this position.
    /// @return The position represented as a string.
    std::string toString() const;

    /// @brief Writes this position to an output stream.
    /// @param os The output stream to write to.
    /// @return A reference to the output stream.
    std::ostream& operator<<(std::ostream& os) const;

private:
    /// @brief The current byte offset.
    std::size_t index_ = 0;

    /// @brief The current line number.
    std::size_t line_ = 1;

    /// @brief The current column number.
    std::size_t column_ = 1;
};

} // namespace lox::source

#endif
