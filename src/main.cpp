#include <iostream>
#include <string>
#include <unordered_set>

int main() {
    // Flush after every std::cout / std:cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    std::unordered_set<std::string> builtins = {"echo", "exit", "type"};

    while (true) {
        std::cout << "$ ";

        std::string input;
        std::getline(std::cin, input);
        std::string cmd = input.substr(0, input.find(" "));
        std::string arg = input.substr(input.find(" ") + 1);

        if (input == "exit") {
            break;
        } else if (cmd == "echo") {
            std::cout << input.substr(5) << std::endl;
        } else if (cmd == "type") {
            if (builtins.find(arg) != builtins.end()) {
                std::cout << arg << " is a shell builtin" << std::endl;
            } else {
                std::cout << arg << ": not found" << std::endl;
            }
        }   else {
            std::cout << input << ": command not found" << std::endl;
        }
    }
}
