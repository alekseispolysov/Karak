//
// Created by Aleksei on 02.11.2025.
//

/**
 @file Fight.cpp
 @brief This file handles implementation of a fight
 @details First thing what happens, the fight is created. After that function resolveFight returns result of a fight. Then Fight object can be destroyed
 */

#include "Fight.h"

Fight::Fight(Player *player, Enemy *enemy) {
    m_player = player;
    m_enemy = enemy;/// link for a front-end object
}


/**
 @brief Function that handles the fight
 @details Returns W - for player win, D - for draw, L - if player have lost, R - if player have run from the fight
 */
char Fight::resolveFight() {
    printFightInfo();

    char inputFromPlayer = ' ';

    // loop is here in order to ask player for an inventory. If he chooses to open it, we need ask player again for a battle menu
    // this here too can be manged via function I think
    do {
        inputFromPlayer = fightMenu();

        if (inputFromPlayer == 'i') {
            // get all possible things, that player can use in inventory
            manageInventoryInFight();
        }
    } while (inputFromPlayer == 'i');


    inputFromPlayer = determineEscapeOpportunity(inputFromPlayer);
    char fightResult = inputFromPlayer;

    if (inputFromPlayer == 'a') {
        fightResult = attackStage();
    }

    return fightResult;

}



void Fight::printResultMessage(int playerRoll, int playerPower, int enemyPower, char result, std::string additionalFightInfo) {
    auto terminalManager = TerminalManager::getInstance();
    if (result == 'R') {
        terminalManager->writeImmediateOutput("You have succesefully escaped the fight!");

    } else {
    terminalManager->clearTty();
    std::string text = std::string("Your finale power is: ") + std::to_string(playerPower);
    terminalManager->writeImmediateOutput("Your roll is: " + std::to_string(playerRoll));
    terminalManager->writeImmediateOutput(text);
    // convert to one string before sending?
    text = std::string("Monster power is: ") + std::to_string(enemyPower);
    terminalManager->writeImmediateOutput(text);
    terminalManager->writeImmediateOutput(additionalFightInfo);
    if (result == 'W') {
        terminalManager->writeImmediateOutput("You have won the fight!");
    }
    if (result == 'D') {
        terminalManager->writeImmediateOutput("You have a draw. You need to retreat!");
    }
    if (result == 'L') {
        terminalManager->writeImmediateOutput("You have lost the fight... You need to retreat!");
    }

    }
    terminalManager->waitForEnter();
    terminalManager->clearTty();
}

void Fight::printFightInfo() {
    int enemyPower = m_enemy->getPower();
    enemyPower = m_player->battleDefenceSpeciality(enemyPower, m_enemy->getType());
    auto terminalManager = TerminalManager::getInstance();
    terminalManager->clearTty();
    terminalManager->writeImmediateOutput("### Fight has begun! ###");
    //get info about enemy

    // name, damage, description
    terminalManager->writeImmediateOutput("Looks like a " + m_enemy->getName() + " approaches you.");
    terminalManager->writeImmediateOutput(m_enemy->getFightImage());
    terminalManager->writeImmediateOutput(m_enemy->getDescription());
    terminalManager->writeImmediateOutput("Power of the enemy: " + std::to_string(enemyPower));
    terminalManager->writeImmediateOutput("Number of lives that you have: " + std::to_string(m_player->getLives()) + "\n");
}

/// a - attack, r - run, i - invenotory, q - quit the game
char Fight::fightMenu() {
    const std::vector<std::pair<char, std::string>> fightMenu{
                                        { 'a', "to attack the enemy" },
                                        { 'i', "to pick an item to use" },
                                        { 'r', "to run from the fight" },
                        };

    return TerminalManager::getInstance()->actionMenu(fightMenu);
}

void Fight::manageInventoryInFight() {
    std::vector<Item*> inventoryItems = m_player->getInventory()->getAllItems();
    Item* inventoryItem = m_player->getInventory()->manageInventory();
    auto terminalManager = TerminalManager::getInstance();

    // if item has been chosen, or items exist:
    if (inventoryItem != nullptr) {
        char inventoryItemType = inventoryItem->getType();

        // healing potion
        if (inventoryItemType == 'p') {
            terminalManager->writeImmediateOutput("You have used healing potion!");
            for (int countOfLivesInPotion = 0; countOfLivesInPotion < inventoryItem->getPower(); ++countOfLivesInPotion) {
                m_player->addLive();
            }

        }
        // magical scrolls
        if (inventoryItemType == 's') {
            if (m_player == dynamic_cast<Mage*>(m_player)) {
                terminalManager->writeImmediateOutput("You cannot use attack magic scrolls as mage, because they are already counted up into your attack!");
            } else {
                m_player->setPlayerTemporaryBuff(inventoryItem->getPower());
                terminalManager->writeImmediateOutput("You have used your magic scroll to increase your attack by: " + std::to_string(inventoryItem->getPower()) + " points!");
            }
        }
        if (inventoryItemType == 'w') {
            terminalManager->writeImmediateOutput("You cannot use passive items in a fight! They are already used in your attack.");
        }
        // remove item from players inventory after use
        if ((!(m_player == dynamic_cast<Mage*>(m_player)) && inventoryItemType == 's') || inventoryItemType=='p') {
            m_player->getInventory()->removeItemByPointer(inventoryItem);
        }
    }
}

