#ifndef NODE_H
#define NODE_H

#include <string>

class Node {
    friend class Tree;
private:
    std::string small;
    std::string large;
    Node* left;
    Node* middle;
    Node* right;
    Node* parent;

public:
    Node(const std::string& value);
    ~Node();
    // extra functions
    bool isLeaf() const;
    bool isFull() const;
};

#endif