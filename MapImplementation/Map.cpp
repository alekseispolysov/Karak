//
// Created by admin on 11/12/2025.
//

#include "Map.h"
#include "Hallway.h"
#include "Room.h"
#include "Step.h"
#include "../PlayerFightImplementation/Fight.h"
#include "../FrontendImplementation/TerminalManager.h"
#include "tileFactory.h"

Map::Map(int sizeX, int sizeY, Player* player) {
    m_terminalManagerInstance = TerminalManager::getInstance();
    m_sizeX = sizeX;
    m_sizeY = sizeY;
    m_player = player;

    fillMapWithCards();
    setStarterCard();
    Helper::s_looseState = false;
    Helper::s_winstate = false;
    Helper::s_discoveredCards = 0;
    Helper::s_dragonSpawned = false;
}

Map::~Map() {
    for(std::vector<Tile*> cardRow: Map::m_cards ) {
        for(Tile* card : cardRow) {
            delete card;
        }
    }
}
void Map::fillMapWithCards() {
    m_cards = {};
    tileFactory *tile_factory = new tileFactory();
    for (int rows = 0; rows < m_sizeX;rows++) {
        std::vector<Tile*> cardRow ={};
        for (int columns = 0; columns < m_sizeY; columns++ ) {

            Coords tilePosition = {rows,columns};
            Tile *card;
            if (columns == 0 && rows == 0) {
                card = new Room();
            } else {
                card = tile_factory->createRandomTile();
            }

            card->setPosition(tilePosition);
            cardRow.push_back(card);
        }
        m_cards.push_back(cardRow);
    }
    delete tile_factory;
}
void Map::setStarterCard() {
    int startX = m_sizeX/2;
    int startY = m_sizeY/2;
    Coords currentPos;
    currentPos.x = startX;
    currentPos.y = startY;

    Tile* playerCard = getPlayerCard();


    playerCard->makeStarterCard();
}

//



Tile* Map::getCardAtPosition(Coords position) {
    return m_cards.at(position.x).at(position.y);
}

bool Map::isValidPosition(Coords coords) {
    return (0 <= coords.x && coords.x < m_sizeX) &&
            (0<= coords.y && coords.y < m_sizeY);
}

std::array<int, 4> Map::getMapRenderOffset(Coords playerPosition) {
    int positionX = playerPosition.x;
    int positionY = playerPosition.y;
    std::array<int, 4> mapRenderOffset;
    int distance = 1;
    mapRenderOffset[0] = ( isValidPosition(Coords{positionX-distance,positionY}) )? positionX-distance: positionX;
    mapRenderOffset[1] = ( isValidPosition(Coords{positionX, positionY-distance}) )? positionY-distance: positionY;
    mapRenderOffset[2] = ( isValidPosition(Coords{positionX+distance, positionY}) )? positionX+distance: positionX;
    mapRenderOffset[3] = ( isValidPosition(Coords{positionX, positionY+distance}) )? positionY+distance: positionY;
    return mapRenderOffset;
}

std::string Map::getMapAsString(std::array<int, 4> positions ){
    std::string mapAsString = "";
    Tile* currentCard = nullptr;
    auto playerCurrentPosition = m_player->getCurrentPos();
    //loop through each card and add their string representations to the map string

    int rowSizeOfCard = m_cards.at(0).at(0)->getCardAsStringVector(playerCurrentPosition).size();
    for (int positionX=positions[0]; positionX <= positions[2] ; positionX++) {
        for (int rowIndex= 0; rowIndex < rowSizeOfCard; rowIndex++) {
            std::string rowString ="|";
            for (int positionY=positions[1]; positionY <= positions[3]; positionY++) {
                currentCard= m_cards.at(positionX).at(positionY);
                rowString += currentCard->getCardAsStringVector(playerCurrentPosition)[rowIndex];
            }
            mapAsString+= rowString+"|\n";
        }
    }
    return mapAsString;
}

std::string Map::getMapFogOfWar(Coords position) {
    std::array<int, 4> offsetAroundPlayer = getMapRenderOffset(position);
    return getMapAsString(offsetAroundPlayer);
}

void Map::drawMap() {
    m_terminalManagerInstance->clearTty();
    m_terminalManagerInstance->writeImmediateOutput(getMapAsString({0,0,m_sizeX-1,m_sizeY-1}));
}
void Map::drawFogOfWar() {
    m_terminalManagerInstance->writeImmediateOutput( getMapFogOfWar(getPlayer()->getCurrentPos()) );
}

std::vector<int> Map::getSize() {
    return {m_sizeX,m_sizeY};
}
Player *Map::getPlayer() {
    return m_player;
}

Enemy *Map::getEnemyAtPosition(Coords position) {
    Enemy* enemy = nullptr;
    Tile* tile = m_cards[position.x][position.y];
    enemy = tile->getEnemy();
    return enemy;
}

bool Map::shouldStartFight(Coords playerPosition){
    return  getEnemyAtPosition(playerPosition) != nullptr && m_player->wantToFight();
}

