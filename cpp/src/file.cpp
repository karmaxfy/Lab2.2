#include "file.h"
#include "input.h"
#include "set.h"
#include <fstream>
#include <iostream>
#include <cerrno>
#include <cstdio>
void save(const Set& set, const std::string& path) {
    std::string temp = path + ".tmp";
    std::ofstream file(temp);
    if (!file) throw std::runtime_error("не удалось открыть файл для записи");
    set.forEachKey([&](const std::string& key) { file << key << '\n'; });
    file.close();
    if (!file || std::rename(temp.c_str(), path.c_str()) != 0) {
        std::remove(temp.c_str());
        throw std::runtime_error("не удалось сохранить множество");
    }
}
void fileQuery(const std::string& path, const std::string& query) {
    Input input(query);
    auto op = input.token(), key = input.token();
    input.end();
    if (op != "SETADD" && op != "SETDEL" && op != "SET_AT") throw std::runtime_error("неизвестная команда множества");
    Set set;
    errno = 0;
    std::ifstream file(path);
    if (!file && errno != ENOENT) throw std::runtime_error("не удалось открыть файл");
    if (file) {
        std::string line;
        while (std::getline(file, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty() || line.find_first_of(" \t\r\n\v\f") != std::string::npos)
                throw std::runtime_error("неверный формат файла множества");
            set.add(line);
        }
        if (file.bad() || !file.eof()) throw std::runtime_error("ошибка чтения файла");
        file.close();
    }
    if (op == "SET_AT") { std::cout << (set.has(key) ? "true" : "false") << '\n'; return; }
    if (op == "SETADD") set.add(key);
    else set.erase(key);
    save(set, path);
    std::cout << "OK\n";
}
