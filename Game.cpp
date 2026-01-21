#include "Game.h"
#include "FrontendImplementation/StatusBar.h"
#include "MapImplementation/Map.h"
#include "./PlayerFightImplementation/Player.h"
#include "MapImplementation/Helper.h"
#include "PlayerFightImplementation/PlayerFactory.h"

Game::Game(char playerType) {
    m_dispatcher = GameDispatcher::getInstance();

    m_player = PlayerFactory::create(playerType);
    m_map = new Map(10, 10, m_player);
    m_dispatcher->setMap(m_map);
    m_tty = TerminalManager::getInstance();
    m_statusBar = StatusBar::getInstance();

}
Game::~Game() {
    delete m_map;
    delete m_player;
}


Game::GameResult Game::loop() {
    const std::vector<std::pair<char, std::string>> actionMap = {
            { 'w', "go west" },
            { 'n', "go north" },
            { 's', "go south"},
            { 'e', "go east"},
            { 'i', "open inventory"},
            { 'p', "pickup item"},
            { 'm', "show map"},
            { 'q', "quit"}
    };

    char order = ' ';
    while (!Helper::s_winstate && order != 'q' && !Helper::s_looseState) {
        m_tty->clearTty();

        m_dispatcher->dispatch(order);
        m_statusBar->setLives(m_player->getLives());
        if (!Helper::s_winstate) {
            if (m_player->getLives() != 0) {
                m_statusBar->display();
                order = m_tty->actionMenu(actionMap);
            };
        }
    };

    if (order == 'q') return Game::GameResult::Exit;m_statusBar->display();
    if (Helper::s_winstate) return Game::GameResult::Win;
    if (Helper::s_looseState) return Game::GameResult::Lose;
}
