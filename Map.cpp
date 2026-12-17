
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

class Map {
private:
    int width;
    int height;

    Field** fields;

    Creature** creatures;
    Position* creaturePositions;
    int creatureCount;

    Item** items;
    Position* itemPositions;
    int itemCount;

    void initialize(int width, int height, FieldType type);

    bool isInsideBounds(int x, int y) const;

    void generate();

    void createRoom(int x, int y, int roomWidth, int roomHeight);

    void createCorridor(int x1, int y1, int x2, int y2);

public:
    Map(int width, int height);

    ~Map();

    bool canPlaceItem(int x, int y) const;
    bool canPlaceCreature(int x, int y) const;

    bool placeItem(Item* item, int x, int y);
    bool placeCreature(Creature* creature, int x, int y);

    bool removeItem(int x, int y);
    bool removeCreature(int x, int y);

    bool moveItem(Item* item, int x, int y);
    bool moveCreature(Creature* creature, int x, int y);

    bool setField(int x, int y, FieldType type);

    void printMap() const;
    void printReport() const;
};

void Map::initialize(int width, int height, FieldType type) {
    this->width = width;
    this->height = height;

    fields = new Field*[height];

    for (int y = 0; y < height; y++) {
        fields[y] = new Field[width];

        for (int x = 0; x < width; x++) {
            fields[y][x].setType(type);
        }
    }
}

Map::Map(int width, int height) {
    initialize(width, height, WALL);

    creatures = nullptr;
    creaturePositions = nullptr;
    creatureCount = 0;

    items = nullptr;
    itemPositions = nullptr;
    itemCount = 0;

    generate();
}

Map::~Map() {
    for (int y = 0; y < height; y++) {
        delete[] fields[y];
    }

    delete[] fields;

    delete[] creatures;
    delete[] creaturePositions;

    delete[] items;
    delete[] itemPositions;
}

bool Map::isInsideBounds(int x, int y) const {
    return x >= 0 && x < width &&
           y >= 0 && y < height;
}

void Map::createRoom(int x, int y, int roomWidth, int roomHeight) {
    for (int i = y; i < y + roomHeight; i++) {
        for (int j = x; j < x + roomWidth; j++) {
            if (isInsideBounds(j, i)) {
                fields[i][j].setType(FLOOR);
            }
        }
    }
}

void Map::createCorridor(int x1, int y1, int x2, int y2) {
    int startX = x1;
    int endX = x2;

    if (startX > endX) {
        int temp = startX;
        startX = endX;
        endX = temp;
    }

    for (int x = startX; x <= endX; x++) {
        fields[y1][x].setType(FLOOR);
    }

    int startY = y1;
    int endY = y2;

    if (startY > endY) {
        int temp = startY;
        startY = endY;
        endY = temp;
    }

    for (int y = startY; y <= endY; y++) {
        fields[y][x2].setType(FLOOR);
    }
}

void Map::generate() {

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            fields[y][x].setType(WALL);
        }
    }

    int roomCount = 8;

    int previousCenterX = -1;
    int previousCenterY = -1;

    for (int i = 0; i < roomCount; i++) {

        int roomWidth = 4 + rand() % 5;
        int roomHeight = 4 + rand() % 4;

        int x = rand() % (width - roomWidth - 1) + 1;
        int y = rand() % (height - roomHeight - 1) + 1;

        createRoom(x, y, roomWidth, roomHeight);

        int centerX = x + roomWidth / 2;
        int centerY = y + roomHeight / 2;

        if (previousCenterX != -1) {
            createCorridor(
                previousCenterX,
                previousCenterY,
                centerX,
                centerY
            );
        }

        previousCenterX = centerX;
        previousCenterY = centerY;
    }
}

bool Map::canPlaceCreature(int x, int y) const {
    if (!isInsideBounds(x, y)) {
        return false;
    }

    if (fields[y][x].getType() == WALL) {
        return false;
    }

    for (int i = 0; i < creatureCount; i++) {
        if (creaturePositions[i].x == x &&
            creaturePositions[i].y == y) {
            return false;
        }
    }

    return true;
}

bool Map::canPlaceItem(int x, int y) const {
    if (!isInsideBounds(x, y)) {
        return false;
    }

    if (fields[y][x].getType() == WALL) {
        return false;
    }

    for (int i = 0; i < itemCount; i++) {
        if (itemPositions[i].x == x &&
            itemPositions[i].y == y) {
            return false;
        }
    }

    return true;
}

