//
// Created by admin on 11/25/2025.
//

#ifndef PROJECT_X_ROOM_H
#define PROJECT_X_ROOM_H


#include <vector>
#include <map>
#include "../PlayerFightImplementation/Player.h"
#include "../PlayerFightImplementation/Enemy.h"
#include "../InventoryImplementation/Item.h"

#include "Tile.h"
class Room: public Tile {
private:
    Enemy* m_enemy = nullptr;
    Item* m_item = nullptr;
    void setRandomContent();

public:
    Room();
    ~Room() override;
    Enemy* addEnemy() override;
    Enemy* getEnemy() override;
    void removeEnemy() override;

    Item* createItem() override;
    Item* getItem() override;
    void pickUpItem(Player* player) override;
    void removeItem() ;
    std::string getCardAsString(Coords playerPosition) override;
    std::vector<std::string> getCardAsStringVector(Coords playerPosition) override;
    void makeStarterCard() override;
    void makeDragonCard() override;



};

#endif //PROJECT_X_ROOM_H
