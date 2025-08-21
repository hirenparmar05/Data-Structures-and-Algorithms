#include "Wizard.h"

Wizard::Wizard(const string& name, double health, double attackStrength, int rank)
    : Character(WIZARD, name, health, attackStrength), rank(rank) {}

void Wizard::attack(Character& opponent) {
    if (!opponent.isAlive()) {
        return;
    }
    if (opponent.getType() == WIZARD) {
        Wizard* opp = dynamic_cast<Wizard*>(&opponent);
        if (opp) {
            double dmgDone = attackStrength * (static_cast<double>(rank) / opp->rank);
            opponent.damage(dmgDone);
            cout << "Wizard " << this->name << " attacks " << opponent.getName() << " --- POOF!!" << endl;
            cout << opponent.getName() << " takes " << dmgDone << " damage." << endl;
            return;
        }
    }
    double dmgDone = attackStrength;
    opponent.damage(dmgDone);
    cout << "Wizard " << this->name << " attacks " << opponent.getName() << " --- POOF!!" << endl;
    cout << opponent.getName() << " takes " << dmgDone << " damage." << endl;
}