#ifndef LOX_INTERPRETER_HPP
#define LOX_INTERPRETER_HPP

#include <string_view>

#include "lox/error/reporter.hpp"

namespace lox {

/// @brief The Lox interpreter.
class Interpreter {
public:
    /// @brief Execute the given Lox source code.
    /// @param source The source code to interpret.
    /// @return `true` if this run completes without errors, `false` otherwise.
    bool run(std::string_view source);

private:
    /// @brief Reports errors and tracks whether any occurred during the current run.
    lox::error::Reporter reporter_ = {};
};

} // namespace lox

#endif
