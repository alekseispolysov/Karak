//
// Created by admin on 11/25/2025.
//

#include "Tile.h"

#include "Helper.h"
#include <iomanip>
#include "../PlayerFightImplementation/Random.h"
void Tile::setRandomEntrances() {
    // randomly select how many entrances will the room have
    m_cardType = Random::rollRandom(0,Helper::s_allTypesSize - 1);

    // randomly select the rotation of the room
    int entrancesIndex = Random::rollRandom(0,Helper::getSizeByTypeIndex(m_cardType) -1)  ;
    Tile::m_cardTypeIndex = entrancesIndex;
    // write the type and rotation into a pair (example {0, "1111"}). The string of 1s and 0s
    // represents the entrances starting in order Nort East South West.
    // 1 represents the entrance, 0 represents a wall
    m_typeEntrances = {{m_cardType,Helper::allTypes.at(m_cardType).at(entrancesIndex)}};
};

Tile::Tile() {
    setRandomEntrances();
    m_visited = false;
}
Tile::~Tile() {
}

void Tile::setPosition(Coords coords) {
    m_position = coords;
}

int Tile::getCardIndex() {
    return m_cardTypeIndex;
}
int Tile::getCardType() {
    return m_cardType;
}
void Tile::setCardIndex(int index) {
    m_cardTypeIndex = index;
}
void Tile::makeStarterCard() {
    m_cardType = 0;
    m_cardTypeIndex = 0;
    setVisited();
}

void Tile::rotateCard() {
    int cardIndex = getCardIndex();
    int cardType = getCardType();
    cardIndex = (cardIndex + 1) % Helper::allTypes[cardType].size();
    setCardIndex(cardIndex);
}

std::string Tile::getCardAsString(Coords playerPosition) {
    std::string entrances = getEntrances();
    std::string north = (entrances.at(0) == '1')? " ":"#";
    std::string east = (entrances.at(1) == '1')? "   ":"###";
    std::string south = (entrances.at(2) == '1')? " ":"#";
    std::string west = (entrances.at(3) == '1')? "   ":"###";
    
    std::string results =
    "###"+north+"###\n"+
    "###"+north+"###\n"+
    west+ " "+east+"\n"+
    "###"+south+"###\n"+
    "###"+south+"###\n";
    return results;
}


std::vector<std::string> Tile::getCardAsStringVector(Coords playerPosition) {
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
        std::string player = (playerPosition.x == getPosition().x && playerPosition.y == getPosition().y)? "p":" ";
        results ={
            "###"+north+"###|",
            ""+west+ player+east+"|",
            "###"+south+"###|"

        };
    }
    return results;
}

std::string Tile::getEntrances() {
    return Helper::allTypes.at(m_cardType).at(m_cardTypeIndex);
}
void Tile::setVisited() {
    Helper::s_discoveredCards++;
    m_visited = true;
}

bool Tile::canMoveInDirection(char direction) {
    return checkValidEntrance(direction);
}

bool Tile::checkValidEntrance(char direction) {
    std::string entrances = getEntrances();
    std::map<char,char> directionMap = {
        {'N', entrances[0]},
        {'E', entrances[1]},
        {'S', entrances[2]},
        {'W', entrances[3]},
        {'n', entrances[0]},
        {'e', entrances[1]},
        {'s', entrances[2]},
        {'w', entrances[3]}
    };
   return directionMap[direction] == '1';
}

Coords Tile::getPosition() {
    return m_position;
}


bool Tile::getVisited() {
    return m_visited;
}

void Tile::makeDragonCard() {
}
