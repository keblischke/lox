#include <iostream>
#include <iterator>
#include <string>

#include "lox/cli/run_prompt.hpp"
#include "lox/interpreter.hpp"

namespace lox::cli {

bool runPrompt() {
    lox::Interpreter interpreter{};
    std::string input;

    while (true) {
        std::cout << "> " << std::flush;

        if (!std::getline(std::cin, input)) {
            if (std::cin.eof() && !std::cin.bad()) {
                return true;
            }

            std::cerr << "Error: Couldn't read input.\n";
            return false;
        }

        interpreter.run(input);
    }
}

} // namespace lox::cli
