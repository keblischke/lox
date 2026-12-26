#include <cstddef>
#include <iostream>
#include <string_view>

#include "lox/error/reporter.hpp"

namespace lox {

bool lox::error::Reporter::hadError() const noexcept {
    return this->hadError_;
}

void lox::error::Reporter::reset() noexcept {
    this->hadError_ = false;
}

void lox::error::Reporter::report(std::string_view message, std::size_t line, std::size_t column) {
    this->hadError_ = true;

    std::println(std::cerr, "Error at {}:{} -> {}", line, column, message);
}

} // namespace lox
