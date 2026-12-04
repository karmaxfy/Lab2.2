#pragma once
#include <cstddef>
#include <stdexcept>
template<class T> class LinkedQueue {
    struct Node { T value; Node* next = nullptr; };
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;
public:
    LinkedQueue() = default;
    LinkedQueue(const LinkedQueue&) = delete;
    LinkedQueue& operator=(const LinkedQueue&) = delete;
    ~LinkedQueue() { while (head_) pop(); }
    void push(T value) {
        auto* node = new Node{value};
        if (tail_) tail_->next = node;
        else head_ = node;
        tail_ = node;
        ++size_;
    }
    T pop() {
        if (!head_) throw std::runtime_error("очередь пуста");
        auto* node = head_;
        T value = node->value;
        head_ = node->next;
        if (!head_) tail_ = nullptr;
        delete node;
        --size_;
        return value;
    }
    std::size_t size() const { return size_; }
};