/// roll random number between 1 - 12 and if this number is bigger than 9 player will run away
char Fight::determineEscapeOpportunity(char inputFromPlayer) {
    if (inputFromPlayer == 'r') {
        int playerRoll = Random::rollRandom();

        if (playerRoll > 9) {
            printResultMessage(0, 0, 0, 'R');
            return 'R';
        } else {
            TerminalManager::getInstance()->writeImmediateOutput("This time you have not managed to escape... It's time for a battle!");
            TerminalManager::getInstance()->waitForEnter();
            inputFromPlayer = 'a';
        }
    }
    return inputFromPlayer;
}

char Fight::knightResolve(int playerAdditionalPower, int playerTmpBuff, int enemyPower) {
    int playerRoll = Random::rollRandom();
    int playerFinalPower = playerRoll + playerAdditionalPower + playerTmpBuff;


    if (playerFinalPower > enemyPower) {
        printResultMessage(playerRoll, playerFinalPower, enemyPower,'W', "Your special ability - roll two times, helped you to win the fight!");
        return 'W';
    }
    if (playerFinalPower == enemyPower) {
        printResultMessage(playerRoll, playerFinalPower, enemyPower, 'D', "Your special ability - roll two times, helped you to get a draw.");
        return 'D';
    }
    else {
        printResultMessage(playerRoll, playerFinalPower, enemyPower, 'L', "Your special ability - roll two times, did not helped you this time.");
        return 'L';
    }
}

char Fight::attackStage() {
    // enemy power calculation
    int enemyPower = m_enemy->getPower();
    enemyPower = m_player->battleDefenceSpeciality(enemyPower, m_enemy->getType());
    int armorDefenceBonus = 0;
    enemyPower -= armorDefenceBonus;

    // calculating players power
    int playerRoll;
    playerRoll = Random::rollRandom();
    int playerAdditionalPower = m_player->battleAttackSpeciality();
    int passiveAttackBonus = m_player->calculatePassiveDamageFromInventoryItems();
    playerAdditionalPower += passiveAttackBonus;
    int playerTmpBuff = m_player->getPlayerTemporaryBuffAndRemoveIt();

    int playerFinalPower = playerRoll + playerAdditionalPower + playerTmpBuff;

    if ((playerFinalPower > enemyPower) or ((playerFinalPower == enemyPower) and m_player == dynamic_cast<Robber*>(m_player))) {
        if ((playerRoll + playerAdditionalPower) == enemyPower and m_player == dynamic_cast<Robber*>(m_player)){
            printResultMessage(playerRoll, playerFinalPower, enemyPower,'W', "Robber spec: she wins, even if monster is as powerful as she!");
        }
        else {
            printResultMessage(playerRoll, playerFinalPower, enemyPower, 'W');
        }
        return 'W';
    } else if ((playerFinalPower) == enemyPower) {

        char necroResolve = m_player->resolveNecro((playerRoll + playerAdditionalPower), enemyPower);
        if (necroResolve != 'N') {
            if (necroResolve == 'W' && playerFinalPower < enemyPower) {
                playerFinalPower = enemyPower+1;
            }
            printResultMessage(playerRoll, playerFinalPower, enemyPower, necroResolve);
            if (necroResolve == 'L') {
                m_player->loseLive();
            }
            return necroResolve;
        }

        char knightResolvePlayerReturn = m_player->resolveKnight(playerFinalPower, enemyPower);
        if (knightResolvePlayerReturn != 'N') {
            if (knightResolvePlayerReturn == 'D') {
                printResultMessage(playerRoll, playerFinalPower, enemyPower, 'D');
                return 'D';
            } else {
                char knightResolveResult = knightResolve(playerAdditionalPower, playerTmpBuff, enemyPower);
                if (knightResolveResult == 'L') {
                    m_player->loseLive();
                }
                return knightResolveResult;
            }
        }
        printResultMessage(playerRoll, playerFinalPower, enemyPower,'D');
        return 'D';
    } else {
        // necro functionality
        char necroResolve = m_player->resolveNecro((playerRoll + playerAdditionalPower), enemyPower);
        if (necroResolve != 'N') {
            printResultMessage(playerRoll, playerFinalPower, enemyPower, necroResolve);
            if (necroResolve == 'L') {
                m_player->loseLive();
            }
            return necroResolve;
        }

        // knight functionality
        if (m_player == dynamic_cast<Knight*>(m_player)) {
            // recalculate damage again
            char knightResolveResult = knightResolve(playerAdditionalPower, playerTmpBuff, enemyPower);
            if (knightResolveResult=='L') {
                m_player->loseLive();
            }
            return knightResolveResult;
        }

        printResultMessage(playerRoll, playerFinalPower,enemyPower, 'L');

        m_player->loseLive();

        return 'L';
    }

}


Fight::~Fight() {
}
