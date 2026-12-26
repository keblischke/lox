#include <iostream>
#include <string_view>

#include "lox/interpreter.hpp"

namespace lox {

bool lox::Interpreter::run(std::string_view source) {
    std::cout << source << std::endl;
    return true;
}

} // namespace lox
