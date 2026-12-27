#ifndef LOX_AST_EXPRESSION_NODE_BINARY_HPP
#define LOX_AST_EXPRESSION_NODE_BINARY_HPP

#include <memory>

#include "lox/ast/expression/node.hpp"
#include "lox/token/data.hpp"

namespace lox::ast::expression::node {

/// @brief An expression applying an infix operator to two operands.
class Binary : public lox::ast::expression::Node {
public:
    /// @brief Creates a binary expression.
    /// @param leftOperand The expression to the left of the operator.
    /// @param infixOperator The token data for the infix operator.
    /// @param rightOperand The expression to the right of the operator.
    /// @pre Both `leftOperand` and `rightOperand` must be non-null.
    Binary(
        std::unique_ptr<const lox::ast::expression::Node> leftOperand,
        const lox::token::Data& infixOperator,
        std::unique_ptr<const lox::ast::expression::Node> rightOperand
    );

    /// @brief Gets the left operand.
    /// @return The expression to the left of the infix operator.
    const lox::ast::expression::Node& getLeftOperand() const noexcept;

    /// @brief Gets the infix operator.
    /// @return The token data for the infix operator.
    const lox::token::Data& getInfixOperator() const noexcept;

    /// @brief Gets the right operand.
    /// @return The expression to the right of the infix operator.
    const lox::ast::expression::Node& getRightOperand() const noexcept;

    /// @brief Dispatches this node to the binary visitor method.
    /// @param visitor The visitor that processes this node.
    void accept(lox::ast::expression::Visitor& visitor) const override;

private:
    /// @brief The expression to the left of the infix operator.
    std::unique_ptr<const lox::ast::expression::Node> leftOperand_;

    /// @brief The token data for the infix operator.
    lox::token::Data infixOperator_;

    /// @brief The expression to the right of the infix operator.
    std::unique_ptr<const lox::ast::expression::Node> rightOperand_;
};

} // namespace lox::ast::expression::node

#endif
