#ifndef LOX_AST_EXPRESSION_NODE_GROUPING_HPP
#define LOX_AST_EXPRESSION_NODE_GROUPING_HPP

#include <memory>

#include "lox/ast/expression/node.hpp"
#include "lox/token/data.hpp"

namespace lox::ast::expression::node {

/// @brief An expression enclosed in parentheses.
class Grouping : public lox::ast::expression::Node {
public:
    /// @brief Creates a grouped expression.
    /// @param leftParenthesis The token data for the opening parenthesis.
    /// @param expression The expression enclosed by the parentheses.
    /// @param rightParenthesis The token data for the closing parenthesis.
    /// @pre `expression` must be non-null.
    Grouping(
        const lox::token::Data& leftParenthesis,
        std::unique_ptr<const lox::ast::expression::Node> expression,
        const lox::token::Data& rightParenthesis
    );

    /// @brief Gets the opening parenthesis.
    /// @return The token data for the opening parenthesis.
    const lox::token::Data& getLeftParenthesis() const noexcept;

    /// @brief Gets the enclosed expression.
    /// @return The expression between the parentheses.
    const lox::ast::expression::Node& getExpression() const noexcept;

    /// @brief Gets the closing parenthesis.
    /// @return The token data for the closing parenthesis.
    const lox::token::Data& getRightParenthesis() const noexcept;

    /// @brief Dispatches this node to the grouping visitor method.
    /// @param visitor The visitor that processes this node.
    void accept(lox::ast::expression::Visitor& visitor) const override;

private:
    /// @brief The token data for the opening parenthesis.
    lox::token::Data leftParenthesis_;

    /// @brief The expression enclosed by the parentheses.
    std::unique_ptr<const lox::ast::expression::Node> expression_;

    /// @brief The token data for the closing parenthesis.
    lox::token::Data rightParenthesis_;
};

} // namespace lox::ast::expression::node

#endif