void Map::startFight(Player *player, Enemy *enemy) {
    Tile* currentCard = getPlayerCard();
    drawFogOfWar();

    if (shouldStartFight(player->getCurrentPos())) {
        Fight* fight = new Fight(m_player,enemy);
        char result = fight->resolveFight();

        switch (result) {
            case 'W':
                if (enemy->getType() == 'd') {
                    Helper::s_winstate = true;
                }
                currentCard->createItem();
                currentCard->removeEnemy();
                break;
            default:
                if (m_player->getLives() <= 0) {
                    Helper::s_looseState = true;
                }
                player->moveBack();
                break;
        }
        delete(fight);
    }
}

Tile *Map::getCardInDirection(char direction) {
    std::map<char, Coords> directionToPositonMap = {
        {'N',{-1,0}},
        {'E',{0,1}},
        {'S',{1,0}},
        {'W',{0,-1}},
        {'n',{-1,0}},
        {'e',{0,1}},
        {'s',{1,0}},
        {'w',{0,-1}}
    };
    Coords directionPosition = directionToPositonMap[direction];
    Coords playerPosition = m_player->getCurrentPos();
    Coords targetPosition = {
        playerPosition.x+ directionPosition.x,
        playerPosition.y+ directionPosition.y};

    if (isValidPosition(targetPosition)){
        return m_cards[targetPosition.x][targetPosition.y];
    }
    return nullptr;
}

bool Map::canMovePlayerInDirection(char dir) {
    Tile* cardToMoveTo = getCardInDirection(dir);
    Tile* playerCard = getCardAtPosition(m_player->getCurrentPos());
    if (cardToMoveTo) {
        if (canLeaveInDir(dir) && !cardToMoveTo->getVisited()) {
            return true;
        }
        if (areCardsConnectedInDirection(playerCard,cardToMoveTo,dir)) {
            return true;
        }else if ( isPlayerMage() && cardToMoveTo->getVisited()) {
            return true;
        }
    }
    return  false;
}

bool Map::areCardsConnectedInDirection(Tile* playerCard, Tile* targetCard,char direction) {
    std::map<char, int> directionToEntraceMap = {
        {'N',0},
        {'E',1},
        {'S',2},
        {'W',3},
        {'n',0},
        {'e',1},
        {'s',2},
        {'w',3}
    };
    int entranceIndex = directionToEntraceMap[direction];
    char playerCardEntrance = playerCard->getEntrances().at(entranceIndex);
    char targetCardEntrance = targetCard->getEntrances().at((entranceIndex+2)%4);

    if (playerCardEntrance == '1' && (playerCardEntrance == targetCardEntrance) ) {
        return true;
    }
    return false;
}

void Map::movePlayer(char direction) {
    m_terminalManagerInstance->clearTty();

    if (canMovePlayerInDirection(direction)) {
        Tile* cardToMoveTo = getCardInDirection(direction);
        Coords positionToMoveTo = cardToMoveTo->getPosition();
        m_player->move(positionToMoveTo.x,positionToMoveTo.y);

        //replace function parameter with char
        Step step {cardToMoveTo,direction};

        if (!cardToMoveTo->getVisited()) {
            playerCardSelection(step);
        }
        if (cardToMoveTo->getEnemy()) {
            startFight(m_player, cardToMoveTo->getEnemy());
        }
    }
    else {
        m_terminalManagerInstance->writeImmediateOutput("Cant move there");
    }
}


bool Map::canLeaveInDir(char direction) {
    Tile* playerCard = getCardAtPosition(m_player->getCurrentPos());
    return playerCard->checkValidEntrance(direction);
}

Tile* Map::getPlayerCard() {
    return getCardAtPosition(m_player->getCurrentPos());
}

void Map::playerCardSelection(Step step) {
    step.steppedOn->setVisited();
    char playerInput;
    bool canPlace;
    step.steppedOn->makeDragonCard();

    m_terminalManagerInstance->clearTty();
    drawFogOfWar();
    bool placedCommand = false;
    while (placedCommand == false) {
        const std::vector<std::pair<char, std::string>> actionMap{
                { 'p', "go place the card" },
                { 'r', "to rotate the card" },
        };
        playerInput = m_terminalManagerInstance->actionMenu(actionMap);

        if (playerInput == 'r' || playerInput == 'R') {
            step.steppedOn->rotateCard();
        }
        canPlace = canPlaceCard(step);
        m_terminalManagerInstance->clearTty();
        drawFogOfWar();

        if (playerInput == 'p') {
            if (!canPlace) {
                m_terminalManagerInstance->writeImmediateOutput( "Cant place the card like that" );
            }else {
                m_terminalManagerInstance->clearTty();
                placedCommand = true;
            }

        }
    }

}

bool Map::canPlaceCard(Step step) {
    std::map<char, char> directionToOppositeIndexMap = {
        {'N','S'},
        {'E','W'},
        {'S','N'},
        {'W','E'},
        {'n','s'},
        {'e','w'},
        {'s','n'},
        {'w','e'}
    };
    char oppositeEntranceIndex = directionToOppositeIndexMap[step.dir];
    return canLeaveInDir(oppositeEntranceIndex);
}

void Map::pickUpItemOnCard() {
    getPlayerCard()->pickUpItem(m_player);
}

bool Map::isPlayerMage() {
    return m_player->getHeroType() == 'm';
}
