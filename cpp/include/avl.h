#pragma once
#include "array.h"
class AVLTree {
    struct Node {
        int value;
        int height = 1;
        Node* left = nullptr;
        Node* right = nullptr;
    };
    Node* root_ = nullptr;
    int height(const Node* node);
    void update(Node* node);
    int factor(const Node* node);
    Node* rotateLeft(Node* node);
    Node* rotateRight(Node* node);
    Node* balance(Node* node);
    Node* add(Node* node, int value, bool& inserted);
    void destroy(Node* node);
public:
    AVLTree() = default;
    ~AVLTree();
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;
    bool insert(int value);
    void clear();
    Array<int> zigzag() const;
};
