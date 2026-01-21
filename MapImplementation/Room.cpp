//
// Created by admin on 11/25/2025.
//

#include "Room.h"
#include <vector>
#include <map>
#include "../PlayerFightImplementation/Player.h"
#include "../PlayerFightImplementation/Enemy.h"
#include "../InventoryImplementation/Item.h"
#include "Helper.h"
#include "../PlayerFightImplementation/Coords.h"
#include "Tile.h"
#include "../FrontendImplementation/TerminalManager.h"
Room::Room (): Tile() {
    Room::m_enemy = addEnemy();
}

Room::~Room() {
    delete Room::getItem();
    delete Room::getEnemy();

}

void Room::makeStarterCard() {
    Tile::makeStarterCard();
    m_enemy = nullptr;
    //m_item = new Item("starter scroll","starter scroll for testing",'s',10);
    m_item = new Item("Starter sword","Starter sword, deals 3 damage",'w',3);
}


Enemy* Room::addEnemy() {
    m_enemy = Enemy::createEnemy(m_position,'r',nullptr);
    return m_enemy;
}

Enemy* Room::getEnemy() {
    return m_enemy;
}

void Room::removeEnemy() {
    delete m_enemy;
    m_enemy = nullptr;
}

Item* Room::createItem() {
    m_item = m_enemy->getItemAndRemoveItFromEnemy();
    return m_item;
}
Item* Room::getItem() {
    return m_item;
}

void Room::removeItem() {
    m_item = nullptr;
}
//private
void Room::setRandomContent() {
    unsigned int enemySpawnPercent = Random::rollRandom(0,100);
    if (enemySpawnPercent < 30) {
        Room::addEnemy();
    }

}

std::vector<std::string> Room::getCardAsStringVector(Coords playerPosition) {
    std::vector<std::string> results ={
        "#######|",
        "#######|",
        "#######|"
    };
    if (m_visited){
        std::string entrances = getEntrances();
        //pick which entrances to draw based on the entrances index of the card
        //0101 would fill walls on north and south sides with "#"
        std::string north = (entrances.at(0) == '1')? " ":"#";
        std::string east = (entrances.at(1) == '1')? "  ":" #";
        std::string south = (entrances.at(2) == '1')? " ":"#";
        std::string west = (entrances.at(3) == '1')? "  ":"# ";
        char enemy = (m_enemy != nullptr)? m_enemy->getType() : ' ';
        char item = (m_item != nullptr)? m_item->getName().at(0) : ' ';

        std::string player = (playerPosition.x == getPosition().x && playerPosition.y == getPosition().y)? "P":" ";

        //construct the string representation of one room with an Enemy or Item
        results ={
            "###"+north+ "###|",
            west+item +player+ enemy + east+"|",
            "###"+south+ "###|"
        };
    }
    return results;
}


std::string Room::getCardAsString(Coords playerPosition) {
    std::string entrances = getEntrances();
    //pick which entrances to draw based on the entrances index of the card
    //0101 would fill walls on north and south sides with "#"
    std::string north = (entrances.at(0) == '1')? " ":"#";
    std::string east = (entrances.at(1) == '1')? " ":"#";
    std::string south = (entrances.at(2) == '1')? " ":"#";
    std::string west = (entrances.at(3) == '1')? " ":"#";
    std::string enemy = (m_enemy != nullptr)? std::to_string(m_enemy->getType()):" ";

    //construct the string representation of one room with an Enemy or Item
    std::string results =
    "###"+north+"###|\n"+
    "#  "   +   " "+enemy+" #|\n"+
    west+ "     "+east+"|\n"+
    "#  "   +    "   #|\n"+
    "###"+south+"###|\n"+
    "-------";
    return results;
}

void Room::pickUpItem(Player* player) {
    Item* item = getItem();
    Inventory* inventory = player->getInventory();
    TerminalManager* term = TerminalManager::getInstance();
    if (inventory->isFull()) {

        term->writeImmediateOutput("Inventory is full");
    }else {
        if (item != nullptr) {
            term->writeImmediateOutput("picked up: " + item->getName());
            inventory->addItem(item);
            m_item = nullptr;
        }
        else {
            term->writeImmediateOutput("No item here!");
        }
    }
}

void Room::makeDragonCard() {
    if (Helper::s_discoveredCards > 5 && !Helper::s_dragonSpawned) {
        Enemy* dragon = Enemy::createEnemy(m_position, 'd',nullptr);
        delete getEnemy();
        m_enemy = dragon;
        Helper::s_dragonSpawned = true;
    }
}