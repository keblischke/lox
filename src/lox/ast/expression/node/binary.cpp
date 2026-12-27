#include <cassert>
#include <memory>
#include <utility>

#include "lox/ast/expression/node.hpp"
#include "lox/ast/expression/node/binary.hpp"
#include "lox/ast/expression/visitor.hpp"
#include "lox/token/data.hpp"

namespace lox::ast::expression::node {

lox::ast::expression::node::Binary::Binary(
    std::unique_ptr<const lox::ast::expression::Node> leftOperand,
    const lox::token::Data& infixOperator,
    std::unique_ptr<const lox::ast::expression::Node> rightOperand
)
    : leftOperand_(std::move(leftOperand)), infixOperator_(infixOperator),
      rightOperand_(std::move(rightOperand)) {
    assert(this->leftOperand_);
    assert(this->rightOperand_);
}

const lox::ast::expression::Node&
lox::ast::expression::node::Binary::getLeftOperand() const noexcept {
    return *this->leftOperand_;
}

const lox::token::Data& lox::ast::expression::node::Binary::getInfixOperator() const noexcept {
    return this->infixOperator_;
}

const lox::ast::expression::Node&
lox::ast::expression::node::Binary::getRightOperand() const noexcept {
    return *this->rightOperand_;
}

void lox::ast::expression::node::Binary::accept(lox::ast::expression::Visitor& visitor) const {
    visitor.visit(*this);
}

} // namespace lox::ast::expression::node
