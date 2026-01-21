//
// Created by janhavlis on 06.12.25.
//

#ifndef MAINMENU_H
#define MAINMENU_H

#include "FrontendImplementation/TerminalManager.h"
#include <string>
#include <unordered_map>

/**
 * @brief Handles the main menu UI.
 */
class MainMenu {
public:
    /**
     * @brief Present user the chyracter type options.
     *
     * @return Char representing character
     */
    static char choosePlayerType();

    /**
     * @brief Displays loose screen.
     */
    static void looseScreen();

    /**
     * @brief Displays win screen.
     */
    static void winScreen();

    /**
     * @brief Asks user whether to continue or start over.
     *
     * @return true if continue.
     */
    static bool continueScreen();
};

#endif //MAINMENU_H
