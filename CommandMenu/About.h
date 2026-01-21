//
// Created by janhavlis on 06.12.25.
//
#ifndef ABOUT_H
#define ABOUT_H
#include "MenuCommand.h"

/**
 * @brief Handles display of About section.
 */
class About: public MenuCommand {
public:
    /**
     * @brief Constructs an About command.
     */
    About();

    /**
     * @brief Executes the about command logic.
     *
     * @param game Reference to Game pointer that may be modified.
     * @return Result of about command execution.
     */
    bool executeLogic(Game*& game) override;
};
#endif //ABOUT_H
