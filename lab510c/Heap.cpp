#include <iostream>
#include "Heap.h"

using namespace std;

Heap::Heap() //constructor
  : numItems(0)
{
}

Heap::~Heap() { //destructor
    for (int i = 0; i < numItems; i++) {
        delete heap[i]; // clean up each object
    }
}


void Heap::enqueue(PrintJob* job) {
    if(numItems >= MAX_HEAP_SIZE){
        cout << "Heap is full. Cannot enqueue more jobs." << endl; // heap is full
        return;
    }
    heap[numItems] = job; // add the new job
    perlocateUp(numItems); // put it in right position
    numItems++; //increment number of items
}

void Heap::dequeue() {
    if (numItems == 0) return; // empty, nothing to dequeue
    delete heap[0]; // delete highest priority job
    heap[0] = heap[numItems - 1]; // set root to last job
    numItems--; // decrement the size
    perlocateDown(0); // put in right position
}

PrintJob* Heap::highest() {
    if (numItems == 0) return nullptr; // returns nulltpr if empty
    return heap[0]; // returns the highest priority job
}

void Heap::print() const {
    if(numItems > 0) {
        // print highest priority job
        cout << "Priority: " << heap[0]->getPriority() << ", Job Number: " << heap[0]->getJobNumber() << ", Number of Pages: " << heap[0]->getPages() << endl; 
    }
}

void Heap::perlocateUp(int index){
    //to find parent = (left or right-1)/2
    while(index > 0){
        int parent = (index-1)/2; //define parent
        if (heap[index] -> getPriority() <= heap[parent] -> getPriority()){ // base case
            return;
        }
        swap(heap[index], heap[parent]);
        index = parent; // sets new index to parent
    }
}

void Heap::perlocateDown(int index){
    //left child = i*2+1
    //right child = i*2+2
    while (index < numItems) { //boundary check
        int leftChild = index * 2 + 1;
        int rightChild = index * 2 + 2;
        int largest = index;

        if (leftChild < numItems && heap[leftChild]->getPriority() > heap[largest]->getPriority()) { // index checking and see if leftchild is greater than index
            largest = leftChild; //left is larger
        }
        if (rightChild < numItems && heap[rightChild]->getPriority() > heap[largest]->getPriority()) { // index checking and see if rightchild is greater than index
            largest = rightChild; // right is larger
        }
        if (largest == index) { // base case
            break;
        }
        swap(heap[index], heap[largest]); //swap positions
        index = largest;
    }
}



