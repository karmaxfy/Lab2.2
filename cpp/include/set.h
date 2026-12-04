#pragma once
#include "table.h"
class Set {
    HashTable<bool> table_;
public:
    void add(const std::string& key) { table_.put(key, true); }
    void erase(const std::string& key) { table_.erase(key); }
    bool has(const std::string& key) { return table_.get(key) != nullptr; }
    template<class F> void forEachKey(F f) const { table_.forEachKey(f); }
};
