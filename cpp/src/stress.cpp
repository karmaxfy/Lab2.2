#include "alg.h"
#include "set.h"
#include "array.h"
#include <clocale>
#include <cwchar>
#include <cwctype>
#include <stdexcept>

bool normalize(const std::string& word, std::string& lower, std::size_t& accents) {
    Array<wchar_t> letters(word.size()+1);
    if (std::mbstowcs(letters.data(), word.c_str(), letters.size()) == std::size_t(-1)) return false;
    accents = 0;
    for (auto& ch : letters) {
        if (!ch) break;
        if (!std::iswalpha(ch)) return false;
        accents += std::iswupper(ch) != 0;
        ch = std::towlower(ch);
    }
    auto length = std::wcstombs(nullptr, letters.data(), 0);
    if (length == std::size_t(-1)) return false;
    Array<char> bytes(length+1);
    std::wcstombs(bytes.data(), letters.data(), bytes.size());
    lower.assign(bytes.data(), length);
    return true;
}
std::size_t stress(Input& input) {
    if (!std::setlocale(LC_CTYPE, "C.UTF-8") && !std::setlocale(LC_CTYPE, ""))
        throw std::runtime_error("ошибка локали");
    Array<std::string> forms, lowercase;
    auto count = input.size();
    std::string lower;
    std::size_t accents;
    for (std::size_t i = 0; i < count; ++i) {
        auto word = input.token();
        if (!normalize(word, lower, accents) || accents != 1)
            throw std::runtime_error("в словаре требуется одно ударение");
        forms.push(word);
        lowercase.push(lower);
    }
    forms.sort();
    lowercase.sort();
    std::size_t errors = 0;
    std::string word;
    while (input.next(word))
        if (!normalize(word, lower, accents) || accents != 1 ||
            (lowercase.containsSorted(lower) && !forms.containsSorted(word))) ++errors;
    return errors;
}
