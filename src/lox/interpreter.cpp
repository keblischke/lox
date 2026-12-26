#include <iostream>
#include <string_view>

#include "lox/interpreter.hpp"
#include "lox/lexer.hpp"

namespace lox {

bool lox::Interpreter::run(std::string_view source) {
    this->reporter_.reset();

    lox::Lexer lexer{source, this->reporter_};
    if (!lexer.run()) {
        return false;
    }

    for (const auto& token : lexer.getTokens()) {
        std::cout << token.toString() << '\n';
    }

    return !this->reporter_.hadError();
}

} // namespace lox
