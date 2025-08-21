#include "Elf.h"

Elf::Elf(const string& name, double health, double attackStrength, const string& familyName)
    : Character(ELF, name, health, attackStrength), familyName(familyName) {}

void Elf::attack(Character& opponent) {
    if (!opponent.isAlive()) {
        return;
    }
    if (opponent.getType() == ELF) { // opponent is reference to character being attacked and opp is pointer to elf object
        Elf* opp = dynamic_cast<Elf*>(&opponent);
        if (opp && opp->familyName == this->familyName) {
            cout << "Elf " << this->name << " does not attack Elf " << opp->getName() << "." << endl;
            cout << "They are both members of the " << this->familyName << " family." << endl;
            return;
        }
    }
    double dmgDone = (health / MAX_HEALTH) * attackStrength;
    opponent.damage(dmgDone);
    cout << "Elf " << this->name << " shoots an arrow at " << opponent.getName() << " --- TWANG!!" << endl;
    cout << opponent.getName() << " takes " << dmgDone << " damage." << endl;
}
