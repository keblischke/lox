#include <iostream>
#include <string_view>

#include "lox/interpreter.hpp"

namespace lox {

bool lox::Interpreter::run(std::string_view source) {
    this->reporter_.reset();

    std::cout << source << std::endl;

    return !this->reporter_.hadError();
}

} // namespace lox
