#ifndef LOX_CLI_RUN_FILE_HPP
#define LOX_CLI_RUN_FILE_HPP

#include <filesystem>

namespace lox::cli {

/// @brief Runs the Lox interpreter for the contents of a file.
/// @param file The file to read.
/// @return Whether Lox finished successfully.
bool runFile(const std::filesystem::path& file);

} // namespace lox::cli

#endif
