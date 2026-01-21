//
// Created by jan-havlis on 11/23/25.
//

#include "StatusBar.h"
#include "TerminalManager.h"
#include <string>

StatusBar* StatusBar::s_instance = nullptr;

StatusBar::StatusBar() {
        m_tty = TerminalManager::getInstance();
    }

StatusBar* StatusBar::getInstance() {
    if (s_instance == nullptr) {
        s_instance = new StatusBar();
    }
    return s_instance;
}

void StatusBar::setLives(int lives) {
    if (lives < 0) lives = 0;
    m_lives = lives;
}

void StatusBar::display() {
    std::string output =
        std::to_string(m_lives) + "/" +
        std::to_string(m_maxLives) + " lives | " +
        "Discovered cards: " + std::to_string(Helper::s_discoveredCards);

    m_tty->writeImmediateOutput(output);
}
