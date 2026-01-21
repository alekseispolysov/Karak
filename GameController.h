#ifndef TEST_GAMECONTROLLER_H
#define TEST_GAMECONTROLLER_H

#include "FrontendImplementation/TerminalManager.h"
#include <iostream>
#include <string>
#include "Game.h"
#include "MainMenu.h"
#include "CommandMenu/Menu.h"

// Forward declarations
class CommandFactory;

class GameController {
private:
    /**
    * @brief Private constructor (singleton).
    */
    static GameController* s_instance;
    GameController();

    CommandFactory* m_factory = nullptr;      // factory to create commands
    Menu*           m_commandMenu = nullptr;  // new menu
    Game*           m_game = nullptr;         // game instance
    TerminalManager* m_term = nullptr;

public:
    /**
    * @brief Returns instance of GameController.
    *
    * When is not existing, then creates it.
    *
    * @return Pointer to GameController instance.
    */
    static GameController* getInstance();

    /**
     * @brief Starts the whole loop.
     */
    void start();

    ~GameController();
};

#endif //TEST_GAMECONTROLLER_H
