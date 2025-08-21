#pragma once
#include <iostream>
#include <vector>
#include <list>
#include <string>

using namespace std;

struct State {
    // list of states with connection
    list<pair<int,int>> neighbors;

    int containerA;
    int containerB;
    int pathCost;
    string stepDescription;
    State* previousState;

    // state constructor
    State();
    // state destructor
    ~State();
};

class Jug {
    public:
        Jug(int containerACap, int containerBCap, int targetVolume, 
            int fillACost, int fillBCost, int emptyACost, int emptyBCost, 
            int pourAToB, int pourBToA);
        ~Jug();
        int solve(string &solution);

    private:
        int capacityA; // capacity of container A
        int capacityB; // capacity of container B
        int targetAmount; // goal volume
        int costFillA; // cost to fill container A
        int costFillB; // cost to fill container B
        int costEmptyA; // cost to empty container A
        int costEmptyB; // cost to empty container B
        int costPourAToB; // cost to pour from A to B
        int costPourBToA; // cost to pour from B to A

        void graph(State *);
        bool isValid();
        void resetStateDistances(vector<State*> states);
        
        vector<State*> stateGraph; // graph of possible states
        vector<string> operationPaths; // possible operation paths
};