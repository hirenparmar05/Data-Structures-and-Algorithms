#include <iostream>
#include <sstream>
#include <stack>

#include "arithmeticExpression.h"

using namespace std;

arithmeticExpression::arithmeticExpression(const string& expression) // constructor
  : infixExpression(expression),
    root(nullptr)
{
}
arithmeticExpression::~arithmeticExpression() { // destructor
    // calls to recursive function
    deleteTree(root);
}

// recursive function to delete the tree nodes
void arithmeticExpression::deleteTree(TreeNode* node) {
    if (node != nullptr) {
        deleteTree(node->left); // delete left subtree
        deleteTree(node->right); // delete right subtree
        delete node; // delete current node
    }
}


int arithmeticExpression::priority(char op) { // determine priority of operators
    int priority = 0;
    if (op == '(') {
        priority =  3;
    }
    else if (op == '*' || op == '/') {
        priority = 2;
    }
    else if (op == '+' || op == '-') {
        priority = 1;
    }
    return priority;
}

string arithmeticExpression::infix_to_postfix() const { // converts and returns postfix expression
    stack<char> s;
    ostringstream oss;
    char c;
    for(unsigned i = 0; i< infixExpression.size();++i) {
        c = infixExpression.at(i);
        if (c == ' ') {
            continue;
        }
        if (c == '+' || c == '-' || c == '*' || c == '/' || c == '(' || c == ')') { //c is an operator
            if ( c == '(') {
                s.push(c);
            }
            else if (c == ')') {
                while(s.top() != '(') {
                    oss << s.top();
                    s.pop();
                }
                s.pop();
            }
            else{
                while(!s.empty() && priority(c) <= priority(s.top())) {
                    if (s.top() == '(') {
                        break;
                    }
                    oss << s.top();
                    s.pop();
                }
                s.push(c);
            }
        }
        else{ //c is an operand
            oss << c;
        }
    }
    while(!s.empty()) {
        oss << s.top();
        s.pop();
    }
    return oss.str();
}

void arithmeticExpression::buildTree(){ // builds expression tree from postfix notation
    string postfix = infix_to_postfix();
    stack<TreeNode*> s;
    for(char c: postfix){ // iterate through each character in postfix
        if (c == '+' or c == '-' or c == '*' or c == '/') { // if c is an operator
            // pop nodes that the operator will be used on
            TreeNode* right = s.top();
            s.pop();
            TreeNode* left = s.top();
            s.pop();
            // create a new tree node with operator and push it back
            TreeNode* node = new TreeNode(c, c);
            node->left = left;
            node->right = right;
            s.push(node);
        } else { // c is an operand
            s.push(new TreeNode(c, c));
        }
    }
    root = s.top();
}
// in order (infix)
void arithmeticExpression::infix() const{
    infix(root); // calls recursive function 
}
void arithmeticExpression::infix(TreeNode* node) const{ // recursive function 
    if (node != nullptr){
        if(node->left != nullptr or node->right != nullptr){ // if node has children
            cout << "("; 
        }
        infix(node->left); // traverse left tree
        cout << node->key;
        infix(node->right); // traverse right tree
        if(node->left != nullptr or node->right != nullptr){ // if node has children
            cout << ")";
        }
    }
}
// pre order (prefix)
void arithmeticExpression::prefix() const{
    prefix(root);
}

void arithmeticExpression::prefix(TreeNode* node) const{ // prints key then left subtree and then right subtree
    if (node != nullptr) {
        cout << node->key;
        prefix(node->left);
        prefix(node->right);
    }
}

// post order (postfix)
void arithmeticExpression::postfix() const{
    postfix(root);
}

void arithmeticExpression::postfix(TreeNode* node) const{ // prints left subtree then right subtree then key
    if (node != nullptr) {
        postfix(node->left);
        postfix(node->right);
        cout << node->key;
    }
}
