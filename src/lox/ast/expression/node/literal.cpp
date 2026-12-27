#include "lox/ast/expression/node.hpp"
#include "lox/ast/expression/node/literal.hpp"
#include "lox/ast/expression/visitor.hpp"
#include "lox/token/data.hpp"

namespace lox::ast::expression::node {

lox::ast::expression::node::Literal::Literal(const lox::token::Data& value) : value_(value) {
}

const lox::token::Data& lox::ast::expression::node::Literal::getValue() const noexcept {
    return this->value_;
}

void lox::ast::expression::node::Literal::accept(lox::ast::expression::Visitor& visitor) const {
    visitor.visit(*this);
}

} // namespace lox::ast::expression::node
