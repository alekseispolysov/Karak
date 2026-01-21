//
// Created by admin on 11/25/2025.
//

#ifndef PROJECT_X_PLAYER_H
#define PROJECT_X_PLAYER_H

#include <vector>
#include "Coords.h"
#include "../InventoryImplementation/Inventory.h"
#include "../InventoryImplementation/Item.h"
#include <array>

class Player {
protected:

    int m_lives;
    Coords m_currentPos;

    Coords m_lastPos;
    Inventory* m_inventory;
    char m_herotype;

    int m_playersTemporaryBuff;

public:
    Player(Coords currentPos, char herotype);
    virtual ~Player();
    bool pickObject(Item* item);
    void regenerateLives();
    bool loseLive();
    void addLive();
    void addLive(int amount);

    Coords getCurrentPos();
    int getLives();
    char getHeroType();
    Inventory* getInventory();
    void move(int x, int y);
    int virtual battleAttackSpeciality();
    int virtual battleDefenceSpeciality(int enemyDamage, char enemyType);
    std::array<int,2> getLastPosition();
    std::array<int, 2> getCurrentPosArray();
    int getPlayerTemporaryBuffAndRemoveIt();
    void setPlayerTemporaryBuff(int buff);

    void moveBack();

    // Necromant functions:
    virtual void takeLives(int lives);
    virtual bool canSpendLives(int lives);
    virtual char resolveNecro(int playerRoll, int enemyRoll);
    // Knight functions
    virtual char resolveKnight(int playerPower, int enemyPower);

    //roberrer specific function
    virtual bool wantToFight();

    int calculatePassiveDamageFromInventoryItems();
    int calculateAttackDamage(int additional = 0);

};

#endif //PROJECT_X_PLAYER_H