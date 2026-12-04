#pragma once
#include "list.h"
class Stack {
    SinglyList list_;
public:
    void push(const Text& value);
    Text pop();
    Text top() const;
};
