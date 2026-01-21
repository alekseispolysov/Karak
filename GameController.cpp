#include "GameController.h"
#include "CommandMenu/CommandFactory.h"
#include "FrontendImplementation/TerminalManager.h"
#include "logo.h"

GameController* GameController::s_instance = nullptr;

GameController::GameController() {
    m_term = TerminalManager::getInstance();
    m_factory = new CommandFactory();
    m_commandMenu = new Menu("Karak", m_factory);
    m_game = nullptr;
}

GameController* GameController::getInstance() {
    if (s_instance == nullptr) {
        s_instance = new GameController();
    }
    return s_instance;
}

void GameController::start() {
    // this loops until showMenu returns false that will only return if is Quit option choosen
    do {TerminalManager::getInstance()->writeImmediateOutput(logo);} while(m_commandMenu->showMenu(m_game)) ;
}

GameController::~GameController() {
    delete m_game;
    delete m_commandMenu;
    delete m_factory;
}
