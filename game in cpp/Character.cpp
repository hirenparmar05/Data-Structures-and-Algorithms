#include "Character.h"

Character::Character(HeroType type, const string &name, double health, double attackStrength)
    : type(type), name(name), health(health), attackStrength(attackStrength) {}

HeroType Character::getType() const {
    return type;
}

const string& Character::getName() const {
    return name;
}

double Character::getHealth() const {
    return health; // Remove static_cast<int>
}

void Character::damage(double d) {
    health -= d;
    if (health < 0) health = 0;
}

bool Character::isAlive() const {
    return getHealth() > 0;
}