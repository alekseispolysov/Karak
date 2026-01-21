//
// Created by janhavlis on 06.12.25.
//
#ifndef MENU_H
#define MENU_H
#include <memory>
#include <vector>
#include "MenuCommand.h"
#include "../Game.h"
#include "CommandFactory.h"

/**
 * @brief Manages menu display and command selection.
 */
class Menu {
private:
    std::vector<MenuCommand*> m_commands = {}; ///< List of available menu commands
    std::string m_title; ///< Title of the menu
    MenuCommand* m_currentCmd = nullptr; ///< Currently selected command

    /**
     * @brief Prompts user to choose a menu option and sets current command.
     */
    void chooseOption();
public:
    /**
     * @brief Constructs a Menu.
     *
     * @param title Title text to display for the menu.
     * @param factory Pointer to CommandFactory for creating menu commands.
     */
    Menu(const std::string& title, CommandFactory* factory);

    /**
     * @brief Destructor for Menu.
     */
    ~Menu();

    /**
     * @brief Displays the menu and handles user interaction.
     *
     * @param game Reference to Game pointer that may be modified.
     * @return True if menu should continue, false otherwise.
     */
    bool showMenu(Game*& game);
};
#endif //MENU_H
