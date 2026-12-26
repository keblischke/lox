#include <cstddef>
#include <string>
#include <string_view>
#include <utility>

#include "lox/source/cursor.hpp"
#include "lox/source/position.hpp"

namespace lox::source {

lox::source::Cursor::Cursor(std::string source) noexcept : source_(std::move(source)) {
}

lox::source::Position lox::source::Cursor::getStart() const noexcept {
    return this->start_;
}

lox::source::Position lox::source::Cursor::getCurrent() const noexcept {
    return this->current_;
}

char lox::source::Cursor::advance() noexcept {
    if (this->isAtEnd()) {
        return '\0';
    }

    const std::size_t index = this->current_.getIndex();
    const char character = this->getChar_(index);
    const std::size_t byteSize = this->getNextIndex_(index) - index;

    if (character == '\n') {
        this->current_.advanceLine(byteSize);
    } else {
        this->current_.advanceColumn(byteSize);
    }

    return character;
}

bool lox::source::Cursor::match(char character) noexcept {
    if (!this->isAtEnd() && this->peek() == character) {
        this->advance();
        return true;
    }

    return false;
}

char lox::source::Cursor::peek() const noexcept {
    return this->getChar_(this->current_.getIndex());
}

char lox::source::Cursor::peekNext() const noexcept {
    return this->getChar_(this->getNextIndex_(this->current_.getIndex()));
}

char lox::source::Cursor::peekPrevious() const noexcept {
    const std::size_t index = this->current_.getIndex();
    return index == 0 ? '\0' : this->getChar_(index - 1);
}

void lox::source::Cursor::markStart() noexcept {
    this->start_ = this->current_;
}

std::string_view lox::source::Cursor::getLexeme() const noexcept {
    const std::size_t start = this->start_.getIndex();
    const std::size_t length = this->current_.getIndex() - start;

    return std::string_view{this->source_}.substr(start, length);
}

bool lox::source::Cursor::isAtEnd() const noexcept {
    return this->current_.getIndex() >= this->source_.length();
}

void lox::source::Cursor::reset() noexcept {
    this->start_ = {};
    this->current_ = {};
}

char lox::source::Cursor::getChar_(std::size_t index) const noexcept {
    if (index >= this->source_.length()) {
        return '\0';
    }

    const char character = this->source_[index];
    return character == '\r' ? '\n' : character;
}

std::size_t lox::source::Cursor::getNextIndex_(std::size_t index) const noexcept {
    if (index >= this->source_.size()) {
        return this->source_.size();
    }

    const bool isCrLf = this->source_[index] == '\r' && index + 1 < this->source_.size() &&
                        this->source_[index + 1] == '\n';
    return index + (isCrLf ? 2 : 1);
}

} // namespace lox::source
