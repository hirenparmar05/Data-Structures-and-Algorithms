#pragma once
#include <stdexcept>
#include <string>


using std::overflow_error;
using std::runtime_error;
using std::underflow_error;
using std::out_of_range;
using std::string;

template<typename T>
class stack {
  static constexpr unsigned MAX_SIZE = 20;
  T* data;
  int size;
  
  
  
public:
  stack() : data(new T[MAX_SIZE]) ,size(0){} // initialize new array and size
  ~stack() {
    delete[] data; // clean up allocated memory
  }
  stack(const stack&) = delete;
  stack& operator = (const stack&) = delete; // prevents shallow copies and creates deep ones

  void push(const T& value) { // pushes to end of list
    if(size >= MAX_SIZE){
      throw overflow_error("Called push on full stack.");
    }
    data[size++] = value; // assigns value to size index and then increments it
  }

  // returns true if the stack is empty otherwise it returns false
  bool empty() const { 
    return (size == 0); 
  }

  void pop() { // pop the end of list
    if (empty()){
      throw out_of_range("Called pop on empty stack.");
    }
    --size; // decrements size 
  } 

  void pop_two() { // pops last two elements 
    if (empty()){ // empty array
      throw out_of_range("Called pop_two on empty stack.");
    } else if (size == 1){ // 1 element in array
      throw out_of_range("Called pop_two on a stack of size 1.");
    } else {
      size -= 2; //decrement size by 2
    }
  }

  T& top(){ // returns last element in array
    if (empty()){ 
      throw underflow_error("Called top on empty stack.");
    }
    return data[size-1]; // size - 1 because size is 1 greater than index
  }
  const T& top() const { // const version of top
    if (empty()){
      throw underflow_error("Called top on empty stack.");
    }
    return data[size-1];
  }
};
