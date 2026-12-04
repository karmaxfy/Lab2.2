#include "alg.h"
#include "file.h"
#include "menu.h"
#include <iostream>
#include <stdexcept>
#include <unistd.h>
void baseballInteractive() {
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "exit") return;
        try { Input input(line); std::cout << baseball(input) << '\n'; }
        catch (const std::exception& e) { std::cerr << "Ошибка: " << e.what() << '\n'; }
    }
}
int main(int argc, char** argv) {
    try {
        if (argc == 1) { runMenu(); return 0; }
        std::string mode = argv[1];
        if (argc == 2 && mode == "--help") {
            std::cout << "baseball genome stress tree hash linear|double bench lru\n"
                         "--file путь --query 'SETADD ключ' (SETDEL, SET_AT)\n";
        } else if (argc == 5 && mode == "--file" && std::string(argv[3]) == "--query") {
            fileQuery(argv[2], argv[4]);
        } else if (argc == 2 && mode == "bench") benchmark();
        else if (argc == 2 && mode == "baseball" && isatty(STDIN_FILENO)) baseballInteractive();
        else if (argc == 2 && (mode == "baseball" || mode == "genome" || mode == "stress" ||
                 mode == "tree" || mode == "lru")) {
            Input input(readAll(std::cin));
            if (mode == "baseball") std::cout << baseball(input) << '\n';
            else if (mode == "genome") std::cout << genome(input) << '\n';
            else if (mode == "stress") std::cout << stress(input) << '\n';
            else if (mode == "tree") tree(input);
            else if (mode == "lru") lru(input);
        } else if (argc == 3 && mode == "hash") {
            Input input(readAll(std::cin));
            hashDemo(input, argv[2]);
        } else throw std::runtime_error("неизвестная команда или число аргументов");
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << '\n';
        return 1;
    }
}
