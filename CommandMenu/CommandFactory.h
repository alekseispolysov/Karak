//
// Created by janhavlis on 06.12.25.
//
#ifndef COMMAND_FACTORY_H
#define COMMAND_FACTORY_H

class MenuCommand;
class MainMenu;

/**
 * @brief Factory class for creating menu command objects.
 */
class CommandFactory {
public:
    /**
     * @brief Constructs a CommandFactory.
     */
    CommandFactory();

    /**
     * @brief Creates a Play command.
     *
     * @return Pointer to a new Play command object.
     */
    MenuCommand* createPlayCommand();

    /**
     * @brief Creates an About command.
     *
     * @return Pointer to a new About command object.
     */
    MenuCommand* createAboutCommand();

    /**
     * @brief Creates a Quit command.
     *
     * @return Pointer to a new Quit command object.
     */
    MenuCommand* createQuitCommand();
};

#endif //COMMAND_FACTORY_H
