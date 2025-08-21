#ifndef ELF_H
#define ELF_H

#include "Character.h"
#include <iostream>

using namespace std;

class Elf : public Character {
private:
    string familyName;

public:
    Elf(const string& name, double health, double attackStrength, const string& familyName);

    void attack(Character& opponent);
};

#endif 