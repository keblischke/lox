#include <assert.h>
#include <cstddef>
#include <optional>
#include <span>

#include "lox/token/cursor.hpp"
#include "lox/token/data.hpp"
#include "lox/token/kind.hpp"

namespace lox::token {

lox::token::Cursor::Cursor(std::span<const lox::token::Data> tokens) noexcept : tokens_(tokens) {
    assert(!tokens.empty());
    assert(tokens.back().getKind() == lox::token::Kind::EndOfFile);
}

std::size_t lox::token::Cursor::getCurrent() const noexcept {
    return this->index_;
}

const lox::token::Data& lox::token::Cursor::advance() noexcept {
    const auto& token = this->peek();

    if (!this->isAtEnd()) {
        this->index_++;
    }

    return token;
}

bool lox::token::Cursor::check(lox::token::Kind tokenKind) const noexcept {
    return this->peek().getKind() == tokenKind;
}

const lox::token::Data& lox::token::Cursor::peek() const noexcept {
    return this->tokens_[this->index_];
}

const lox::token::Data& lox::token::Cursor::peekNext() const noexcept {
    if (!this->isAtEnd()) {
        return this->tokens_[this->index_ + 1];
    }

    return this->tokens_[this->index_];
}

std::optional<const lox::token::Data&> lox::token::Cursor::peekPrevious() const noexcept {
    if (this->index_ != 0) {
        return this->tokens_[this->index_ - 1];
    } else {
        return {};
    }
}

std::optional<const lox::token::Data&>
lox::token::Cursor::consumeIf(lox::token::Kind tokenKind) noexcept {
    if (this->check(tokenKind)) {
        return this->advance();
    } else {
        return {};
    }
}

bool lox::token::Cursor::isAtEnd() const noexcept {
    return this->peek().getKind() == lox::token::Kind::EndOfFile;
}

void lox::token::Cursor::reset() noexcept {
    this->index_ = 0;
}

} // namespace lox::token
