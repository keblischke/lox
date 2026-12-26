#ifndef LOX_TOKEN_KEYWORDS_HPP
#define LOX_TOKEN_KEYWORDS_HPP

#include <optional>
#include <string_view>
#include <unordered_map>

#include "lox/token/kind.hpp"

namespace lox::token {

/// @brief Looks up Lox keywords by their literal spelling and token kind.
class Keywords {
public:
    /// @brief Checks whether a token kind represents a keyword.
    /// @param tokenKind The token kind to check.
    /// @return Whether the token kind is one of the keywords.
    bool contains(lox::token::Kind tokenKind) const noexcept;

    /// @brief Looks up the token kind for a keyword's literal spelling.
    /// @param lexeme The text to look up.
    /// @return The keyword's token kind, or an empty value if the text is not a keyword.
    std::optional<lox::token::Kind> lookup(std::string_view lexeme) const noexcept;

private:
    /// @brief Maps each keyword's literal spelling to its token kind.
    inline static const std::unordered_map<std::string_view, lox::token::Kind> map_{
        {"and", lox::token::Kind::And},
        {"class", lox::token::Kind::Class},
        {"else", lox::token::Kind::Else},
        {"false", lox::token::Kind::False},
        {"for", lox::token::Kind::For},
        {"fun", lox::token::Kind::Fun},
        {"if", lox::token::Kind::If},
        {"nil", lox::token::Kind::Nil},
        {"not", lox::token::Kind::Not},
        {"or", lox::token::Kind::Or},
        {"print", lox::token::Kind::Print},
        {"return", lox::token::Kind::Return},
        {"super", lox::token::Kind::Super},
        {"this", lox::token::Kind::This},
        {"true", lox::token::Kind::True},
        {"var", lox::token::Kind::Var},
        {"while", lox::token::Kind::While},
    };
};

} // namespace lox::token

#endif
