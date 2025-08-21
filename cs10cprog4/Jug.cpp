#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <fstream>
#include <queue>
#include <list>
#include <stack>
#include "Jug.h"
using namespace std;

State::State() // initialize empty containers
: containerA(0), containerB(0), pathCost(9999), stepDescription(""), previousState(0){}

State::~State(){ // destructor
    neighbors.clear();
}

Jug::Jug(int containerACap, int containerBCap, int targetVolume, int fillACost, int fillBCost, int emptyACost, int emptyBCost, int pourAToB, int pourBToA)
: capacityA(containerACap), capacityB(containerBCap), targetAmount(targetVolume), 
  costFillA(fillACost), costFillB(fillBCost), 
  costEmptyA(emptyACost), costEmptyB(emptyBCost), 
  costPourAToB(pourAToB), costPourBToA(pourBToA){

    if (!isValid()){ // check if the parameters are valid
        return;
    }

    // add possible operation paths
    operationPaths.push_back("fill A");
    operationPaths.push_back("fill B");
    operationPaths.push_back("empty A");
    operationPaths.push_back("empty B");
    operationPaths.push_back("pour A B");
    operationPaths.push_back("pour B A");

    // create initial state and start graph generation
    State *initialState = new State();
    stateGraph.push_back(initialState);
    graph(initialState);
}

void Jug::graph(State *currentState){
    for (unsigned i = 0; i < operationPaths.size(); ++i){ // iterate through operation paths
        State *newState = nullptr;
        int operationCost;

        if (i == 0 && currentState->containerA < capacityA){ // fill container A
            newState = new State();
            newState->containerA = capacityA;
            newState->containerB = currentState->containerB;
            newState->stepDescription = operationPaths.at(i);
            operationCost = costFillA;
        }
        else if (i == 1 && currentState->containerB < capacityB){ // fill container B
            newState = new State();
            newState->containerA = currentState->containerA;
            newState->containerB = capacityB;
            newState->stepDescription = operationPaths.at(i);
            operationCost = costFillB;
        }
        else if (i == 2 && currentState->containerA > 0){ // empty container A
            newState = new State();
            newState->containerA = 0;
            newState->containerB = currentState->containerB;
            newState->stepDescription = operationPaths.at(i);
            operationCost = costEmptyA;
        }
        else if (i == 3 && currentState->containerB > 0){ // empty container B
            newState = new State();
            newState->containerB = 0;
            newState->containerA = currentState->containerA;
            newState->stepDescription = operationPaths.at(i);
            operationCost = costEmptyB;
        }
        else if (i == 4 && currentState->containerB < capacityB && currentState->containerA > 0){ // pour A into B
            newState = new State();
            newState->containerA = currentState->containerA;
            newState->containerB = currentState->containerB;
            while (newState->containerB < capacityB && newState->containerA > 0){
                newState->containerB += 1;
                newState->containerA -= 1;
            }
            newState->stepDescription = operationPaths.at(i);
            operationCost = costPourAToB;
        }
        else if (i == 5 && currentState->containerA < capacityA && currentState->containerB > 0){ // pour B into A
            newState = new State();
            newState->containerB = currentState->containerB;
            newState->containerA = currentState->containerA;
            while (newState->containerA < capacityA && newState->containerB > 0){
                newState->containerB -= 1;
                newState->containerA += 1;
            }
            newState->stepDescription = operationPaths.at(i);
            operationCost = costPourBToA;
        }

        if (newState != nullptr){ // if a new state is created
            bool isDuplicate = false;
            for (unsigned j = 0; j < stateGraph.size(); j++){
                if (stateGraph.at(j)->containerA == newState->containerA && 
                    stateGraph.at(j)->containerB == newState->containerB){
                    isDuplicate = true;
                }
            }

            if (!isDuplicate){ // if not a duplicate
                stateGraph.push_back(newState);
                unsigned index = 0;
                for (unsigned j = 0; j < stateGraph.size(); j++){
                    if (stateGraph.at(j) == newState){
                        index = j;
                    }
                }
                currentState->neighbors.push_back(make_pair(index, operationCost));
            } else {
                delete newState; 
                newState = nullptr;
            }
        }
    }

    for (auto neighbor : currentState->neighbors) { // recursively generate states for each neighbor
        graph(stateGraph.at(neighbor.first));
    }
}

