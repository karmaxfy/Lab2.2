#include "cache.h"

Cache::Cache(std::size_t limit) : limit_(limit) {}

int Cache::get(const std::string& key) {
    auto entry = index_.get(key);
    if (!entry) return -1;
    order_.moveToBack(entry->node);
    return entry->value;
}

void Cache::set(const std::string& key, int value) {
    if (!limit_) return;
    if (auto entry = index_.get(key)) {
        entry->value = value;
        order_.moveToBack(entry->node);
        return;
    }
    if (index_.size() == limit_) index_.erase(order_.pop_front());
    auto node = order_.appendNode(key);
    index_.put(key, Entry{node, value});
}
