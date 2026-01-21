//
// Created by janhavlis on 06.12.25.
//
#ifndef QUIT_H
#define QUIT_H
#include "MenuCommand.h"

/**
 * @brief Menu command for quitting the application.
 */
class Quit: public MenuCommand {
public:
    /**
     * @brief Constructs a Quit command.
     */
    Quit();

    /**
     * @brief Executes the quit command logic.
     *
     * @param game Reference to Game pointer that may be modified.
     * @return Result of quit command execution.
     */
    bool executeLogic(Game*& game) override;
};
#endif //QUIT_H
