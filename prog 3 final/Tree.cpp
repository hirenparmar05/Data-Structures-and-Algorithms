#include "Tree.h"
#include <iostream>

using namespace std;

Tree::Tree() { // constructor
    root = nullptr; 
}

Tree::~Tree() { // destructor
    deleteTree(root); 
}

void Tree::deleteTree(Node* curr) {
    if (curr == nullptr) return; 
    deleteTree(curr->left); // delete left child
    deleteTree(curr->middle); // delete middle child
    deleteTree(curr->right); // delete right child
    delete curr; // free curr memory
}

void Tree::insert(const string& word) {
    if (root == nullptr) {
        root = new Node(word); // create new root node
        return; 
    }
    insert(word, root); // call helper
}

void Tree::insert(const string& word, Node* curr) {
    if (!curr->isLeaf()) { 
        if (word < curr->small) {
            return insert(word, curr->left); // insert in left 
        }
        if (word > curr->large && curr->right != nullptr) {
            return insert(word, curr->right); // insert in right 
        } else {
            return insert(word, curr->middle); // insert in middle
        }
    }
    if (curr->large == "" && curr->isLeaf()) { // check if there is space 
        if (word < curr->small) { // if its smaller key
            curr->large = curr->small;
            curr->small = word; // set new small
            return;
        }
        curr->large = word; // set new large
        return;
    } else if (curr->isFull() && curr->isLeaf()) { // split if full
        splitNode(curr, word); 
    }
}

void Tree::splitNode(Node* curr, const string& word) {
    string left = smallest(curr, word); // find left 
    string mid = middle(curr, word); // find middle 
    string right = largest(curr, word); // find right 

    if (curr == root && root->left == nullptr) { // check if current node is root
        curr->small = left;
        curr->large = "";
        root = new Node(mid); // create new root
        root->left = curr; // set curr as left child
        curr->parent = root; // set parent of curr
        root->middle = new Node(right); // set middle child
        root->middle->parent = root;
    } else if (curr->left == nullptr) { 
        Node* parent = curr->parent;
        if (curr->parent->large == "" && curr == parent->left) {
            parent->small = mid; // update smalls parent
            parent->right = new Node(parent->middle->small); // set new right child
            parent->right->parent = parent;
            parent->middle->small = right;
            curr->small = left; // update curr small
            curr->large = "";
        } else if (curr->parent->large == "" && curr == parent->middle) {
            curr->parent->right = new Node(right); // set new right child
            curr->parent->right->parent = curr->parent;
            curr->small = left; // update curr small
            curr->large = "";
        } else {
            curr->small = left; // update curr small
            curr->large = right; // update curr large
            splitNode(curr->parent, mid); // split parent
        }
    }
}
void Tree::remove(const string& word) {
    if (!search(word)) return; // check if word exists
    remove(word, root); 
}
void Tree::remove(const string& word, Node* curr) {
    if (word < curr->small && curr->left != nullptr) {
        remove(word, curr->left); // search left subtree
    } else if (word > curr->large && curr->right != nullptr) { 
        remove(word, curr->right); // search right subtree
    } else if (word > curr->small && curr->middle != nullptr) {
        remove(word, curr->middle); // search middle subtree
    }
    if (word == curr->small) {
        if (curr->isLeaf() && curr != root) { // if a leaf and not root
            if (curr->isFull()) {
                curr->small = curr->large; // set small to large
                curr->large = ""; // clear large
            } else {
                Node* parent = curr->parent; 
                if (parent->left == curr) { // left child check case
                    string middleCopy = parent->middle->small; // copy middle
                    delete parent->middle; // delete middle
                    parent->middle = nullptr; 
                    delete curr; // delete current
                    parent->left = nullptr; 
                    parent->large = middleCopy; // update large
                    return;
                }
                else if (parent->middle == curr) { // mid child check case
                    string leftCopy = parent->left->small;  // copy left
                    delete parent->left; // delete left
                    parent->left = nullptr;
                    parent->middle = nullptr;
                    delete curr; // delete curr
                    parent->large = parent->small; // update large
                    parent->small = leftCopy; // update small
                    return;
                }
                else if (parent->right == curr) { // right child check case
                    string copyLeft = parent->left->small; // copy left
                    delete parent->left; // delete left
                    parent->left = nullptr; // set left and right to null
                    parent->right = nullptr;
                    delete curr; 
                    parent->large = parent->small; // update large and small
                    parent->small = copyLeft;
                    return;
                }
            }
        } else {
            if (curr->isLeaf()) {
                if (curr->isFull()) { 
                    if (word == curr->large) {
                        curr->large = ""; // clear large
                    } else if (word == curr->small) { // small remove case
                        curr->small = curr->large; // update small
                        curr->large = "";
                    }
                } else { // delete node
                    delete curr;
                    root = nullptr; // clear root
                }
            } else { // root node with children removal
                curr->small = curr->left->small; // update small
                curr->large = curr->middle->small; // update large
                delete curr->left; // delete left and middle
                delete curr->middle;
                curr->left = nullptr; // clear left and middle
                curr->middle = nullptr;
            }
        }
    } else if (word == curr->large) {
        curr->large = ""; // clears large
    }
}

