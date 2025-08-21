class BST{
    struct Node
    void printme(const Node* subtree) const {
        if (subtree == nullptr) return;
        printme(subtree -> left);
        std::cout << subtree -> key << ' ';
        printme(subtree -> right);
    }
    Node* remove(Node* subtree, const string& key){
        if (subtree == nullptr) return nullptr;
        if (key == subtree -> key) {
            // if the key is a leaf
            if (subtree -> left == nullptr and subtree -> right == nullptr){
                delete subtree;
                return nullptr;
            }
            //only a left child or maybe both
            if (subtree -> left != nullptr){
                Node* largest = subtree -> left;
                while(largest -> right != nullptr) largest = subtree -> right;
                //copy the largest of the left subtree
                subtree -> key = largest -> key;
                //remove the duplicate i just made
                subtree -> left remove(subtree -> left, largest -> key);
                
                return subtree;
            } else { // only right side child
                Node* smallest = subtree -> right; //still not done, need to do the same thing that i did for left side subtree
                while(smallest -> left != nullptr) smallest = subtree -> left;
            }
        
        } else if(key < subtree -> key){
            subtree -> left = remove(subtree -> left, key)
        } else { // key > subtree -> key
            subtree -> right = remove(subtree -> right, key)
        }
        return subtree;
    }
public:
    void printme() const {
        printme(root);
        std::cout << std::endl;
    }

    bool is_empty() const{
        return (root == nullptr);
    }

    void insert(const string& key){
        root = insert(root, key);
    }
    bool search(const string& key) const {
        return search(root, key);
    }
    void remove(const string& key){
        root = remove(root, key);
    }
};