#include <cstddef>
#include <string>
#include <string_view>

#include "lox/token/data.hpp"
#include "lox/token/kind.hpp"

namespace lox::token {

lox::token::Data::Data(
    lox::token::Kind kind,
    std::string_view lexeme,
    std::size_t line,
    std::size_t column
)
    : kind_(kind), lexeme_(lexeme), line_(line), column_(column) {
}

lox::token::Kind lox::token::Data::getKind() const noexcept {
    return this->kind_;
}

std::string_view lox::token::Data::getLexeme() const noexcept {
    return this->lexeme_;
}

std::size_t lox::token::Data::getLine() const noexcept {
    return this->line_;
}

std::size_t lox::token::Data::getColumn() const noexcept {
    return this->column_;
}

} // namespace lox::token
