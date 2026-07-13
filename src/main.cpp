#include <iostream>
#include <string>
#include <unordered_set>
#include <cstdlib>
#include <sstream>
#include <filesystem>
#include <unistd.h>

namespace fs = std::filesystem;

#ifdef _WIN32
constexpr char PATH_LIST_SEPARATOR = ';';
#else
constexpr char PATH_LIST_SEPARATOR = ':';
#endif

std::string find_in_path(const std::string &command) {
    const char *path_env = std::getenv("PATH");
    if (!path_env) return "";

    std::stringstream ss(path_env);
    std::string dir;
    while (std::getline(ss, dir, PATH_LIST_SEPARATOR)) {
        if (dir.empty()) continue;
        fs::path candidate = fs::path(dir) / command;
        if (access(candidate.c_str(), X_OK) == 0) {
            return candidate.string();
        }
    }
    return "";
}

int main() {
    // Flush after every std::cout / std::cerr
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
                std::string full_path = find_in_path(arg);
                if (!full_path.empty()) {
                    std::cout << arg << " is " << full_path << std::endl;
                } else {
                    std::cout << arg << ": not found" << std::endl;
                }
            }
        } else {
            std::cout << input << ": command not found" << std::endl;
        }
    }
}
