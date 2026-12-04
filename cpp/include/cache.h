#pragma once
#include "table.h"
#include "dlist.h"

class Cache {
    struct Entry {
        DoublyList::Node* node = nullptr;
        int value = 0;
    };
    std::size_t limit_;
    DoublyList order_;
    HashTable<Entry> index_;
public:
    explicit Cache(std::size_t limit);
    int get(const std::string& key);
    void set(const std::string& key, int value);
};
