//
// Created by Aleksei on 02.11.2025.
//
#ifndef KARAKPLAYERFIGHTENEMYIMPLIMENTACE_ENEMY_H
#define KARAKPLAYERFIGHTENEMYIMPLIMENTACE_ENEMY_H

#include "../InventoryImplementation/Item.h"
#include <vector>
#include "Coords.h"
#include "Random.h"
#include "../InventoryImplementation/BasicItemFactory.h"
#include <fstream>

class Enemy {
private:
    int m_power;
    Coords m_mapPosition;
    char m_type;
    std::string m_name;
    std::string m_description;
    std::string m_fightImage;
    std::string loadFileImage(std::string filePath);
    Item* m_item;
public:
    Enemy(int power, Coords currentPos, std::string name, std::string description, std::string fightImage, char type, Item* item = nullptr);
    int getPower();
    char getType();
    std::string getName();
    std::string getFightImage();
    std::string getDescription();
    Item* getItemAndRemoveItFromEnemy();
    static Enemy* createEnemy(Coords currentPos, char type = 'r', Item* item = nullptr);
    ~Enemy();
};


#endif //KARAKPLAYERFIGHTENEMYIMPLIMENTACE_ENEMY_H