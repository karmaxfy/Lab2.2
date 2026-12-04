#pragma once
#include "text.h"
class DoublyList {
public:
    struct Node { Text value; Node* prev = nullptr; Node* next = nullptr; };
    DoublyList() = default;
    DoublyList(const DoublyList&) = delete;
    DoublyList& operator=(const DoublyList&) = delete;
    ~DoublyList();
    Node* appendNode(const Text& value);
    void moveToBack(Node* node);
    Text pop_front();
private:
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    Text unlink(Node* node);
};
