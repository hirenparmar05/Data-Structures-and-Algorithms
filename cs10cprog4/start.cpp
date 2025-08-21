#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>

class Jug {
private:
    // Problem parameters
    unsigned Ca;   // Capacity of jug A
    unsigned Cb;   // Capacity of jug B
    unsigned N;    // Target amount
    unsigned cfA;  // Cost to fill A
    unsigned cfB;  // Cost to fill B
    unsigned ceA;  // Cost to empty A
    unsigned ceB;  // Cost to empty B
    unsigned cpAB; // Cost to pour A to B
    unsigned cpBA; // Cost to pour B to A

    // State representation similar to the starter code
    struct State {
        unsigned a;        // Amount in jug A
        unsigned b;        // Amount in jug B
        unsigned previous; // Previous state
        unsigned distance; // Distance/cost to reach this state
        bool visited;      // Whether this state has been visited
        std::string path;  // Path to reach this state

        State(unsigned a = std::numeric_limits<unsigned>::max(),
              unsigned b = std::numeric_limits<unsigned>::max())
            : a(a), b(b), previous(std::numeric_limits<unsigned>::max()), 
              distance(std::numeric_limits<unsigned>::max()), 
              visited(false), path("") {}
    };

    // Helper to calculate state number (matches starter code)
    unsigned state_number(unsigned a, unsigned b) const {
        if (a > Ca || b > Cb) {
            throw std::runtime_error("domain error");
        }
        return a * (Cb + 1) + b;
    }

    // Solve the problem using graph traversal
    int solveGraph(std::string& solution) {
        // Create states vector matching starter code's approach
        std::vector<State> states;
        
        // Populate states similar to starter code's main function
        for(unsigned a = 0; a <= Ca; ++a) {
            for(unsigned b = 0; b <= Cb; ++b) {
                // Compute actions (matching starter code logic)
                unsigned fillA = state_number(Ca, b);
                unsigned fillB = state_number(a, Cb);
                unsigned emptyA = state_number(0, b);
                unsigned emptyB = state_number(a, 0);

                // Transfer calculations
                unsigned transferFromA = std::min(a, Cb - b);
                unsigned AtoB = state_number(a - transferFromA, b + transferFromA);
                unsigned transferFromB = std::min(b, Ca - a);
                unsigned BtoA = state_number(a + transferFromB, b - transferFromB);

                // Create state with computed actions
                states.push_back(State(a, b));
                State& currentState = states.back();
                currentState.fillA = fillA;
                currentState.fillB = fillB;
                currentState.emptyA = emptyA;
                currentState.emptyB = emptyB;
                currentState.AtoB = AtoB;
                currentState.BtoA = BtoA;
            }
        }

        // Initialize start state
        states[0].distance = 0;
        states[0].previous = std::numeric_limits<unsigned>::max();

        // Dijkstra-like traversal
        while (true) {
            // Find unvisited node with shortest distance
            unsigned current = std::numeric_limits<unsigned>::max();
            unsigned minDistance = std::numeric_limits<unsigned>::max();
            for(unsigned i = 0; i < states.size(); ++i) {
                if (!states[i].visited && states[i].distance < minDistance) {
                    minDistance = states[i].distance;
                    current = i;
                }
            }

            // No path found
            if (current == std::numeric_limits<unsigned>::max()) {
                solution = "";
                return 0;
            }

            // Mark current state as visited
            states[current].visited = true;

            // Check if goal state reached (B has N gallons, A is empty)
            if (states[current].b == N && states[current].a == 0) {
                solution = states[current].path + "success " + std::to_string(states[current].distance);
                return 1;
            }

            // Explore all six actions
            unsigned actions[] = {
                states[current].fillA, states[current].fillB, 
                states[current].emptyA, states[current].emptyB, 
                states[current].AtoB, states[current].BtoA
            };
            unsigned costs[] = {cfA, cfB, ceA, ceB, cpAB, cpBA};
            std::string actionNames[] = {
                "fill A\n", "fill B\n", "empty A\n", "empty B\n", "pour A B\n", "pour B A\n"
            };

            for (int i = 0; i < 6; ++i) {
                unsigned nextState = actions[i];
                unsigned newDistance = states[current].distance + costs[i];

                // Update if shorter path found
                if (newDistance < states[nextState].distance) {
                    states[nextState].distance = newDistance;
                    states[nextState].previous = current;
                    states[nextState].path = states[current].path + actionNames[i];
                }
            }
        }
    }

public:
    // Constructor matching problem description
    Jug(int Ca, int Cb, int N, int cfA, int cfB, int ceA, int ceB, int cpAB, int cpBA)
        : Ca(Ca), Cb(Cb), N(N), cfA(cfA), cfB(cfB), 
          ceA(ceA), ceB(ceB), cpAB(cpAB), cpBA(cpBA) {}

    // Solve method matching problem description
    int solve(std::string& solution) {
        // Input validation
        if (Ca <= 0 || Cb <= 0 || N < 0 || 
            Ca > Cb || N > Cb || 
            cfA <= 0 || cfB <= 0 || ceA <= 0 || 
            ceB <= 0 || cpAB <= 0 || cpBA <= 0) {
            solution = "";
            return -1;
        }

        // Solve using graph traversal
        return solveGraph(solution);
    }
};