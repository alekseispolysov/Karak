//
// Created by janhavlis on 06.12.25.
//

#include "MainMenu.h"
#include "FrontendImplementation/TerminalManager.h"

char MainMenu::choosePlayerType() {
    TerminalManager::getInstance()->writeImmediateOutput("Choose a player type.");

    const std::vector<std::pair<char, std::string>> actionMap{
                    { 'r', "choose: \x1B[1m Robber    \x1B[0m \n Wins ties in combat and may choose whether to engage enemies when entering a room" },
                    { 'm', "choose: \x1B[1m Mage      \x1B[0m \n Offensive scrolls are not consumed when used and can move through walls (but not through the map borders)" },
                    { 'k', "choose: \x1B[1m Knight    \x1B[0m \n May roll twice in combat, with the second roll being the one that counts, and has extra bonus chances: 1/3 to add +1, 1/6 to add +2, 1/18 to add +3"},
                    { 's', "choose: \x1B[1m Swordsman \x1B[0m \n Always rolls with +1 and enemies always have –1 strength against him"},
                    { 'n', "choose: \x1B[1m Necromant \x1B[0m \n May sacrifice HP to roll again if he fails to defeat a monster and is +2 stronger against undead (Skeleton, Zombie, Mummy)"}
    };
    char type = TerminalManager::getInstance()->actionMenu(actionMap);

    return type;
}

void MainMenu::looseScreen() {TerminalManager::getInstance()->writeImmediateOutput("You loose!!!");}

void MainMenu::winScreen() {TerminalManager::getInstance()->writeImmediateOutput("You won.");}

bool MainMenu::continueScreen() {
    TerminalManager::getInstance()->writeImmediateOutput("Do you wish to continue?");

    const std::vector<std::pair<char, std::string>> actionMap = {
                    { 'y', "continue" },
                    { 'n', "start a new game" }
    };
    char choice = TerminalManager::getInstance()->actionMenu(actionMap);

    return (choice == 'y');
}
