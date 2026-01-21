//
// Created by Aleksei on 02.11.2025.
//

#include "Enemy.h"

/// Loads image for enemy. In order for this to work you need to put Enemies directory, where your .exe file is located
std::string Enemy::loadFileImage(std::string filePath) {
    std::ifstream infile { filePath };
    if (infile.fail()) {
        return "Failed to load the image";
    }
    std::string file_contents { std::istreambuf_iterator<char>(infile), std::istreambuf_iterator<char>() };
    return file_contents;
}

// Enemy would be done by polymorphism
Enemy::Enemy(int power, Coords currentPos, std::string name, std::string description, std::string fightImage, char type, Item *item) {
    m_power = power;
    m_mapPosition.x = currentPos.x;
    m_mapPosition.y = currentPos.y;
    m_type = type;
    m_name = name;
    m_description = description;
    m_fightImage = loadFileImage(fightImage);
    if (m_type == 'd') {
        // give the dragon ultimate key to the exit of the level
        m_item = nullptr;
    } else {
        m_item = item;
    }

}

int Enemy::getPower() {
    return m_power;
}

char Enemy::getType() {
    return m_type;
}

std::string Enemy::getName() {
    return m_name;
}

std::string Enemy::getFightImage() {
    return m_fightImage;
}

std::string Enemy::getDescription() {
    return m_description;
}

/// gets item and removes it from enemy
Item * Enemy::getItemAndRemoveItFromEnemy() {
    Item* item = m_item;
    m_item = nullptr;
    return item;
}

/// Factory function (design pattern)
Enemy * Enemy::createEnemy(Coords currentPos, char type, Item* item) {
    // random statement would go to reference, the actual creation bellow
    if (type == 'r') {
        // choose between random enemies
        unsigned int randCreatureNumber = Random::rollRandom(0, 5);

        switch (randCreatureNumber) {
            case 0: type = 'm'; break;
            case 1: type = 's'; break;
            case 2: type = 'z'; break;
            case 3: type = 'p'; break;
            case 4: type = 'v'; break;
            case 5: type = 'u'; break;
        }
    }

    Enemy* newEnemy = nullptr;

    // item logic:
    if (item == nullptr) {
        // generate item here
        BasicItemFactory* bif = new BasicItemFactory();
        item = bif->createItem();
        delete bif;
    }

    switch (type) {
        case 'm': {
            newEnemy = new Enemy(5, currentPos, "Mouse", "This small mouse dare to square you! You need to show it what it means to deal with you.", "Enemies/Mouse.txt", 'm', item); break;
        }
        case 's': {newEnemy = new Enemy(7, currentPos, "Skeleton", "You distant to know. You will become one of them sometime...", "Enemies/Skeleton.txt", 's', item); break;}
        case 'z': {newEnemy = new Enemy(8, currentPos, "Zombie","This is not human, but something quite familure...", "Enemies/Zombie.txt", 'z', item); break;}
        case 'p': {newEnemy = new Enemy(9, currentPos, "Spider","Quite big spider. Those are not around, not even in Australia.","Enemies/Spider.txt", 'p', item); break;}
        case 'v': {newEnemy = new Enemy(10, currentPos, "Vampire", "Can tear you apart, by looking into your eyes...", "Enemies/Vampire.txt", 'v', item); break;}
        case 'u': {newEnemy = new Enemy(11, currentPos, "Mummy","Combination of the Skeleton and Zombie within.","Enemies/Mummy.txt", 'u', item); break;}
        case 'd': {
            // generate key here (call some type of function in item)
            // item = Item::createKey();
            newEnemy = new Enemy(14, currentPos, "Dragon", "The final boss.", "Enemies/Dragon.txt", 'd'); break;
        }
        default: {newEnemy = new Enemy(1, currentPos,"Test Character","Just dummy for a testing purposes.", "Enemies/Dummy.txt", 't', item); break;}
    }


    return newEnemy;

}


Enemy::~Enemy() {
    if (m_item != nullptr) {
        delete m_item;
    }
}
