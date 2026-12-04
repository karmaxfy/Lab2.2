#include "dlist.h"
#include <stdexcept>

DoublyList::~DoublyList() {
    while (head_ != nullptr) {
        Node* old = head_;
        head_ = head_->next;
        delete old;
    }
}

DoublyList::Node* DoublyList::appendNode(const Text& value) {
    Node* node = new Node{value, tail_, nullptr};
    if (tail_ != nullptr) {
        tail_->next = node;
    }
    if (head_ == nullptr) {
        head_ = node;
    }
    tail_ = node;
    return node;
}

void DoublyList::moveToBack(Node* node) {
    if (node == tail_) return;
    if (node->prev) node->prev->next = node->next;
    else head_ = node->next;
    node->next->prev = node->prev;
    node->prev = tail_;
    node->next = nullptr;
    tail_->next = node;
    tail_ = node;
}

Text DoublyList::unlink(Node* node) {
    Text value = node->value;
    if (node->prev != nullptr) {
        node->prev->next = node->next;
    }
    if (node->next != nullptr) {
        node->next->prev = node->prev;
    }
    if (head_ == node) {
        head_ = node->next;
    }
    if (tail_ == node) {
        tail_ = node->prev;
    }
    delete node;
    return value;
}

Text DoublyList::pop_front() {
    if (head_ == nullptr) {
        throw std::runtime_error("список пуст");
    }
    return unlink(head_);
}
