#include <string>

using namespace std;

#ifndef __CHARACTER_H__
#define __CHARACTER_H__

enum HeroType {WARRIOR, ELF, WIZARD};

const double MAX_HEALTH = 100.0;

class Character {
 protected:
	HeroType type;
	string name;
	double health;
	double attackStrength;

 public:
 	Character(HeroType, const string &, double, double);
 	HeroType getType() const;
 	const string & getName() const;
 	double getHealth() const; // Change return type to double
 	void damage(double d);
 	bool isAlive() const;
 	virtual void attack(Character &) = 0;
 	virtual ~Character() = default; // Add this line
 };

#endif
