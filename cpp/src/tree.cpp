#include "alg.h"
#include "avl.h"
#include <iostream>
void tree(Input& input) {
    AVLTree tree;
    std::string word;
    while (input.next(word)) {
        tree.insert(parseNumber(word));
    }
    auto result = tree.zigzag();
    for (std::size_t i = 0; i < result.size(); ++i) std::cout << (i ? " " : "") << result[i];
    std::cout << '\n';
}
