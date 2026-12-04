#include "input.h"
#include <stdexcept>
#include <charconv>
#include <iterator>
#include <locale>

Input::Input(const std::string& text) : input_(text) {
    input_.imbue(std::locale::classic());
}
bool Input::next(std::string& word) { return static_cast<bool>(input_ >> word); }
std::string Input::token() {
    std::string word;
    if (!next(word)) throw std::runtime_error("не хватает входных данных");
    return word;
}
std::size_t Input::size() {
    auto word = token();
    std::size_t value;
    auto [end, error] = std::from_chars(word.data(), word.data()+word.size(), value);
    if (error != std::errc{} || end != word.data()+word.size())
        throw std::runtime_error("ожидается неотрицательное целое");
    return value;
}
int parseNumber(const std::string& text) {
    const char* start = text.data();
    const char* end = start + text.size();
    if (start != end && *start == '+') {
        ++start;
        if (start == end || *start < '0' || *start > '9') throw std::runtime_error("неверное число");
    }
    int value;
    auto [last, error] = std::from_chars(start, end, value);
    if (error != std::errc{} || last != end) throw std::runtime_error("неверное целое или переполнение");
    return value;
}
int Input::number() { return parseNumber(token()); }
void Input::end() { std::string word; if (next(word)) throw std::runtime_error("лишние данные"); }
std::string readAll(std::istream& stream) {
    std::string text{std::istreambuf_iterator<char>(stream), {}};
    if (stream.bad()) throw std::runtime_error("ошибка чтения");
    return text;
}
