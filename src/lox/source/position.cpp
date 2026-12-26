#include <cstddef>
#include <format>
#include <string>

#include "lox/source/position.hpp"

namespace lox::source {

std::size_t lox::source::Position::getIndex() const noexcept {
    return this->index_;
}

std::size_t lox::source::Position::getLine() const noexcept {
    return this->line_;
}

std::size_t lox::source::Position::getColumn() const noexcept {
    return this->column_;
}

void lox::source::Position::advanceColumn(std::size_t byteSize) noexcept {
    this->index_ += byteSize;
    this->column_++;
}

void lox::source::Position::advanceLine(std::size_t byteSize) noexcept {
    this->index_ += byteSize;
    this->line_++;
    this->column_ = 1;
}

std::string lox::source::Position::toString() const {
    return std::format(
        "{{ index: {}, line: {}, column: {} }}",
        this->index_,
        this->line_,
        this->column_
    );
}

std::ostream& lox::source::Position::operator<<(std::ostream& os) const {
    return os << this->toString();
}

} // namespace lox::source
