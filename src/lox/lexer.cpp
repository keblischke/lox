#include <algorithm>
#include <format>
#include <iterator>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "lox/error/reporter.hpp"
#include "lox/lexer.hpp"
#include "lox/source/cursor.hpp"
#include "lox/token/data.hpp"
#include "lox/token/keywords.hpp"

namespace lox {

lox::Lexer::Lexer(std::string_view source, lox::error::Reporter& reporter)
    : reporter_(reporter), cursor_(std::string{source}) {
}

bool lox::Lexer::run() {
    this->reset();

    while (!this->cursor_.isAtEnd()) {
        this->cursor_.markStart();
        this->scanToken_();
    }

    this->tokens_
        .emplace_back(lox::token::Kind::EndOfFile, std::string(), this->cursor_.getCurrent());

    return !this->reporter_.hadError();
}

std::span<const lox::token::Data> lox::Lexer::getTokens() const noexcept {
    return this->tokens_;
}

void lox::Lexer::reset() noexcept {
    this->cursor_.reset();
    this->tokens_.clear();
}

bool lox::Lexer::isDigit_(char character) noexcept {
    return character >= '0' && character <= '9';
}

bool lox::Lexer::isAlpha_(char character) noexcept {
    return (character >= 'A' && character <= 'Z') || (character >= 'a' && character <= 'z') ||
           (character == '_');
}

bool lox::Lexer::isAlphaNumeric_(char character) noexcept {
    return isDigit_(character) || isAlpha_(character);
}

void lox::Lexer::scanToken_() {
    char currentCharacter = this->cursor_.advance();

    switch (currentCharacter) {
    case ' ':
    case '\n':
    case '\r':
    case '\t':
        break;

    case '(':
        this->addToken_(lox::token::Kind::LeftParenthesis);
        break;
    case ')':
        this->addToken_(lox::token::Kind::RightParenthesis);
        break;
    case '{':
        this->addToken_(lox::token::Kind::LeftBrace);
        break;
    case '}':
        this->addToken_(lox::token::Kind::RightBrace);
        break;
    case ',':
        this->addToken_(lox::token::Kind::Comma);
        break;
    case '.':
        this->addToken_(lox::token::Kind::Dot);
        break;
    case '-':
        this->addToken_(lox::token::Kind::Minus);
        break;
    case '+':
        this->addToken_(lox::token::Kind::Plus);
        break;
    case ';':
        this->addToken_(lox::token::Kind::Semicolon);
        break;
    case '*':
        this->addToken_(lox::token::Kind::Star);
        break;
    case '/':
        this->scanSlash_();
        break;

    case '!':
        this->scanBang_();
        break;
    case '=':
        this->scanRelation_(lox::token::Kind::EqualEqual, lox::token::Kind::Equal);
        break;
    case '<':
        this->scanRelation_(lox::token::Kind::LessEqual, lox::token::Kind::Less);
        break;
    case '>':
        this->scanRelation_(lox::token::Kind::GreaterEqual, lox::token::Kind::Greater);
        break;

    case '"':
        this->scanString_();
        break;

    default:
        if (isDigit_(currentCharacter)) {
            this->scanNumber_();
        } else if (isAlpha_(currentCharacter)) {
            this->scanIdentifier_();
        } else {
            this->reporter_.report(
                std::format("Unexpected character '{}'.", currentCharacter),
                this->cursor_.getStart()
            );
        }
    }
}

void lox::Lexer::scanSlash_() {
    if (this->cursor_.match('/')) {
        this->skipComment_();
    } else {
        this->addToken_(lox::token::Kind::Slash);
    }
}

void lox::Lexer::scanBang_() {
    if (this->cursor_.match('=')) {
        this->addToken_(lox::token::Kind::BangEqual);
    } else {
        this->reporter_.report("Expected '=' after '!'.", this->cursor_.getStart());
    }
}

void lox::Lexer::scanRelation_(lox::token::Kind withEqual, lox::token::Kind withoutEqual) {
    this->addToken_(this->cursor_.match('=') ? withEqual : withoutEqual);
}

void lox::Lexer::scanString_() {
    while (this->cursor_.peek() != '"' && !this->cursor_.isAtEnd()) {
        this->cursor_.advance();
    }

    if (this->cursor_.isAtEnd()) {
        this->reporter_.report("Unterminated string.", this->cursor_.getStart());
        return;
    }

    this->cursor_.advance();

    this->addToken_(lox::token::Kind::String);
}

void lox::Lexer::scanNumber_() {
    while (isDigit_(this->cursor_.peek())) {
        this->cursor_.advance();
    }

    if (this->cursor_.peek() == '.' && isDigit_(this->cursor_.peekNext())) {
        this->cursor_.advance();

        while (isDigit_(this->cursor_.peek())) {
            this->cursor_.advance();
        }
    }

    this->addToken_(lox::token::Kind::Number);
}

void lox::Lexer::scanIdentifier_() {
    while (isAlphaNumeric_(this->cursor_.peek())) {
        this->cursor_.advance();
    }

    const auto lexeme = this->cursor_.getLexeme();
    const auto it =
        std::ranges::lower_bound(lox::token::keywords, lexeme, {}, &lox::token::Keyword::lexeme);
    if (it != std::end(lox::token::keywords) && it->lexeme == lexeme) {
        this->addToken_(it->kind);
    } else {
        this->addToken_(lox::token::Kind::Identifier);
    }
}

void lox::Lexer::skipComment_() {
    while (this->cursor_.peek() != '\n' && !this->cursor_.isAtEnd()) {
        this->cursor_.advance();
    }
}

void lox::Lexer::addToken_(lox::token::Kind tokenKind) {
    this->tokens_.emplace_back(tokenKind, this->cursor_.getLexeme(), this->cursor_.getStart());
}

} // namespace lox
