#include <memory>
#include <span>
#include <utility>

#include "lox/ast/expression/node/binary.hpp"
#include "lox/ast/expression/node/grouping.hpp"
#include "lox/ast/expression/node/literal.hpp"
#include "lox/ast/expression/node/unary.hpp"
#include "lox/error/reporter.hpp"
#include "lox/parser.hpp"
#include "lox/token/data.hpp"
#include "lox/token/kind.hpp"

namespace lox {

lox::Parser::Parser(
    std::span<const lox::token::Data> tokens,
    lox::error::Reporter& reporter
) noexcept
    : reporter_(reporter), cursor_(tokens) {
}

lox::Parser::Expression lox::Parser::run() {
    auto expression = this->parseExpression_();

    if (expression && !this->cursor_.isAtEnd()) {
        this->reporter_.report("Expected end of expression.", this->cursor_.peek().getPosition());
        return nullptr;
    }

    return expression;
}

lox::Parser::Expression lox::Parser::parseExpression_() {
    return this->parseEquality_();
}

lox::Parser::Expression lox::Parser::parseEquality_() {
    Expression leftOperand = this->parseComparison_();
    if (!leftOperand) {
        return nullptr;
    }

    while (this->cursor_.match(lox::token::Kind::BangEqual, lox::token::Kind::EqualEqual)) {
        const auto infixOperator = this->cursor_.peekPrevious();
        Expression rightOperand = this->parseComparison_();
        if (!rightOperand) {
            return nullptr;
        }

        leftOperand = std::make_unique<lox::ast::expression::node::Binary>(
            std::move(leftOperand),
            *infixOperator,
            std::move(rightOperand)
        );
    }

    return leftOperand;
}

lox::Parser::Expression lox::Parser::parseComparison_() {
    Expression leftOperand = this->parseTerm_();
    if (!leftOperand) {
        return nullptr;
    }

    while (this->cursor_.match(
        lox::token::Kind::Less,
        lox::token::Kind::LessEqual,
        lox::token::Kind::Greater,
        lox::token::Kind::GreaterEqual
    )) {
        const auto infixOperator = this->cursor_.peekPrevious();
        Expression rightOperand = this->parseTerm_();
        if (!rightOperand) {
            return nullptr;
        }

        leftOperand = std::make_unique<lox::ast::expression::node::Binary>(
            std::move(leftOperand),
            *infixOperator,
            std::move(rightOperand)
        );
    }

    return leftOperand;
}

lox::Parser::Expression lox::Parser::parseTerm_() {
    Expression leftOperand = this->parseFactor_();
    if (!leftOperand) {
        return nullptr;
    }

    while (this->cursor_.match(lox::token::Kind::Plus, lox::token::Kind::Minus)) {
        const auto infixOperator = this->cursor_.peekPrevious();
        Expression rightOperand = this->parseFactor_();
        if (!rightOperand) {
            return nullptr;
        }

        leftOperand = std::make_unique<lox::ast::expression::node::Binary>(
            std::move(leftOperand),
            *infixOperator,
            std::move(rightOperand)
        );
    }

    return leftOperand;
}

lox::Parser::Expression lox::Parser::parseFactor_() {
    Expression leftOperand = this->parseUnary_();
    if (!leftOperand) {
        return nullptr;
    }

    while (this->cursor_.match(lox::token::Kind::Slash, lox::token::Kind::Star)) {
        const auto infixOperator = this->cursor_.peekPrevious();
        Expression rightOperand = this->parseUnary_();
        if (!rightOperand) {
            return nullptr;
        }

        leftOperand = std::make_unique<lox::ast::expression::node::Binary>(
            std::move(leftOperand),
            *infixOperator,
            std::move(rightOperand)
        );
    }

    return leftOperand;
}

lox::Parser::Expression lox::Parser::parseUnary_() {
    if (this->cursor_.match(lox::token::Kind::Not, lox::token::Kind::Minus)) {
        const auto prefixOperator = this->cursor_.peekPrevious();
        Expression operand = this->parseUnary_();
        if (!operand) {
            return nullptr;
        }

        return std::make_unique<lox::ast::expression::node::Unary>(
            *prefixOperator,
            std::move(operand)
        );
    }

    return this->parsePrimary_();
}

lox::Parser::Expression lox::Parser::parsePrimary_() {
    if (this->cursor_.match(
            lox::token::Kind::False,
            lox::token::Kind::True,
            lox::token::Kind::Nil,
            lox::token::Kind::Number,
            lox::token::Kind::String
        )) {
        return std::make_unique<lox::ast::expression::node::Literal>(
            this->cursor_.peekPrevious().value()
        );
    }

    if (auto left = this->cursor_.consumeIf(lox::token::Kind::LeftParenthesis)) {
        Expression expression = this->parseExpression_();
        if (!expression) {
            return nullptr;
        }

        auto right = this->cursor_.consumeIf(lox::token::Kind::RightParenthesis);
        if (!right) {
            this->reporter_.report(
                "Expected ')' after expression.",
                this->cursor_.peek().getPosition()
            );
            return nullptr;
        }

        return std::make_unique<lox::ast::expression::node::Grouping>(
            *left,
            std::move(expression),
            *right
        );
    }

    this->reporter_.report("Expected expression.", this->cursor_.peek().getPosition());
    return nullptr;
}

void lox::Parser::synchronize_() {
    this->cursor_.advance();

    if (!this->cursor_.peekPrevious().has_value()) {
        return;
    }

    while (!this->cursor_.isAtEnd()) {
        auto tokenKind = this->cursor_.peekPrevious().value().getKind();

        if (tokenKind == lox::token::Kind::Semicolon) {
            return;
        }

        switch (tokenKind) {
        case lox::token::Kind::Class:
        case lox::token::Kind::Fun:
        case lox::token::Kind::Var:
        case lox::token::Kind::For:
        case lox::token::Kind::If:
        case lox::token::Kind::While:
        case lox::token::Kind::Print:
        case lox::token::Kind::Return:
            return;
        }

        this->cursor_.advance();
    }
}

} // namespace lox
