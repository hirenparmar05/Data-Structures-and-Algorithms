#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

struct Node {
    string payload;
    Node* next;
    
    Node(const string& data) : payload(data), next(nullptr) {} //constructor for node
    Node(const Node&) = delete;  // Delete copy constructor
    Node& operator=(const Node&) = delete;  // Delete assignment operator
};

Node* newNode(string payload) {
    return new Node(payload); // creates new node object 

    
}

Node* loadGame(int n, vector<string> names) { // creates a circular linked list from names
    Node* head = nullptr;
    Node* prev = nullptr;
    string name;

    for (int i = 0; i < n; ++i) { // loop through names
        name = names.at(i);
        if (head == nullptr) {
            head = newNode(name); // initialize head specially
            prev = head;
        } else {
            prev -> next = newNode(name); // create new node
            prev = prev -> next; // update prev
        }
    }

    if (prev != nullptr) {
        prev -> next = head; // make circular
    }
    return head;
}

void printList(Node* start) {
    if (start == nullptr){
       return;  //list is empty then exit
    }
    Node* curr = start; 
    Node* tempNode = start; //stores start node

    while (curr != nullptr) { //
        cout << curr->payload << endl;
        curr = curr->next;
        if (curr == tempNode) { // when we reach the start again
            break;  // breaks the loop
        }
    }
}

Node* runGame(Node* start, int k) { // josephus w circular list, k = num skips
    if(start == nullptr){
       return nullptr;
    }
    Node* curr = start;
    Node* prev = nullptr; 
    if(curr -> next == curr){ //edge case for 1 node
        delete curr; //frees memory
       return curr;
    }
    while (curr -> next != curr) { // exit condition, last person standing
        prev = curr;
        for (int i = 0; i < k; ++i) { // find kth node
          prev = curr; //sets prev
          curr = curr -> next;
        }

        prev -> next = curr -> next; // delete kth node
        delete curr; //free memory of kth node
        curr = prev -> next; //moves curr
    }

    return curr; // last person standing
}

/* Driver program to test above functions */
int main() {
    int n=1, k=1; // n = num names; k = num skips (minus 1)
    string name;
    vector<string> names;

    // get inputs
    cin >> n >> k;
    if (n <= 0) { //edge case
        throw runtime_error("Names must be greater than 0");
    }
    if (k < 0) {
        throw runtime_error("Skips cannot be negative.");
    }
    while (cin >> name && name != ".") { names.push_back(name); } // EOF or . ends input

    // initializes and runs game with names
    Node* startPerson = loadGame(n, names);
    Node* lastPerson = runGame(startPerson, k); //runs game and determines last person
    if (lastPerson != nullptr) {
        cout << lastPerson->payload << " wins!" << endl;
    } else {
        cout << "error: null game" << endl;
    }
    delete lastPerson; //frees up memory
    return 0;
}


