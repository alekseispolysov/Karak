//
// Created by jan-havlis on 11/23/25.
//

#ifndef STATUSBAR_H
#define STATUSBAR_H

#include <iostream>
#include <unordered_map>
#include "../MapImplementation/Helper.h"
#include "TerminalManager.h"


/**
 * @brief Shows basic player's stats.
 * Singleton that shows player's health and count of discovered cards.
 */
class StatusBar {
private:
    static StatusBar* s_instance;
    int m_maxLives = 5;
    int m_lives = m_maxLives;
    TerminalManager* m_tty;

    /**
     * @brief Private constructor (singleton).
     */
    StatusBar();

public:
    /**
     * @brief Returns instance of StatusBar.
     *
     * When is not existing, then creates it.
     *
     * @return Pointer to StatusBar instance.
     */
    static StatusBar* getInstance();

    /**
     * @brief Sets player's live to be displayed.
     *
     * @param lives New live amount.
     */
    void setLives(int lives);

    /**
     * @brief Draws the status bar to tty.
     */
    void display();

};

#endif
