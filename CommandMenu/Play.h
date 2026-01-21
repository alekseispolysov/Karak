//
// Created by janhavlis on 06.12.25.
//
#ifndef PLAY_H
#define PLAY_H
#include "MenuCommand.h"
#include "../Game.h"
class MainMenu; // Forward declaration

/**
 * @brief Menu command for starting the game.
 */
class Play: public MenuCommand {
public:
    /**
     * @brief Constructs a Play command.
     */
    Play();

    /**
     * @brief Executes the play command logic.
     *
     * @param game Reference to Game pointer that may be modified.
     * @return Result of play command execution.
     */
    bool executeLogic(Game*& game) override;
};
#endif //PLAY_H
