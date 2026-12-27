#ifndef LOX_AST_EXPRESSION_NODE_LITERAL_HPP
#define LOX_AST_EXPRESSION_NODE_LITERAL_HPP

#include "lox/ast/expression/node.hpp"
#include "lox/token/data.hpp"

namespace lox::ast::expression::node {

/// @brief An expression consisting of a single literal value.
class Literal : public lox::ast::expression::Node {
public:
    /// @brief Creates a literal expression.
    /// @param value The token data representing the literal.
    explicit Literal(const lox::token::Data& value);

    /// @brief Gets the literal's token data.
    /// @return The token data stored in this expression.
    const lox::token::Data& getValue() const noexcept;

    /// @brief Dispatches this node to the literal visitor method.
    /// @param visitor The visitor that processes this node.
    void accept(lox::ast::expression::Visitor& visitor) const override;

private:
    /// @brief The token data representing this literal.
    lox::token::Data value_;
};

} // namespace lox::ast::expression::node

#endif
