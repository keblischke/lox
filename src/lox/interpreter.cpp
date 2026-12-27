#include <iostream>
#include <string_view>

#include "lox/ast/expression/visitor/printer.hpp"
#include "lox/interpreter.hpp"
#include "lox/lexer.hpp"
#include "lox/parser.hpp"

namespace lox {

bool lox::Interpreter::run(std::string_view source) {
    this->reporter_.reset();

    lox::Lexer lexer{source, this->reporter_};
    if (!lexer.run()) {
        return false;
    }

    const auto tokens = lexer.getTokens();
    if (tokens.size() == 1) {
        return true;
    }

    lox::Parser parser{tokens, this->reporter_};
    auto expression = parser.run();
    if (expression == nullptr) {
        return false;
    }

    lox::ast::expression::visitor::Printer printer{};
    std::cout << printer.print(*expression) << std::endl;

    return true;
}

} // namespace lox
