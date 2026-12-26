#ifndef LOX_ERROR_REPORTER_HPP
#define LOX_ERROR_REPORTER_HPP

#include <cstddef>
#include <string_view>

namespace lox::error {

/// @brief Reports Lox errors and tracks whether any errors have occurred.
class Reporter {
public:
    /// @brief Check whether any errors have been reported.
    /// @return `true` if an error has been reported since construction or the last reset.
    bool hadError() const noexcept;

    /// @brief Clear the current error state.
    void reset() noexcept;

    /// @brief Report an error to standard error and update the error state.
    /// @param message The error message.
    /// @param line The line number where the error occurred.
    /// @param column The column number where the error occurred.
    void report(std::string_view message, std::size_t line, std::size_t column);

private:
    /// @brief Whether an error has been reported since the last reset.
    bool hadError_ = false;
};

} // namespace lox::error

#endif
