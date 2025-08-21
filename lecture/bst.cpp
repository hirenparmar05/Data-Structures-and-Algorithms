#include <iostream>
#include <string>

using std::cout;
using std::string;

class BST {
    struct Node {
        string key;
        Node* left;
        Node* right;
        Node(const string& key): key(key), left(nullptr), right(nullptr){}
    };
    Node* root = nullptr;

    Node* insert(const Node* subtree, const string& key){
        if (subtree == nullptr){
            return new Node(key);
        }
        if (key == subtree -> key) return subtree;
        if (key < subtree -> key){
            subtree -> left = insert(subtree -> left, key);
            return subtree;
        }
        subtree -> right = insert(subtree -> right, key);
        return subtree;
    }

    bool search(const string& key,  const Node* subtree) const { //const Node* because i have a const method
        if (subtree == nullptr) return false; // if empty, dont have it
        if (key == subtree -> key) return true; // if key is found return true
        if (key < subtree -> key) return search(subtree -> left, key); // if key is smaller than subtree's key then go down to left 
        return search(subtree -> right, key); // if all else fails above, tests the right key and goes down right
    }

    public: 
        bool is_empty() const {
            return (root == nullptr);
        }

        void insert(const string& key){
            root = insert(root,key);
        }

        bool search(const string& key) const {
            return search(root, key);
        }


};