bool Tree::search(const string& word) const {
    if (root == nullptr) {
        return false; // check if root exists
    }
    return search(word, root);
}

bool Tree::search(const string& word, Node* curr) const {
    if (word == curr->small || word == curr->large) return true; // if word is found
    if (word < curr->small && curr->left != nullptr) return search(word, curr->left); // searchs left
    if (word > curr->small && (word < curr->large || (curr->right == nullptr))) {
        return search(word, curr->middle); // searchs middle
    } else {
        return search(word, curr->right); // searchs right
    }
}

void Tree::preOrder() const {
    preOrder(root); // call helper
    cout << endl; 
}

void Tree::preOrder(Node* curr) const {
    if (curr == nullptr) return; 
    cout << curr->small << ", "; // print smallest key
    preOrder(curr->left); // traverse left child
    if (curr->large != "") cout << curr->large << ", "; // print large key
    preOrder(curr->middle); // traverse middle child
    preOrder(curr->right); // traverse right child
}

void Tree::inOrder() const {
    inOrder(root); // call helper 
    cout << endl; 
}

void Tree::inOrder(Node* curr) const {
    if (curr == nullptr) return;
    inOrder(curr->left); // traverse left child
    cout << curr->small << ", "; // print smallest key
    inOrder(curr->middle); // traverse middle child
    if (curr->large != "") cout << curr->large << ", "; // print large key
    inOrder(curr->right); // traverse right child
}

void Tree::postOrder() const {
    postOrder(root); // call helper 
    cout << endl; 
}

void Tree::postOrder(Node* curr) const {
    if (curr == nullptr) return; 
    postOrder(curr->left); // traverse left child
    postOrder(curr->middle); // traverse middle child
    cout << curr->small << ", "; // print smallest key
    postOrder(curr->right); // traverse right child
    if (curr->large != "") cout << curr->large << ", "; // print large key
}

string Tree::middle(Node* curr, const string& word) {
    string small = curr->small; // get smallest 
    string large = curr->large; // get largest 
    if ((small < large && small > word) || (small > large && small < word)) { // finds smallest key
        return small; 
    }
    if ((large < small && large > word) || (large > small && large < word)) { // finds largest key
        return large; 
    } else {
        return word;
    }
}

string Tree::smallest(Node* curr, const string& word) {
    string small = curr->small; // get smallest 
    string large = curr->large; // get largest 
    if (small < large && small < word) return small; // finds smallest key
    if (large < small && large < word) return large; // finds largest key
    return word; 
}

string Tree::largest(Node* curr, const string& word) {
    string small = curr->small; // get smallest 
    string large = curr->large; // get largest 
    if (small > large && small > word) return small; // finds smallest key
    if (large > small && large > word) return large; // finds largest key
    return word; 
}