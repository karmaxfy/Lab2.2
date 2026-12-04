#pragma once
#include "text.h"
#include <cstddef>
class SinglyList {
    struct Node { Text value; Node* next = nullptr; };
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;
public:
    SinglyList() = default;
    SinglyList(const SinglyList&) = delete;
    SinglyList& operator=(const SinglyList&) = delete;
    ~SinglyList();
    void push_front(const Text& value);
    Text pop_front();
    Text get(std::size_t index) const;
};
