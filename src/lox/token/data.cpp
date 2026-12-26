#include <format>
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

std::string lox::token::Data::toString() const {
    std::string tokenKindString;
    switch (this->kind_) {
    case lox::token::Kind::And:
        tokenKindString = "AND";
        break;
    case lox::token::Kind::BangEqual:
        tokenKindString = "BANG_EQUAL";
        break;
    case lox::token::Kind::Class:
        tokenKindString = "CLASS";
        break;
    case lox::token::Kind::Comma:
        tokenKindString = "COMMA";
        break;
    case lox::token::Kind::Dot:
        tokenKindString = "DOT";
        break;
    case lox::token::Kind::Else:
        tokenKindString = "ELSE";
        break;
    case lox::token::Kind::EndOfFile:
        tokenKindString = "EOF";
        break;
    case lox::token::Kind::Equal:
        tokenKindString = "EQUAL";
        break;
    case lox::token::Kind::EqualEqual:
        tokenKindString = "EQUAL_EQUAL";
        break;
    case lox::token::Kind::False:
        tokenKindString = "FALSE";
        break;
    case lox::token::Kind::For:
        tokenKindString = "FOR";
        break;
    case lox::token::Kind::Fun:
        tokenKindString = "FUN";
        break;
    case lox::token::Kind::Greater:
        tokenKindString = "GREATER";
        break;
    case lox::token::Kind::GreaterEqual:
        tokenKindString = "GREATER_EQUAL";
        break;
    case lox::token::Kind::Identifier:
        tokenKindString = "IDENTIFIER";
        break;
    case lox::token::Kind::If:
        tokenKindString = "IF";
        break;
    case lox::token::Kind::LeftBrace:
        tokenKindString = "LEFT_BRACE";
        break;
    case lox::token::Kind::LeftParenthesis:
        tokenKindString = "LEFT_PAREN";
        break;
    case lox::token::Kind::Less:
        tokenKindString = "LESS";
        break;
    case lox::token::Kind::LessEqual:
        tokenKindString = "LESS_EQUAL";
        break;
    case lox::token::Kind::Minus:
        tokenKindString = "MINUS";
        break;
    case lox::token::Kind::Nil:
        tokenKindString = "NIL";
        break;
    case lox::token::Kind::Not:
        tokenKindString = "NOT";
        break;
    case lox::token::Kind::Number:
        tokenKindString = "NUMBER";
        break;
    case lox::token::Kind::Or:
        tokenKindString = "OR";
        break;
    case lox::token::Kind::Plus:
        tokenKindString = "PLUS";
        break;
    case lox::token::Kind::Print:
        tokenKindString = "PRINT";
        break;
    case lox::token::Kind::Return:
        tokenKindString = "RETURN";
        break;
    case lox::token::Kind::RightBrace:
        tokenKindString = "RIGHT_BRACE";
        break;
    case lox::token::Kind::RightParenthesis:
        tokenKindString = "RIGHT_PAREN";
        break;
    case lox::token::Kind::Semicolon:
        tokenKindString = "SEMICOLON";
        break;
    case lox::token::Kind::Slash:
        tokenKindString = "SLASH";
        break;
    case lox::token::Kind::Star:
        tokenKindString = "STAR";
        break;
    case lox::token::Kind::String:
        tokenKindString = "STRING";
        break;
    case lox::token::Kind::Super:
        tokenKindString = "SUPER";
        break;
    case lox::token::Kind::This:
        tokenKindString = "THIS";
        break;
    case lox::token::Kind::True:
        tokenKindString = "TRUE";
        break;
    case lox::token::Kind::Var:
        tokenKindString = "VAR";
        break;
    case lox::token::Kind::While:
        tokenKindString = "WHILE";
        break;
    }

    return std::format(
        "{{kind: {}, lexeme: \"{:?}\", position: {}}}",
        tokenKindString,
        this->lexeme_,
        this->position_.toString()
    );
}

} // namespace lox::token
