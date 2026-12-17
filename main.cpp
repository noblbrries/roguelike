#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    srand(time(0));

    Creature spider("Spider", 'S', 20, 5, 2);

    cout << "=== Basic tests ===" << endl;

    cout << "Initial health: " << spider.getHealth() << endl;

    spider.takeDamage(5);
    cout << "After damage: " << spider.getHealth() << endl;

    spider.heal(3);
    cout << "After healing: " << spider.getHealth() << endl;

    spider.takeDamage(100);

    cout << "After lethal damage: " << spider.getHealth() << endl;
    cout << "Is alive: " << spider.isAlive() << endl;

    return 0;
}
