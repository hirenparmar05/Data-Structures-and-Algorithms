#include <exception>
#include <iostream>
#include <vector>

using namespace std;

vector<char> createVector() { //creates a vector with chars of random size 
  unsigned int vecSize = rand() % 26; 
  char c = 'a';
  vector<char> vals;
  for(unsigned i = 0; i < vecSize; i++) // adds chars to random sized vector with size below 26
    {
      vals.push_back(c);
      c++;
    }
  return vals;
}

template <typename T>
unsigned min_index(const vector<T> &vals, unsigned index) { // function to find index of smallest value
  if (index >= vals.size()){ // if index is out of range
    throw runtime_error("index out of bounds");
  } 
  //iterate through index to the end and find the minimum value
  unsigned minIndex = index;
  for (unsigned i = index + 1; i < vals.size(); ++i) {
    if (vals[i] < vals[minIndex]){
      minIndex = i;
    }
  }
  return minIndex; // returns index
}

template <typename T>
void selection_sort(vector<T> &vals) {
  // need to iterate through the list, calling min_index to switch index's
  if(vals.size() <= 1){ // the vector is already sorted if there is only 0 or 1 elements
    return;
  }
  for (unsigned i = 0; i < vals.size() - 1; ++i){
    unsigned min = min_index(vals, i); // find index of smallest value
    if(min != i){ //swap condition if min is not i
      T tempValue = vals[i]; // temp var for swapping
      vals[i] = vals[min];
      vals[min] = tempValue;
    }
  }
}

template<typename T>
T getElement(const vector<T>& vals, int index) {
  if(index < 0 or static_cast<unsigned>(index) >= vals.size()){ // ensures that index is in bounds
    throw out_of_range("out of range exception occured");
  }
  return vals.at(index); // returns value at index
}

int main() {
  // Seeding the random number generator so we get a different run every time.
  srand(time(0));

  // Fill in a vector of some random size with some random characters
  vector<char> vals = createVector();
  int numOfRuns = 10;
  while(--numOfRuns >= 0){
    cout << "Enter a number: " << endl;
    int index;
    if (not (cin >> index)) {
      throw runtime_error("could not read the index");
    }
    //try-catch block
    try{
      char curChar = getElement(vals,index);
      cout << "Element located at " << index << ": is " << curChar << endl;
    }
    catch (const out_of_range& excpt) {
      cout << excpt.what() << endl; // prints the throw message of the out of range error
    }

  }
  //testing selection_sort
  selection_sort(vals);

  

  return 0;
}
