#ifndef LOX_AST_EXPRESSION_NODE_UNARY_HPP
#define LOX_AST_EXPRESSION_NODE_UNARY_HPP

#include <memory>

#include "lox/ast/expression/node.hpp"
#include "lox/token/data.hpp"

namespace lox::ast::expression::node {

/// @brief An expression applying a prefix operator to one operand.
class Unary : public lox::ast::expression::Node {
public:
    /// @brief Creates a unary expression.
    /// @param prefixOperator The token data for the prefix operator.
    /// @param operand The expression to which the operator is applied.
    /// @pre `operand` must be non-null.
    Unary(
        const lox::token::Data& prefixOperator,
        std::unique_ptr<const lox::ast::expression::Node> operand
    );

    /// @brief Gets the prefix operator.
    /// @return The token data for the prefix operator.
    const lox::token::Data& getPrefixOperator() const noexcept;

    /// @brief Gets the operand.
    /// @return The expression to which the prefix operator is applied.
    const lox::ast::expression::Node& getOperand() const noexcept;

    /// @brief Dispatches this node to the unary visitor method.
    /// @param visitor The visitor that processes this node.
    void accept(lox::ast::expression::Visitor& visitor) const override;

private:
    /// @brief The token data for the prefix operator.
    lox::token::Data prefixOperator_;

    /// @brief The expression to which the prefix operator is applied.
    std::unique_ptr<const lox::ast::expression::Node> operand_;
};

} // namespace lox::ast::expression::node

#endif
