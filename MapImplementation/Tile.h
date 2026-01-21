//
// Created by admin on 11/25/2025.
//

#ifndef PROJECT_X_TILE_H
#define PROJECT_X_TILE_H

#include <iomanip>
#include <vector>
#include <map>
#include "../PlayerFightImplementation/Coords.h"
#include "../InventoryImplementation/Item.h"
#include "../PlayerFightImplementation/Enemy.h"
#include "../PlayerFightImplementation/Player.h"

class Tile {
protected:
    Coords m_position;
    int m_cardType;
    int m_cardTypeIndex;
    void setRandomEntrances();
    std::map<int,std::string> m_typeEntrances;
    bool m_visited;

    void setCardIndex(int index);

public:
    Tile();
    virtual ~Tile();
    void rotateCard();

    int getCardType();
    int getCardIndex();

    virtual std::string getCardAsString(Coords playerPosition);
    virtual std::vector<std::string> getCardAsStringVector(Coords playerPosition);

    virtual Enemy* getEnemy() =0;
    virtual Enemy* addEnemy() = 0;

    virtual Item* getItem() = 0;
    virtual Item* createItem() = 0;
    virtual void pickUpItem(Player* player) = 0;
    virtual void removeEnemy() = 0;

    bool checkValidEntrance(char direction);

    std::string getEntrances();
    Coords getPosition();

    virtual void makeStarterCard();
    void setPosition(int x, int y);
    void setPosition(Coords coords);
    void setVisited();
    bool getVisited();

    bool canMoveInDirection(char direction);

    virtual void makeDragonCard();

};



#endif //PROJECT_X_TILE_H