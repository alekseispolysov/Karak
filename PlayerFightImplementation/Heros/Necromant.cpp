//
// Created by Aleksei on 23.11.2025.
//

#include "Necromant.h"

void Necromant::takeLives(int lives) {

    m_lives -= lives;
}

bool Necromant::canSpendLives(int lives) {
    if (m_lives <= lives) {
        return false;
    }
    return true;
}

char Necromant::resolveNecro(int playerRoll, int enemyRoll) {

    // compare how much is it away from wining
    int remainingLives = enemyRoll - playerRoll + 1;
    // check if necro has that many lives
    bool canWin = canSpendLives(remainingLives);
    // if yes ask a player, if he wants to spend his lives on winning the fight
    if (!canWin) {
        if (playerRoll == enemyRoll) {
            return 'D';
        }
        return 'L';
    }
    TerminalManager::getInstance()->writeImmediateOutput("Fight results are not quite complete...");
    TerminalManager::getInstance()->writeImmediateOutput("Your power is: " + std::to_string(playerRoll));
    TerminalManager::getInstance()->writeImmediateOutput("Enemy power is: " + std::to_string(enemyRoll));
    TerminalManager::getInstance()->writeImmediateOutput("As a Necromant you have special ability - exchange your lives for win in the fight. Each live is +1 to roll.");
    TerminalManager::getInstance()->writeImmediateOutput(std::string("Do you wan to spend your lives to win this fight? Number of lives required:") + std::to_string(remainingLives));

    const std::vector<std::pair<char, std::string>> actionMap{
                                { 'y', "to win the fight by spending lives" },
                                { 'n', "not spend lives and lose or agree for a draw" },
                };

    char option = TerminalManager::getInstance()->actionMenu(actionMap);

    if (option == 'y') {
        takeLives(remainingLives);

        return 'W';

    } else {
        if (playerRoll == enemyRoll) {
            return 'D';
        }
        return 'L';
    }
}

int Necromant::battleDefenceSpeciality(int enemyDamage, char enemyType) {
    if (enemyType == 'u' || enemyType == 's' || enemyType == 'z') {
        enemyDamage -= 2;
    }

    return enemyDamage;
}
