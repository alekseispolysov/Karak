//
// Created by admin on 11/12/2025.
//

#ifndef KARAKMAPIMPLEMENTACE_CARD_H
#define KARAKMAPIMPLEMENTACE_CARD_H

#include <vector>
#include "../PlayerFightImplementation/Player.h"
#include "../PlayerFightImplementation/Enemy.h"
#include "Tile.h"
class Hallway : public Tile{
public:
    Hallway();
    ~Hallway() override;


    //std::string getCardAsString(Coords playerPosition) override;
    std::vector<std::string> getCardAsStringVector(Coords playerPosition) override;
    void makeStarterCard() override;

    Enemy* getEnemy() override;
    Enemy* addEnemy() override;
    Item* getItem() override;
    Item* createItem() override;
    void pickUpItem(Player* player) override;
    void removeEnemy() override;
};


#endif //KARAKMAPIMPLEMENTACE_CARD_H