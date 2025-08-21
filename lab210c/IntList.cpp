#include "IntList.h"

#include <iostream>
#include <exception>

using std::ostream;
using std:: cout;


ostream & operator<<(ostream &out, const IntList &rhs) { //takes in output stream and rhs which we want to print
  IntNode* current = rhs.dummyHead.next; // not -> because using reference so it would be .next instead
  while(current != &rhs.dummyTail){
    out << current -> data;
    if(current -> next != &rhs.dummyTail){
      out << " ";
    }
    current = current -> next; //traverses list
  }
  return out;
}

IntList::~IntList() {
  IntNode* current = dummyHead.next; //traverse list and create victim to delete
  while(current != &dummyTail){
    IntNode* victim = current; // victim will become current after every iteration
    current = current -> next; //traverses list
    delete victim;
  }

}

void IntList::push_front(const int& value) { // need to set new node storing value to dummyhead next and set previous off new node to dummyhead
  IntNode* newNode = new IntNode(value);
  newNode -> next = dummyHead.next; // change new node's next to dummyhead next
  newNode -> prev = &dummyHead; // sets new node's prev to dummyhead
  dummyHead.next -> prev = newNode; // changes node next to dummyhead to new node
  dummyHead.next = newNode; // changes new node to dummyhead next
}

void IntList::pop_front() { // if empty do nothing, else set a node to dummyhead next and delete 
  if(dummyHead.next == &dummyTail){ //edge case check for empty list
    return;
  }
  IntNode* victim = dummyHead.next; //create victim to hold old position to delete
  dummyHead.next = victim -> next;
  victim -> next -> prev = &dummyHead;
  delete victim;
}

void IntList::push_back(const int& value) { //creates new node in between last node and dummytail  
  IntNode* newNode = new IntNode(value); 
  newNode -> next = &dummyTail;
  newNode -> prev = dummyTail.prev;
  dummyTail.prev -> next = newNode; //dummy tails prev next is the new node
  dummyTail.prev = newNode;
}

void IntList::pop_back() { // need to delete the node behind dummytail
  if(dummyHead.next == &dummyTail){
    return;
  }
  IntNode* victim = dummyTail.prev;
  dummyTail.prev = victim -> prev; 
  victim -> prev -> next = &dummyTail; //create victim to hold old position to delete
  delete victim;
}


void IntList::printReverse() const { // start at dummytail's prev and traverse list while printing
  IntNode* current = dummyTail.prev;
  while (current != &dummyHead){
    cout << current->data;
    if (current -> prev != &dummyHead){  // checks next node for spacing 
      cout << " ";
    }
    current = current -> prev;
  }
}
