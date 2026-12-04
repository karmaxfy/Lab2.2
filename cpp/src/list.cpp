#include "list.h"
#include <stdexcept>

SinglyList::~SinglyList() {
    while (head_ != nullptr) {
        Node* old = head_;
        head_ = head_->next;
        delete old;
    }
}

void SinglyList::push_front(const Text& value) {
    Node* node = new Node{value, head_};
    head_ = node;
    if (tail_ == nullptr) {
        tail_ = node;
    }
    ++size_;
}

Text SinglyList::pop_front() {
    if (head_ == nullptr) {
        throw std::runtime_error("список пуст");
    }
    Node* old = head_;
    Text value = old->value;
    head_ = head_->next;
    if (head_ == nullptr) {
        tail_ = nullptr;
    }
    delete old;
    --size_;
    return value;
}

Text SinglyList::get(std::size_t index) const {
    Node* node = head_;
    for (std::size_t i = 0; i < index && node != nullptr; ++i) {
        node = node->next;
    }
    if (node == nullptr) {
        throw std::out_of_range("индекс вне диапазона");
    }
    return node->value;
}