bool Map::placeItem(Item* item, int x, int y) {
    if (item == nullptr) {
        return false;
    }

    if (!canPlaceItem(x, y)) {
        return false;
    }

    Item** newItems = new Item*[itemCount + 1];

    Position* newPositions =
        new Position[itemCount + 1]{
            Position(0, 0)
        };

    for (int i = 0; i < itemCount; i++) {
        newItems[i] = items[i];
        newPositions[i] = itemPositions[i];
    }

    newItems[itemCount] = item;
    newPositions[itemCount] = Position(x, y);

    delete[] items;
    delete[] itemPositions;

    items = newItems;
    itemPositions = newPositions;

    itemCount++;

    return true;
}

bool Map::placeCreature(Creature* creature, int x, int y) {
    if (creature == nullptr) {
        return false;
    }

    if (!canPlaceCreature(x, y)) {
        return false;
    }

    Creature** newCreatures =
        new Creature*[creatureCount + 1];

    Position* newPositions =
        new Position[creatureCount + 1]{
            Position(0, 0)
        };

    for (int i = 0; i < creatureCount; i++) {
        newCreatures[i] = creatures[i];
        newPositions[i] = creaturePositions[i];
    }

    newCreatures[creatureCount] = creature;
    newPositions[creatureCount] = Position(x, y);

    delete[] creatures;
    delete[] creaturePositions;

    creatures = newCreatures;
    creaturePositions = newPositions;

    creatureCount++;

    return true;
}

bool Map::removeItem(int x, int y) {
    for (int i = 0; i < itemCount; i++) {
        if (itemPositions[i].x == x &&
            itemPositions[i].y == y) {

            for (int j = i; j < itemCount - 1; j++) {
                items[j] = items[j + 1];
                itemPositions[j] = itemPositions[j + 1];
            }

            itemCount--;

            return true;
        }
    }

    return false;
}

bool Map::removeCreature(int x, int y) {
    for (int i = 0; i < creatureCount; i++) {
        if (creaturePositions[i].x == x &&
            creaturePositions[i].y == y) {

            for (int j = i; j < creatureCount - 1; j++) {
                creatures[j] = creatures[j + 1];
                creaturePositions[j] = creaturePositions[j + 1];
            }

            creatureCount--;

            return true;
        }
    }

    return false;
}

bool Map::moveCreature(Creature* creature, int x, int y) {
    for (int i = 0; i < creatureCount; i++) {
        if (creatures[i] == creature) {

            if (creaturePositions[i].x == x &&
                creaturePositions[i].y == y) {
                return true;
            }

            if (!canPlaceCreature(x, y)) {
                return false;
            }

            creaturePositions[i] = Position(x, y);

            return true;
        }
    }

    return false;
}

bool Map::moveItem(Item* item, int x, int y) {
    for (int i = 0; i < itemCount; i++) {
        if (items[i] == item) {

            if (itemPositions[i].x == x &&
                itemPositions[i].y == y) {
                return true;
            }

            if (!canPlaceItem(x, y)) {
                return false;
            }

            itemPositions[i] = Position(x, y);

            return true;
        }
    }

    return false;
}

bool Map::setField(int x, int y, FieldType type) {
    if (!isInsideBounds(x, y)) {
        return false;
    }

    if (type == WALL) {
        for (int i = 0; i < creatureCount; i++) {
            if (creaturePositions[i].x == x &&
                creaturePositions[i].y == y) {
                return false;
            }
        }

        for (int i = 0; i < itemCount; i++) {
            if (itemPositions[i].x == x &&
                itemPositions[i].y == y) {
                return false;
            }
        }
    }

    fields[y][x].setType(type);

    return true;
}

void Map::printMap() const {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {

            bool found = false;

            for (int i = 0; i < creatureCount; i++) {
                if (creaturePositions[i].x == x &&
                    creaturePositions[i].y == y) {

                    cout << creatures[i]->getSymbol();
                    found = true;
                    break;
                }
            }

            if (!found) {
                for (int i = 0; i < itemCount; i++) {
                    if (itemPositions[i].x == x &&
                        itemPositions[i].y == y) {

                        cout << items[i]->getSymbol();
                        found = true;
                        break;
                    }
                }
            }

            if (!found) {
                if (fields[y][x].getType() == WALL) {
                    cout << '#';
                }
                else {
                    cout << '.';
                }
            }
        }

        cout << endl;
    }
}

void Map::printReport() const {
    cout << "\n=== CREATURES ON MAP ===\n";

    if (creatureCount == 0) {
        cout << "No creatures.\n";
    }

    for (int i = 0; i < creatureCount; i++) {
        cout << creatures[i]->getName()
             << " | Position: ("
             << creaturePositions[i].x << ", "
             << creaturePositions[i].y << ")\n";
    }

    cout << "\n=== ITEMS ON MAP ===\n";

    if (itemCount == 0) {
        cout << "No items.\n";
    }

    for (int i = 0; i < itemCount; i++) {
        cout << items[i]->getName()
             << " | Position: ("
             << itemPositions[i].x << ", "
             << itemPositions[i].y << ")\n";
    }
}













