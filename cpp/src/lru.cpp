#include "alg.h"
#include "cache.h"
#include <iostream>
#include "array.h"
void lru(Input& input) {
    auto limit = input.size(), count = input.size();
    Cache cache(limit);
    Array<int> answers;
    for (std::size_t i = 0; i < count; ++i) {
        auto op = input.token();
        auto key = std::to_string(input.number());
        if (op == "SET") cache.set(key, input.number());
        else if (op == "GET") answers.push(cache.get(key));
        else throw std::runtime_error("ожидается SET или GET");
    }
    input.end();
    for (std::size_t i = 0; i < answers.size(); ++i) std::cout << (i ? " " : "") << answers[i];
    std::cout << '\n';
}
