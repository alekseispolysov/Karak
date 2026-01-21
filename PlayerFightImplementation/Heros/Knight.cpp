//
// Created by Aleksei on 23.11.2025.
//

#include "Knight.h"

int Knight::battleAttackSpeciality() {

    int randomRoll = Random::rollRandom(0, 18);

    if (randomRoll < 1) {
        return 3;
    } else if (randomRoll <= 3) {
        return 2;
    } else if (randomRoll > 3 && randomRoll < 10) {
        return 1;
    }

    return 0;
}

char Knight::resolveKnight(int playerPower, int enemyPower) {
    auto terminalManager = TerminalManager::getInstance();

    char userInput;

    if (playerPower == enemyPower) {

        terminalManager->clearTty();
        terminalManager->writeImmediateOutput("It appears you have matched the power of your enemy.");
        terminalManager->writeImmediateOutput("Now you can decide whether you want to continue the fight or retreat:");


        const std::vector<std::pair<char, std::string>> answer{
                                    { 'y', "to try to roll again." },
                                    { 'n', "to exit the fight, while you can." },
                    };
        userInput = terminalManager->actionMenu(answer);

        if (userInput == 'n') {
            return 'D';
        }
    }

    userInput = 'Y';

    return userInput;
}
