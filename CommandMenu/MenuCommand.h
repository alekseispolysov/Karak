//
// Created by janhavlis on 06.12.25.
//
#ifndef MENU_COMMAND_H
#define MENU_COMMAND_H
#include <string>
#include "../FrontendImplementation/TerminalManager.h"
#include "../Game.h"

/**
 * @brief Abstract base class for menu commands.
 */
class MenuCommand {
    char m_option; ///< Character option for selecting this command
    std::string m_description; ///< Description text for the command
public:
    /**
     * @brief Constructs a MenuCommand.
     *
     * @param option Character representing the menu option.
     * @param Description Description text for the command.
     */
    MenuCommand(char option, std::string Description);

    /**
     * @brief Virtual destructor for MenuCommand.
     */
    virtual ~MenuCommand() = default;

    /**
     * @brief Gets the option character.
     *
     * @return Character option for this command.
     */
    char getOption();

    /**
     * @brief Gets the description text.
     *
     * @return Description string for this command.
     */
    std::string getDescription();

    /**
     * @brief Executes the command.
     *
     * @param game Reference to Game pointer that may be modified.
     * @return Result of command execution.
     */
    bool execute(Game*& game);

    /**
     * @brief Pure virtual method for command-specific logic.
     *
     * @param game Reference to Game pointer that may be modified.
     * @return Result of command logic execution.
     */
    virtual bool executeLogic(Game*& game) = 0;
};
#endif //MENU_COMMAND_H
