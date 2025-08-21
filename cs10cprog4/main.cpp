#include <iostream>
#include <string>
#include "Jug.h"

int main() {
    // test cases
    
    // example 1
    {
        std::string solution;
        Jug jug(3, 5, 4, 1, 1, 1, 1, 1, 1);
        int result = jug.solve(solution);
    }

    // example 2
    {
        std::string solution;
        Jug jug(2, 7, 4, 3, 2, 2, 3, 1, 1);
        int result = jug.solve(solution);
    }
    return 0;
}