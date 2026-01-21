//
// Created by janhavlis on 06.12.25.
//

#ifndef GAME_H
#define GAME_H

#include "FrontendImplementation/TerminalManager.h"
#include "FrontendImplementation/StatusBar.h"
#include "GameDispatcher.h"
#include "MapImplementation/Map.h"
#include "PlayerFightImplementation/Coords.h"
#include "PlayerFightImplementation/Player.h"

#include <string>
#include <unordered_map>

/*
 * @brief Setups game and handles its loop.
 */
class Game {
private:
    TerminalManager* m_tty;
    GameDispatcher* m_dispatcher;
    StatusBar* m_statusBar;
    Player* m_player;
    Map* m_map;

public:
    ~Game();

    /*
     * @brief Result of the game loop.
     */
    enum class GameResult {
        Win,
        Lose,
        Exit,
    };
    /*
     * @brief Setups game based on player type.
     *
     * @param playerType Char representing one player type.
     */
    Game(char playerType);

    /*
     * @brief Main game loop.
     * Gets main commands and handeles them.
     *
     * @return Result of the game.
     */
    GameResult loop();
};


#endif //GAME_H
