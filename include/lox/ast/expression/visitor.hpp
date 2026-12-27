#ifndef LOX_AST_EXPRESSION_VISITOR_HPP
#define LOX_AST_EXPRESSION_VISITOR_HPP

namespace lox::ast::expression {

namespace node {

class Binary;
class Grouping;
class Literal;
class Unary;

} // namespace node

/// @brief Defines operations that can be applied to each expression node type.
class Visitor {
public:
    /// @brief Destroys the visitor.
    virtual ~Visitor() = default;

    /// @brief Processes a binary expression.
    /// @param expression The binary expression to process.
    virtual void visit(const lox::ast::expression::node::Binary& expression) = 0;

    /// @brief Processes a grouped expression.
    /// @param expression The grouped expression to process.
    virtual void visit(const lox::ast::expression::node::Grouping& expression) = 0;

    /// @brief Processes a literal expression.
    /// @param expression The literal expression to process.
    virtual void visit(const lox::ast::expression::node::Literal& expression) = 0;

    /// @brief Processes a unary expression.
    /// @param expression The unary expression to process.
    virtual void visit(const lox::ast::expression::node::Unary& expression) = 0;
};

} // namespace lox::ast::expression

#endif
