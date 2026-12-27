#include <cassert>
#include <memory>
#include <utility>

#include "lox/ast/expression/node.hpp"
#include "lox/ast/expression/node/grouping.hpp"
#include "lox/ast/expression/visitor.hpp"
#include "lox/token/data.hpp"

namespace lox::ast::expression::node {

lox::ast::expression::node::Grouping::Grouping(
    const lox::token::Data& leftParenthesis,
    std::unique_ptr<const lox::ast::expression::Node> expression,
    const lox::token::Data& rightParenthesis
)
    : leftParenthesis_(leftParenthesis), expression_(std::move(expression)),
      rightParenthesis_(rightParenthesis) {
    assert(this->expression_);
}

const lox::token::Data& lox::ast::expression::node::Grouping::getLeftParenthesis() const noexcept {
    return this->leftParenthesis_;
}

const lox::ast::expression::Node&
lox::ast::expression::node::Grouping::getExpression() const noexcept {
    return *this->expression_;
}

const lox::token::Data&
lox::ast::expression::node::Grouping::getRightParenthesis() const noexcept {
    return this->rightParenthesis_;
}

void lox::ast::expression::node::Grouping::accept(lox::ast::expression::Visitor& visitor) const {
    visitor.visit(*this);
}

} // namespace lox::ast::expression::node
