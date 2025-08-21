#include <iostream>
using std::cout;
using std::string;

class Stack {
    static constexpr int MAXSIZE = 10; // constexpr is like const but with special ability, look it up

    int size;
    string array[MAXSIZE];
public:
    Stack() : size(0) {}
    bool is_empty() const{
        return (size == 0);
    }
    void push(const string& element){ // do i want to copy or reference it // do i want to change it 
        if (size == MAXSIZE){
            resize();
        }
        array[size++] = element; // uses old size value and when its done, increments // does not work if its ++size since it will increment first and then try to run the code
    }
    void pop(){ // not const because you are changing the stack
        //fail?
        if (size == 0){
            throw runtime_error("cannot pop empty stack");
        }
        --size;
    }
    string& top (){
        if (size == 0){
            throw runtime_error("cannot pop empty stack");
        }
        return array[size-1];
    }
    const string& top() const{
        if (size == 0){
            throw runtime_error("cannot pop empty stack");
        }
        return array[size-1];
    }

}

// need resize function

//create a stack will be a question on the quiz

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


//big o of push is o(1) bounded by constant
// why is push o(1) -> because there is a constant number of times that the code runs 2 operations
//all functions of this stack are o(1)

//q for big o of push with resize: on average i have a constant number of operations, most of the times i will be doing 2 operations




