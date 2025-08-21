#include "AVLTree.h"

#include <iostream>
using namespace std;

AVLTree::AVLTree()
  : root(nullptr)
{
}

// This is a helper function that traverses the tree to compute the height
static int computed_height(const Node* subtree) {
  if (subtree == nullptr) return 0;
  return max(computed_height(subtree->left),computed_height(subtree->right))+1;
}

int AVLTree::balanceFactor(Node* node) {
    if (!node) return 0;
    return computed_height(node->left) - computed_height(node->right);
}

int AVLTree::balance(Node* node) {
  if (!node) return node;

    int bf = computed_height(node->left) - computed_height(node->right);

    // Left heavy
    if (bf > 1) {
        if (computed_height(node->left->right) > computed_height(node->left->left))
            node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    // Right heavy
    if (bf < -1) {
        if (computed_height(node->right->left) > computed_height(node->right->right))
            node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

static Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    // Update heights
    y->height = max(computed_height(y->left), computed_height(y->right)) + 1;
    x->height = max(computed_height(x->left), computed_height(x->right)) + 1;

    return x;
}

static Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    // Update heights
    x->height = max(computed_height(x->left), computed_height(x->right)) + 1;
    y->height = max(computed_height(y->left), computed_height(y->right)) + 1;

    return y;
}

static Node* insertNode(Node* curr, const string& key) {
    if (curr == nullptr) return new Node(key);
    if (key < curr->data) {
        curr->left = insertNode(curr->left, key);
    } else if (key > curr->data) {
        curr->right = insertNode(curr->right, key);
    } else {
        return curr;
    }
    curr->height = max(computed_height(curr->left), computed_height(curr->right)) + 1;
    return balance(curr);
}

void AVLTree::insert(const string& key) {
    root = insertNode(root, key);
}

static void printBalanceFactorsHelper(const Node* curr) {
    if (curr == nullptr) return;

    printBalanceFactorsHelper(curr->left);
    cout << curr->data << "(" << computed_height(curr->left) - computed_height(curr->right) << "), ";
    printBalanceFactorsHelper(curr->right);
}

void AVLTree::printBalanceFactors() const {
    printBalanceFactorsHelper(root);
    cout << endl;
}



// We visualize a tree as text (there are some notes about doing this with VizGraph
// but it has never been worth the effort to get that part working)
void AVLTree::visualizeTree(const Node* subtree,int indent) const {
  // Indenting some spaces
  for(int i=0;i<indent;++i) {
    cout << ' ';
  }

  if (subtree == nullptr) {
    cout << "-empty-" << endl;
  } else {
    cout << subtree->data << ' ' << '(' << (computed_height(subtree->left)-computed_height(subtree->right)) << ')' << endl;
    visualizeTree(subtree->left,indent+4);
    visualizeTree(subtree->right,indent+4);
  }
}
