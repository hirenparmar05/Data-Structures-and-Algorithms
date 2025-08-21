//on the final. he will ask to write a stack/queue from scratch // stack with an aray //stack with a linked list // queue with an array // queue with a linked list
//all functions are O(1), if you have a function that is O(N)

//for a linked list, it is easier to pop from the head since you just have to move to next so tail will be push and head will pop

//double ended queue is a deque ~ a doubly linked list where you can push and pop from both sides

Class Queue {
public:
int first;
int size;

    void resize(){ // should be a private function
        string* copy = new string[maxsize*2]; // cant copy one to one array since it will be in wrong order
        for(int i = 0; i <size; ++i){
            copy[i] = array[(first + i)%maxsize]
        }
        delete[] array;
        maxsize = maxsize*2
        array = copy;
        first = 0;
    }

    Queue(int maxsize = 10) : maxsize(maxsize), array(new string [maxsize]), first(0), size(0){}
    string Show() const{
        return q2string(array, first, size, maxsize);
    }
    void push(const string& element) {
        if(size == maxsize){
            resize(); // even with resize function, push is still O(1) since there is still a bounded amount of commands
        }

            array[(first + size)%maxsize] = element;
            size++;
    }
    void pop(){
        first = (first+1)%maxsize; // think of modulo as a portal to the front of the array if it reaches the end of array
        --size
    }
    bool is_empty() const{
        return(size == 0);
    }
    string& front(){
        if (size == 0){
            throw std::runtime_error("no front")
        }
        return array[first];
    }
    const string& front() const { //
        if (size == 0){
            throw std::runtime_error("no front")
        }
        return array[first];
    }
}

