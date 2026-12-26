#ifndef LOX_TOKEN_KEYWORDS_HPP
#define LOX_TOKEN_KEYWORDS_HPP

#include <algorithm>
#include <string_view>

#include "lox/token/kind.hpp"

namespace lox::token {

/// @brief A keyword's spelling and corresponding token kind.
struct Keyword {
    std::string_view lexeme;
    lox::token::Kind kind;
};

/// @brief Lox keywords sorted by spelling for binary search.
inline constexpr Keyword keywords[]{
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

static_assert(std::ranges::is_sorted(keywords, {}, &Keyword::lexeme));

} // namespace lox::token

#endif
