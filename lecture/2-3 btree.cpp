class TwoThree {
    struct Node{
        Node* left;
        Node* mid;
        Node* right;
        Node* parent;
        string low;
        string high; 
        string count;
    }
    void stealFromLeftSibling(Node* curr, Node* left){
        Node* parent = curr->parent;
        curr->low = parent ->low;
        curr->count =1;
        //curr->right = nullptr;
        parent->low = left->high;
        left->count = 1;
    }

    Node* findRightSibling(Node* curr){
        if(curr==nullptr) return nullptr;
        if(curr->parent == nullptr) return nullptr; // root?
    }
    Node* parent = curr->parent;
    if(curr==parent->left){
        return parent->mid;
    } else if (curr==parent->mid){
        return parent->right;
    } else {
        return nullptr;
    }
}