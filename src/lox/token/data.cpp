#include <cstddef>
#include <string>
#include <string_view>

#include "lox/source/position.hpp"
#include "lox/token/data.hpp"
#include "lox/token/kind.hpp"

namespace lox::token {

lox::token::Data::Data(
    lox::token::Kind kind,
    std::string_view lexeme,
    lox::source::Position position
)
    : kind_(kind), lexeme_(lexeme), position_(position) {
}

lox::token::Kind lox::token::Data::getKind() const noexcept {
    return this->kind_;
}

std::string_view lox::token::Data::getLexeme() const noexcept {
    return this->lexeme_;
}

lox::source::Position lox::token::Data::getPosition() const noexcept {
    return this->position_;
}

} // namespace lox::token
