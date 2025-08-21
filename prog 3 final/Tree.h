#ifndef TREE_H
#define TREE_H
#include <string>
#include "Node.h"

class Tree {
private:
    Node* root;
    //function declarations
    void deleteTree(Node* curr);
    void insert(const std::string& word, Node* curr);
    void remove(const std::string& word, Node* curr);
    void splitNode(Node* curr, const std::string& word);
    bool search(const std::string& word, Node* curr) const;

    void preOrder(Node* curr) const;
    void inOrder(Node* curr) const;
    void postOrder(Node* curr) const;

    std::string smallest(Node* curr, const std::string& word);
    std::string middle(Node* curr, const std::string& word);
    std::string largest(Node* curr, const std::string& word);

public:
    Tree();
    ~Tree(); //destructor
    Tree(const Tree&) = delete;
    Tree& operator=(const Tree&) = delete; // prevents shallow copies and creates deep ones
    //helpers
    void insert(const std::string& word);
    void remove(const std::string& word);
    bool search(const std::string& word) const;

    void preOrder() const;
    void inOrder() const;
    void postOrder() const;
};

#endif
