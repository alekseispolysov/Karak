#include "GameDispatcher.h"
#include "MapImplementation/Map.h"
#include "InventoryImplementation/Item.h"
#include "PlayerFightImplementation/Player.h"

GameDispatcher* GameDispatcher::s_instance = nullptr;

GameDispatcher* GameDispatcher::getInstance() {
    if (s_instance == nullptr) {
        s_instance = new GameDispatcher();
    }
    return s_instance;
}

void GameDispatcher::setMap(Map* map) {
    m_map = map;
}

void GameDispatcher::dispatch(char order) {
    switch (order) {
        case 'n':
        case 's':
        case 'w':
        case 'e':
            m_map->movePlayer(order);
            m_map->drawFogOfWar();
            break;
        case 'm':
            m_map->drawMap();
            m_tty->waitAndClear();
            m_map->drawFogOfWar();
            break;
        case 'p':
            m_map->drawFogOfWar();
            m_map->pickUpItemOnCard();

            m_tty->waitAndClear();
            m_map->drawFogOfWar();

            break;
        case 'i': {
            Player* player = m_map->getPlayer();
            Item* item = player->getInventory()->manageInventory();
            if (item) {
                m_tty->writeImmediateOutput(item->getDescription());
                if(item->getType() == 'p') {
                    player->addLive(item->getPower());
                    player->getInventory()->removeItemByPointer(item);
                }
            }

            m_tty->waitAndClear();
            m_map->drawFogOfWar();

            break;
        }
        default:
            m_map->drawFogOfWar();
    }
    std::cout<<std::endl;
}
