#include <exception>
#include <iostream>
#include <string>

#include "command_processor.hpp"
#include "text.hpp"
#include "user.hpp"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <users.csv>\n";
        return 1;
    }
    try {
        CommandProcessor processor(loadUsers(argv[1]));
        std::string line;
        while (std::getline(std::cin, line))
            if (!splitWords(line).empty()) std::cout << processor.process(line) << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
