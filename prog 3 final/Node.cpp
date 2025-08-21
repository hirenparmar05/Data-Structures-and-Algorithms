#include "Node.h"
#include <string>

Node::Node(const std::string& value) 
    : small(value), large(""), left(nullptr), middle(nullptr), right(nullptr), parent(nullptr) {}

Node::~Node() {}

// Check if the node is a leaf
bool Node::isLeaf() const {
    return (left == nullptr && middle == nullptr && right == nullptr);
}

// Check if the node is full
bool Node::isFull() const {
    return (small != "" && large != "");
}