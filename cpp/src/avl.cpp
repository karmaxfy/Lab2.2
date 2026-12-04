#include "avl.h"
#include "queue.h"
#include <stdexcept>

AVLTree::~AVLTree() {
    clear();
}

int AVLTree::height(const Node* node) {
    return node == nullptr ? 0 : node->height;
}

void AVLTree::update(Node* node) {
    int left = height(node->left), right = height(node->right);
    node->height = 1 + (left > right ? left : right);
}

int AVLTree::factor(const Node* node) {
    return height(node->left) - height(node->right);
}

AVLTree::Node* AVLTree::rotateLeft(Node* node) {
    Node* top = node->right;
    node->right = top->left;
    top->left = node;
    update(node);
    update(top);
    return top;
}

AVLTree::Node* AVLTree::rotateRight(Node* node) {
    Node* top = node->left;
    node->left = top->right;
    top->right = node;
    update(node);
    update(top);
    return top;
}

AVLTree::Node* AVLTree::balance(Node* node) {
    update(node);

    if (factor(node) > 1) {
        if (factor(node->left) < 0) {
            node->left = rotateLeft(node->left);
        }
        return rotateRight(node);
    }

    if (factor(node) < -1) {
        if (factor(node->right) > 0) {
            node->right = rotateRight(node->right);
        }
        return rotateLeft(node);
    }

    return node;
}

AVLTree::Node* AVLTree::add(Node* node, int value, bool& inserted) {
    if (node == nullptr) {
        inserted = true;
        return new Node{value};
    }
    if (value == node->value) {
        return node;
    }
    if (value < node->value) {
        node->left = add(node->left, value, inserted);
    }
    if (value > node->value) {
        node->right = add(node->right, value, inserted);
    }
    return balance(node);
}

bool AVLTree::insert(int value) {
    bool inserted = false;
    root_ = add(root_, value, inserted);
    return inserted;
}

void AVLTree::destroy(Node* node) {
    if (node == nullptr) {
        return;
    }
    destroy(node->left);
    destroy(node->right);
    delete node;
}

void AVLTree::clear() {
    destroy(root_);
    root_ = nullptr;
}

Array<int> AVLTree::zigzag() const {
    Array<int> result;
    if (!root_) return result;
    LinkedQueue<const Node*> queue;
    queue.push(root_);
    bool reverse = false;
    while (queue.size()) {
        const auto width = queue.size();
        const auto start = result.size();
        for (std::size_t i = 0; i < width; ++i) {
            const Node* node = queue.pop();
            result.push(node->value);
            if (node->left) queue.push(node->left);
            if (node->right) queue.push(node->right);
        }
        if (reverse) {
            for (std::size_t i = 0; i < width / 2; ++i)
                result.swapItems(start + i, start + width - 1 - i);
        }
        reverse = !reverse;
    }
    return result;
}
