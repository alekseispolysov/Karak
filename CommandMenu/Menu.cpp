#include "Menu.h"
#include "MenuCommand.h"
#include "CommandFactory.h"

Menu::Menu(const std::string& title, CommandFactory* factory) {
    m_title = title;

    m_commands.push_back(factory->createPlayCommand());
    m_commands.push_back(factory->createAboutCommand());
    m_commands.push_back(factory->createQuitCommand());
}

Menu::~Menu() {
    for (auto cmd : m_commands) {
        delete cmd;
    }
    m_commands.clear();
}

void Menu::chooseOption() {
    TerminalManager* tty = TerminalManager::getInstance();
    tty->writeImmediateOutput("\n=== " + m_title + " ===\n");

    std::vector<std::pair<char, std::string>> menuOptions = {};
    for (const auto& cmd : m_commands) {
        menuOptions.push_back({cmd->getOption(), cmd->getDescription()});
    }

    char chosenOption = tty->actionMenu(menuOptions);

    m_currentCmd = nullptr;
    for (auto cmd : m_commands) {
        if (cmd->getOption() == chosenOption) {
            m_currentCmd = cmd;
            break;
        }
    }
}

bool Menu::showMenu(Game*& game) {
    chooseOption();
    if (m_currentCmd) {
        return m_currentCmd->execute(game);
    }

    return true;
}
