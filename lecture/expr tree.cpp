#include<stack>
#include "TreeNode.h"

Tree* build_tree(const std::string& reverse_polish) {
    std::stack<Tree*> S;

    for(char c:reverse_polish){
        if(c == '+' or c == '-' or ...){
            Tree* left = S.top(); S.pop();
            Tree* right = S.top(); S.pop();
            Tree* op = new Node(c);
            op->left = left;
            op->right = right;
            S.push(op);
        } else {
            Tree*leaf = new Node(c);
            S.push(leaf);
        }

    }
    //the full tree is the only thing in the stack
    return S.top();
}