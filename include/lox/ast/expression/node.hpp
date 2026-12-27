#ifndef LOX_AST_EXPRESSION_NODE_HPP
#define LOX_AST_EXPRESSION_NODE_HPP

namespace lox::ast::expression {

class Visitor;

/// @brief The base class for nodes in a Lox expression tree.
class Node {
public:
    /// @brief Destroys the expression node.
    virtual ~Node() = default;

    /// @brief Dispatches this node to the matching visitor method.
    /// @param visitor The visitor that processes this node.
    virtual void accept(Visitor& visitor) const = 0;
};

} // namespace lox::ast::expression

#endif
