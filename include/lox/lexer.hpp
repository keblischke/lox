#ifndef LOX_LEXER_HPP
#define LOX_LEXER_HPP

#include <span>
#include <string_view>
#include <vector>

#include "lox/error/reporter.hpp"
#include "lox/source/cursor.hpp"
#include "lox/token/data.hpp"
#include "lox/token/keywords.hpp"

namespace lox {

/// @brief Converts Lox source text into tokens and reports lexical errors.
class Lexer {
public:
    /// @brief Creates a lexer for the given source text.
    /// @param source The Lox source text to scan.
    /// @param reporter The error reporter to report and track lexical errors.
    explicit Lexer(std::string_view source, lox::error::Reporter& reporter);

    /// @brief Scans the source and reports any lexical errors.
    /// @return `true` if scanning completes without errors, `false` otherwise.
    bool run();

    /// @brief Gets a read-only view of the tokens scanned so far.
    /// @return A span over the scanned tokens, valid until the tokens are modified or this lexer
    /// is destroyed.
    std::span<const lox::token::Data> getTokens() const noexcept;

    /// @brief Resets the cursor to the start of the source and clears scanned tokens.
    void reset() noexcept;

private:
    /// @brief Reports lexical errors and tracks whether any have occurred.
    lox::error::Reporter& reporter_;

    /// @brief Looks up Lox keywords by their literal spelling.
    lox::token::Keywords keywords_ = {};

    /// @brief Reads source characters and tracks their positions.
    lox::source::Cursor cursor_;

    /// @brief The tokens scanned from the source.
    std::vector<lox::token::Data> tokens_ = {};

    /// @brief Checks whether a character is an ASCII decimal digit.
    /// @param character The character to check.
    /// @return Whether the character is between `0` and `9`.
    static bool isDigit_(char character) noexcept;

    /// @brief Checks whether a character is an ASCII letter or underscore.
    /// @param character The character to check.
    /// @return Whether the character is an ASCII letter or underscore.
    static bool isAlpha_(char character) noexcept;

    /// @brief Checks whether a character can occur in an identifier.
    /// @param character The character to check.
    /// @return Whether the character is an ASCII letter, digit, or underscore.
    static bool isAlphaNumeric_(char character) noexcept;

    /// @brief Scans the next token based on the current source character.
    void scanToken_();

    /// @brief Adds a slash token or skips a line comment.
    void scanSlash_();

    /// @brief Adds a `!=` token or reports a lone `!`.
    void scanBang_();

    /// @brief Scans a relation operator and adds the matching token.
    /// @param withEqual The token kind to add when the next character is `=`.
    /// @param withoutEqual The token kind to add when the next character is not `=`.
    void scanRelation_(lox::token::Kind withEqual, lox::token::Kind withoutEqual);

    /// @brief Scans a quoted string and reports an error if it is unterminated.
    void scanString_();

    /// @brief Scans a number with an optional fractional part.
    void scanNumber_();

    /// @brief Scans an identifier or keyword.
    void scanIdentifier_();

    /// @brief Skips the rest of a line comment, leaving its line ending unconsumed.
    void skipComment_();

    /// @brief Adds a token using the current lexeme and its starting position.
    /// @param tokenKind The kind of token to add.
    void addToken_(lox::token::Kind tokenKind);
};

} // namespace lox

#endif
