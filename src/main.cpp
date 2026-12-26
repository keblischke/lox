#include <cstdlib>
#include <filesystem>
#include <iostream>

#include "lox/cli/run_file.hpp"
#include "lox/cli/run_prompt.hpp"

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Usage: lox [<file>]." << std::endl;
        return EXIT_FAILURE;
    } else if (argc == 1) {
        if (!lox::cli::runPrompt()) {
            return EXIT_FAILURE;
        }
    } else if (argc == 2) {
        std::filesystem::path file{argv[1]};
        if (!lox::cli::runFile(file)) {
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}
