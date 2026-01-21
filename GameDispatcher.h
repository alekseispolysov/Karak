//
// Created by jan-havlis on 11/16/25.
//

#ifndef TEST_GAMEDISPATCHER_H
#define TEST_GAMEDISPATCHER_H

#include <iostream>
#include <unordered_map>

#include "MapImplementation/Map.h"
#include "FrontendImplementation/TerminalManager.h"


class GameDispatcher {
private:
    /**
    * @brief Private constructor (singleton).
    */
    static GameDispatcher* s_instance;
    Map* m_map = nullptr;
    TerminalManager* m_tty = TerminalManager::getInstance();

public:
    /**
    * @brief Returns instance of GameDispatcher.
    *
    * When is not existing, then creates it.
    *
    * @return Pointer to GameDispatcher instance.
    */
    static GameDispatcher* getInstance();

    /**
     * @brief Sets pointer to map instance.
     *
     * @param map Pointer to the map instance.
     */
    void setMap(Map* map);

    /**
     * @brief Handles user input and dispatches right calls.
     *
     * @param order Validated order to dispatch other actions.
     */
    void dispatch(char order);
};

#endif //TEST_GAMEDISPATCHER_H
