#ifndef LOX_RUNTIME_VALUE_HPP
#define LOX_RUNTIME_VALUE_HPP

#include <string>
#include <variant>

namespace lox::runtime {

/// @brief A Lox value represented by `bool`, `double`, `std::string`, or `std::monostate` for
/// `nil`.
using Value = std::variant<bool, double, std::string, std::monostate>;

} // namespace lox::runtime

#endif
