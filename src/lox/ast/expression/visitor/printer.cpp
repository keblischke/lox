#include <string>
#include <string_view>

#include "lox/ast/expression/node.hpp"
#include "lox/ast/expression/node/binary.hpp"
#include "lox/ast/expression/node/grouping.hpp"
#include "lox/ast/expression/node/literal.hpp"
#include "lox/ast/expression/node/unary.hpp"
#include "lox/ast/expression/visitor/printer.hpp"

namespace lox::ast::expression::visitor {

std::string
lox::ast::expression::visitor::Printer::print(const lox::ast::expression::Node& expression) {
    this->result_.clear();

    expression.accept(*this);

    return this->result_;
}

void lox::ast::expression::visitor::Printer::visit(
    const lox::ast::expression::node::Binary& expression
) {
    this->parenthesize_(
        expression.getInfixOperator().getLexeme(),
        expression.getLeftOperand(),
        expression.getRightOperand()
    );
}

void lox::ast::expression::visitor::Printer::visit(
    const lox::ast::expression::node::Grouping& expression
) {
    this->parenthesize_("group", expression.getExpression());
}

void lox::ast::expression::visitor::Printer::visit(
    const lox::ast::expression::node::Literal& expression
) {
    this->result_ += expression.getValue().getLexeme();
}

void lox::ast::expression::visitor::Printer::visit(
    const lox::ast::expression::node::Unary& expression
) {
    this->parenthesize_(expression.getPrefixOperator().getLexeme(), expression.getOperand());
}

template <std::derived_from<lox::ast::expression::Node>... Expressions>
void lox::ast::expression::visitor::Printer::parenthesize_(
    std::string_view name,
    const Expressions&... expressions
) {
    this->result_ += '(';
    this->result_ += name;

    ((this->result_ += ' ', expressions.accept(*this)), ...);

    this->result_ += ')';
}

} // namespace lox::ast::expression::visitor
