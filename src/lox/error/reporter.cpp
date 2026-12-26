#include <iostream>
#include <print>
#include <string_view>

#include "lox/error/reporter.hpp"
#include "lox/source/position.hpp"

namespace lox {

bool lox::error::Reporter::hadError() const noexcept {
    return this->hadError_;
}

void lox::error::Reporter::reset() noexcept {
    this->hadError_ = false;
}

void lox::error::Reporter::report(std::string_view message, lox::source::Position position) {
    this->hadError_ = true;

    std::println(
        std::cerr,
        "Error at {}:{} -> {}",
        position.getLine(),
        position.getColumn(),
        message
    );
}

} // namespace lox
