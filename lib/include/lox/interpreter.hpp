#ifndef LOX_INTERPRETER_HPP
#define LOX_INTERPRETER_HPP

#include <string_view>

namespace lox {

/// @brief The Lox interpreter.
class Interpreter {
public:
    bool run(std::string_view source);
};

} // namespace lox

#endif
