#include <cstdio>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>

#include "lox/cli/run_file.hpp"
#include "lox/interpreter.hpp"

namespace lox::cli {

bool runFile(const std::filesystem::path& file) {

#ifdef _WIN32
    auto* handle = _wfopen(file.c_str(), L"rb");
#else
    auto* handle = std::fopen(file.c_str(), "rb");
#endif

    std::unique_ptr<std::FILE, decltype(&std::fclose)> in{handle, &std::fclose};
    if (!in) {
        std::cerr << "Error: Couldn't open " << file << std::endl;
        return false;
    }

    std::string source;
    char buffer[8192];
    while (const auto count = std::fread(buffer, 1, sizeof(buffer), in.get())) {
        source.append(buffer, count);
    }

    if (std::ferror(in.get())) {
        std::cerr << "Error: Couldn't read " << file << std::endl;
        return false;
    }

    lox::Interpreter interpreter{};

    return interpreter.run(source);
}

} // namespace lox::cli
