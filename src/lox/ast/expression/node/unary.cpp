#include <cassert>
#include <memory>
#include <utility>

#include "lox/ast/expression/node.hpp"
#include "lox/ast/expression/node/unary.hpp"
#include "lox/ast/expression/visitor.hpp"
#include "lox/token/data.hpp"

namespace lox::ast::expression::node {

lox::ast::expression::node::Unary::Unary(
    const lox::token::Data& prefixOperator,
    std::unique_ptr<const lox::ast::expression::Node> operand
)
    : prefixOperator_(prefixOperator), operand_(std::move(operand)) {
    assert(this->operand_);
}

const lox::token::Data& lox::ast::expression::node::Unary::getPrefixOperator() const noexcept {
    return this->prefixOperator_;
}

const lox::ast::expression::Node& lox::ast::expression::node::Unary::getOperand() const noexcept {
    return *this->operand_;
}

void lox::ast::expression::node::Unary::accept(lox::ast::expression::Visitor& visitor) const {
    visitor.visit(*this);
}

} // namespace lox::ast::expression::node
