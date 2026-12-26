#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

#include "lox/cli/run_file.hpp"
#include "lox/interpreter.hpp"

namespace lox::cli {

bool runFile(const std::filesystem::path& file) {
    std::ifstream in{file, std::ios::binary};
    if (!in) {
        std::cerr << "Error: Couldn't read " << file << std::endl;
        return false;
    }

    std::string source(std::istreambuf_iterator<char>{in}, {});

    lox::Interpreter Lox{};
    return Lox.run(source);
}

} // namespace lox::cli
