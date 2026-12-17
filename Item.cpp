#include <string>

class Item {
private:
    std::string name;
    char symbol;

public:
    Item(std::string name, char symbol) {
        this->name = name;
        this->symbol = symbol;
    }

    std::string getName() const {
        return name;
    }

    char getSymbol() const {
        return symbol;
    }
};
