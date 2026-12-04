#include "alg.h"
#include "set.h"
#include <stdexcept>

std::size_t genome(Input& input) {
    auto first = input.token(), second = input.token();
    input.end();
    for (const auto* s : {&first, &second})
        if (s->size() > 100000 || s->find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ") != std::string::npos)
            throw std::runtime_error("нужны геномы A–Z длиной до 100000");
    Set pairs;
    for (std::size_t i = 1; i < second.size(); ++i) pairs.add(second.substr(i-1, 2));
    std::size_t result = 0;
    for (std::size_t i = 1; i < first.size(); ++i) result += pairs.has(first.substr(i-1, 2));
    return result;
}
