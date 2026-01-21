//
// Created by admin on 11/25/2025.
//

#ifndef PROJECT_X_MAP_H
#define PROJECT_X_MAP_H
#include <iomanip>
#include <vector>
#include "Helper.h"
#include "Step.h"

#include "../PlayerFightImplementation/Player.h"
#include "../PlayerFightImplementation/Enemy.h"
#include "../InventoryImplementation/Inventory.h"
#include "Tile.h"
#include "../FrontendImplementation/TerminalManager.h"
class Map {
private:
    TerminalManager* m_terminalManagerInstance;
    std::vector<std::vector<Tile*>> m_cards;
    Player* m_player;
    Tile* m_activeCard;
    int m_sizeX, m_sizeY;
    void fillMapWithCards();
    bool isPlayerMage();
    bool canPlaceCard(Step step);
    std::string getMapAsString(std::array<int, 4> fromTo);
    bool isValidPosition(Coords coords);
    Enemy* getEnemyAtPosition(Coords position);
    Tile* getCardAtPosition(Coords position);
    std::string getMapFogOfWar(Coords position);

    std::array<int, 4> getMapRenderOffset(Coords playerPosition);
    bool shouldStartFight(Coords playerPosition);

    void startFight(Player* player, Enemy* enemy);
    bool canMovePlayerInDirection(char dir);
    bool canLeaveInDir(char direction);
    bool areCardsConnectedInDirection(Tile* playerCard, Tile* targetCard,char direction);
    Tile* getCardInDirection(char direction);
    Tile* getPlayerCard();
    void playerCardSelection(Step step);
    void setStarterCard();

public:
    Map(int sizeX, int sizeY, Player* player);
    ~Map();
    Player* getPlayer();

    std::vector<int>getSize();

    void drawMap();
    void drawFogOfWar();

    void movePlayer(char direction);

    void pickUpItemOnCard();
};

#endif //PROJECT_X_MAP_H