Jug::~Jug(){ // destructor
    for(unsigned int i = 0 ; i < stateGraph.size(); ++i){ // deallocates all states
        delete stateGraph.at(i);
        stateGraph.at(i) = 0;
    }
}

bool Jug::isValid(){
    if (!(capacityA > 0 && capacityA <= capacityB) || !(capacityB >= targetAmount && capacityB < 1000)){ // check if container A capacity is valid and goal is achievable within container B capacity
        return false;
    }
    if (costFillA < 0 || costFillB < 0 || costEmptyA < 0 || costEmptyB < 0 || costPourAToB < 0 || costPourBToA < 0){ // all operation costs are non-negative
        return false;
    }
    return true; // valid configuration
}

int Jug::solve(string &solution){ // check if the configuration is valid
    if (!isValid()){
        solution.clear();
        return -1;
    }

    bool goalStateExists = false; // check if goal state exists
    for (unsigned int i = 0 ; i < stateGraph.size() ; ++i){
        if (stateGraph.at(i)->containerA == 0 && stateGraph.at(i)->containerB == targetAmount){
            goalStateExists = true;
            break;
        }
    }

    if (!goalStateExists){
        solution = "";
        return 0;
    }

    resetStateDistances(stateGraph); // reset state distances

    // process states to find shortest path
    queue<State*> stateQueue;
    vector<State*> visitedStates;

    // initialize queue with all states
    for(unsigned int i = 0; i < stateGraph.size(); i++){
        stateQueue.push(stateGraph.at(i));
    }

    while (!stateQueue.empty()){
        State *currentState = stateQueue.front();
        visitedStates.push_back(currentState);
        stateQueue.pop();

        // update path costs for neighboring states
        for (auto &neighbor : currentState->neighbors){
            if (stateGraph.at(neighbor.first)->pathCost > currentState->pathCost + neighbor.second){
                stateGraph.at(neighbor.first)->pathCost = currentState->pathCost + neighbor.second;
                stateGraph.at(neighbor.first)->previousState = currentState;
            }
        }
    }

    // find goal state
    State *goalState = nullptr;
    for (unsigned int i = 0; i < visitedStates.size(); i++){
        if (visitedStates.at(i)->containerA == 0 && visitedStates.at(i)->containerB == targetAmount){
            goalState = visitedStates.at(i);
        }
    }

    // backtrack to construct solution
    State *currentState = goalState;
    State *previousState = nullptr;
    stack<string> solutionSteps;
    int totalCost = 0;

    while (currentState){ // while in state
        string stepSolution = "";
        previousState = currentState->previousState;

        if (previousState){ // if previous state exists
            stepSolution = currentState->stepDescription + "\n";
        }

        solutionSteps.push(stepSolution); // push solution steps

        if (previousState){ 
            for (auto &neighbor : previousState->neighbors){
                if (stateGraph.at(neighbor.first)->containerA == currentState->containerA && 
                    stateGraph.at(neighbor.first)->containerB == currentState->containerB){
                    totalCost += neighbor.second;
                }
            }
        }

        currentState = previousState;
    }

    // construct final solution string
    while (!solutionSteps.empty()){
        solution += solutionSteps.top();
        solutionSteps.pop();
    }

    solution += "success " + to_string(totalCost);

    return 1;
}

void Jug::resetStateDistances(vector<State*> states){ // reset all state distances to infinity (9999)
    for (unsigned int i = 0 ; i < states.size() ; ++i){
        states.at(i)->pathCost = 9999;
        states.at(i)->previousState = 0;
    }

    // set initial state distance to 0
    states.at(0)->pathCost = 0;
}