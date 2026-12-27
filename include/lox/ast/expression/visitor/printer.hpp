#ifndef LOX_AST_EXPRESSION_VISITOR_PRINTER_HPP
#define LOX_AST_EXPRESSION_VISITOR_PRINTER_HPP

#include <concepts>
#include <string>
#include <string_view>

#include "lox/ast/expression/node.hpp"
#include "lox/ast/expression/visitor.hpp"

namespace lox::ast::expression::visitor {

/// @brief Prints expression trees in a parenthesized prefix representation.
class Printer : public Visitor {
public:
    /// @brief Converts an expression tree to its string representation.
    /// @param expression The expression tree to print.
    /// @return A copy of the printed expression.
    std::string print(const lox::ast::expression::Node& expression);

    /// @brief Prints a binary expression and its operands.
    /// @param expression The binary expression to print.
    void visit(const lox::ast::expression::node::Binary& expression) override;

    /// @brief Prints a grouped expression and its contents.
    /// @param expression The grouped expression to print.
    void visit(const lox::ast::expression::node::Grouping& expression) override;

    /// @brief Prints a literal expression.
    /// @param expression The literal expression to print.
    void visit(const lox::ast::expression::node::Literal& expression) override;

    /// @brief Prints a unary expression and its operand.
    /// @param expression The unary expression to print.
    void visit(const lox::ast::expression::node::Unary& expression) override;

private:
    /// @brief The string representation currently being built.
    std::string result_;

    /// @brief Builds a parenthesized prefix expression from a name and child expressions.
    /// @tparam Expressions Types of the expression nodes to include.
    /// @param name The label placed before the expressions.
    /// @param expressions The child expressions to print inside the parentheses.
    template <std::derived_from<lox::ast::expression::Node>... Expressions>
    void parenthesize_(std::string_view name, const Expressions&... expressions);
};

} // namespace lox::ast::expression::visitor

#endif
