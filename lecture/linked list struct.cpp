#include <iostream>
using std::cout;
using std::string;

class Stack {
    struct Node{
        string payload;
        Node* next;
        Node(const string& payload) : payload(payload), next(nullptr){}
    };

    Node* head = nullptr
public:
    Stack() {}

    void push(const string& element){ // do i want to copy or reference it // do i want to change it 
        Node* newNode = new Node(element);
        newNode -> next = head;
        head = newNode;
    }
    void pop(){ // not const because you are changing the stack
        if (head == nullptr) throw runtime_error("underflow");
        Node* temp = head 
        head = head -> next
        delete temp;
    }
    string& top (){
        return head -> payload;
    }
    const string& top() const{
        return head -> payload;
    }
    bool is_empty(){
        return(head == nullptr);
    }

}
//create a stack will be a question on the quiz

//need destructor

int main(){
    return 0;
    Stack S;
    S.push("a");
    S.push("b");
    S.push("c");
    if(S.is_empty()){
        cout << "empty\n";
    } else {
        cout << "got stuff\n";
    }
    while(!S.is_empty()){
        cout << S.top() << "\n"
        S.pop()
    }
    try {
        S.pop;
    } catch(const{} // fix this
    }

    return 0;
}

//quiz prairelogin opens tmr at 8 am
