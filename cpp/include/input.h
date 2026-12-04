#pragma once
#include <sstream>
#include <string>
#include <cstddef>
#include <istream>
class Input {
    std::istringstream input_;
public:
    explicit Input(const std::string& text);
    bool next(std::string& word);
    std::string token();
    std::size_t size();
    int number();
    void end();
};
int parseNumber(const std::string& text);
std::string readAll(std::istream& stream);
