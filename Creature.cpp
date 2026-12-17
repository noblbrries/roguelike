#include <string>
#include <iostream>
#include <cstdlib>

using namespace std;

class Creature {
private:
    std::string name;
    char symbol;

    int health;
    int maxHealth;
    int strength;
    int defense;

public:
    Creature(std::string name, char symbol,
             int maxHealth, int strength, int defense) {

        this->name = name;
        this->symbol = symbol;

        this->health = maxHealth;
        this->maxHealth = maxHealth;
        this->strength = strength;
        this->defense = defense;
    }

    std::string getName() const {
        return name;
    }

    char getSymbol() const {
        return symbol;
    }

    void heal(int amount);

    void takeDamage(int amount);

    int getHealth() const;

    bool isAlive() const;

    void attack(Creature& target);
};

void Creature::heal(int amount) {
    if (amount <= 0 || !isAlive()) {
        return;
    }

    health += amount;

    if (health > maxHealth) {
        health = maxHealth;
    }
}

void Creature::takeDamage(int amount) {
    if (amount <= 0 || !isAlive()) {
        return;
    }

    health -= amount;

    if (health < 0) {
        health = 0;
    }
}

int Creature::getHealth() const {
    return health;
}

bool Creature::isAlive() const {
    return health > 0;
}

void Creature::attack(Creature& target) {
    if (!isAlive() || !target.isAlive()) {
        return;
    }

    int dice = rand() % 6 + 1;

    int attackPower = strength + dice;

    int damage = attackPower - target.defense;

    if (damage < 0) {
        damage = 0;
    }

    target.takeDamage(damage);

    cout << name << " attacks " << target.name << endl;
    cout << "Dice roll: " << dice << endl;
    cout << "Damage: " << damage << endl;
    cout << target.name << " health: "
         << target.health << endl;
}
