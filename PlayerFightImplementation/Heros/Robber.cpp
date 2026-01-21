//
// Created by Aleksei on 23.11.2025.
//

#include "Robber.h"

bool Robber::wantToFight() {

    const std::vector<std::pair<char, std::string>> actionMap{
                    { 'y', "to start the fight." },
                    { 'n', "not to engage" },
    };

    TerminalManager::getInstance()->writeImmediateOutput("As a robber you have a special ability. You can choose if you want to fight or not.");
    TerminalManager::getInstance()->writeImmediateOutput("Do you want to fight?");
    char option = TerminalManager::getInstance()->actionMenu(actionMap);

    bool result;
    if (option == 'y') {
        result = true;
    } else if (option == 'n') {
        result = false;
    } else {
        result = true;
    }

    return result;

}
