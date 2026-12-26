#ifndef LOX_INTERPRETER_HPP
#define LOX_INTERPRETER_HPP

#include <string_view>

namespace lox {

/// @brief The Lox interpreter.
class Interpreter {
public:
    /// @brief Execute the given Lox source code.
    /// @param source The source code to interpret.
    /// @return `true` if this run completes without errors, `false` otherwise.
    bool run(std::string_view source);
};

} // namespace lox

#endif
