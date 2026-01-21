//
// Created by admin on 11/12/2025.
//

#include "Hallway.h"
#include "Helper.h"
#include "../FrontendImplementation/TerminalManager.h"

Hallway::Hallway(): Tile() {
    setRandomEntrances();
    m_visited = false;
}
Hallway::~Hallway() {
}
Enemy *Hallway::addEnemy() {
    return  nullptr;
}

Item *Hallway::createItem() {
    return nullptr;
}
Item *Hallway::getItem() {
    return nullptr;
}
Enemy *Hallway::getEnemy() {
    return nullptr;
}

std::vector<std::string> Hallway::getCardAsStringVector(Coords playerPosition) {
    std::vector<std::string> results ={
        "#######|",
        "#######|",
        "#######|"
    };
    if (m_visited) {
        std::string entrances = getEntrances();
        std::string north = (entrances.at(0) == '1')? " ":"#";
        std::string east = (entrances.at(1) == '1')? "   ":"###";
        std::string south = (entrances.at(2) == '1')? " ":"#";
        std::string west = (entrances.at(3) == '1')? "   ":"###";
        std::string player = (playerPosition.x == getPosition().x && playerPosition.y == getPosition().y)? "P":" ";
        results ={
            "###"+north+"###|",
            ""+west+ player+east+"|",
            "###"+south+"###|"

        };
    }
    return results;
}

void Hallway::removeEnemy() {

}

void Hallway::makeStarterCard() {
    m_cardType = 0;
    m_cardTypeIndex = 0;
    setVisited();
}

void Hallway::pickUpItem(Player* player) {
    TerminalManager::getInstance()->writeImmediateOutput("No Item here!");
}







