#include "Warrior.h"


Warrior::Warrior(const string& name, double health, double attackStrength, const string& allegiance)
    : Character(WARRIOR, name, health, attackStrength), allegiance(allegiance) {}

void Warrior::attack(Character& opponent) {
    if (!opponent.isAlive()) {
        return;
    }
    if (opponent.getType() == WARRIOR) {
        Warrior* opp = dynamic_cast<Warrior*>(&opponent);
        if (opp && opp->allegiance == this->allegiance) {
            cout << "Warrior " << this->name << " does not attack Warrior " << opp->getName() << "." << endl;
            cout << "They share an allegiance with " << this->allegiance << "." << endl;
            return;
        }
    }
    double dmgDone = (health / MAX_HEALTH) * attackStrength;
    opponent.damage(dmgDone);
    cout << "Warrior " << this->name << " attacks " << opponent.getName() << " --- SLASH!!" << endl;
    cout << opponent.getName() << " takes " << dmgDone << " damage." << endl;
}