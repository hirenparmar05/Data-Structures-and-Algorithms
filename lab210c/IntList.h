#pragma once

#include <iostream>

struct IntNode { //node structure
    int data;
    IntNode *prev;
    IntNode *next;
    IntNode(int data) : data(data), prev(nullptr), next(nullptr) {}
};

class IntList { 
private:
  IntNode dummyHead;
  IntNode dummyTail;

public:
  IntList()
    : dummyHead(-1), //sets dummy head and tail with -1 as value
      dummyTail(-1)
  {
    //dummy head points to dummy tail
    dummyHead.prev = nullptr;
    dummyHead.next = &dummyTail;

    //dummy tail points back at head
    dummyTail.prev = &dummyHead;
    dummyTail.next = nullptr;
  }

  ~IntList(); // destructor to delete allocated memory
  IntList(const IntList&) = delete;  // deletes copy constructor to prevent shallow copies
  IntList& operator=(const IntList&) = delete; // deletes copy constructor to prevent shallow copies


  // pushes a new node with value after dummy head at the front of the list
  void push_front(const int& value);

  // pops node after dummy head at the front of the list 
  void pop_front();

  // pushes a new node with value before dummy tail at the end of the list.
  void push_back(const int& value);

  // pops the node before dummy tail at the end of the list 
  void pop_back();

  // return if list is empty or not
  bool empty() const {return (dummyHead.next == &dummyTail);} 

  // friend function to output to the stream by a space
  friend std::ostream& operator<<(std::ostream &out, const IntList &rhs);

  // outputs list in a reverse order
  void printReverse() const;
};