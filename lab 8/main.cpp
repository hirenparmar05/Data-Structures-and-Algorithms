#include <iostream>
#include "IntList.h"
using namespace std;

int main() {
    IntList list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    list.push_front(5);
    list.pop_front(); 
    list.pop_back();  
    list.printReverse(); 
    return 0;
}