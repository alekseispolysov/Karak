#include "MenuCommand.h"

MenuCommand::MenuCommand(char option, std::string description) {
    m_option = option;
    m_description = description;
}

char MenuCommand::getOption(){
    return m_option;
}

std::string MenuCommand::getDescription() {
    return m_description;
}

bool MenuCommand::execute(Game*& game) {
    TerminalManager* tty = TerminalManager::getInstance();
    tty->clearTty();

    bool result = executeLogic(game);

    tty->waitAndClear();

    return result;
}
