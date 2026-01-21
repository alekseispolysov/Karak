//
// Created by Aleksei on 02.11.2025.
//


#ifndef KARAKPLAYERFIGHTENEMYIMPLIMENTACE_FIGHT_H
#define KARAKPLAYERFIGHTENEMYIMPLIMENTACE_FIGHT_H

#include <iostream>
#include "Player.h"
#include "Enemy.h"
#include "../FrontendImplementation/TerminalManager.h"
#include <random>
#include "Heros/Necromant.h"
#include "Heros/Swordsman.h"
#include "Heros/Robber.h"
#include "Heros/Knight.h"
#include "Heros/Mage.h"
#include "Random.h"

class Fight {
private:
    Player* m_player;
    Enemy* m_enemy;

public:
    Fight(Player* player, Enemy* enemy);
    char resolveFight();
    ~Fight();

private:
    void printResultMessage(int playerRoll, int playerPower, int enemyPower, char result, std::string additionalFightInfo = "");
    void printFightInfo();
    char fightMenu();
    void manageInventoryInFight();
    char determineEscapeOpportunity(char inputFromPlayer);
    char knightResolve(int playerAdditionalPower, int playerTmpBuff, int enemyPower);
    char attackStage();
};


#endif //KARAKPLAYERFIGHTENEMYIMPLIMENTACE_FIGHT_H