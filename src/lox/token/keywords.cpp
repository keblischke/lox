#include <algorithm>
#include <optional>
#include <ranges>
#include <string_view>

#include "lox/token/keywords.hpp"
#include "lox/token/kind.hpp"

namespace lox::token {

bool lox::token::Keywords::contains(lox::token::Kind tokenKind) const noexcept {
    return std::ranges::contains(this->map_ | std::views::values, tokenKind);
}

std::optional<lox::token::Kind>
lox::token::Keywords::lookup(std::string_view lexeme) const noexcept {
    const auto it = this->map_.find(lexeme);
    if (it != this->map_.end()) {
        return it->second;
    }

    return std::nullopt;
}

} // namespace lox::token
