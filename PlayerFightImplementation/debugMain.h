//
// Created by Aleksei on 29.11.2025.
//

#ifndef PROJECT_X_DEBUGMAIN_H
#define PROJECT_X_DEBUGMAIN_H

#include <iostream>
#include <vector>

#include "../FrontendImplementation/TerminalManager.h"

#include "Fight.h"
#include "Player.h"
#include "Enemy.h"

#include "Coords.h"
#include "Connector.h"
#include "Random.h"

#include "../InventoryImplementation/Inventory.h"
#include "../InventoryImplementation/Item.h"

//heroes
#include "Heros/Knight.h"
#include "Heros/Robber.h"
#include "Heros/Mage.h"
#include "Heros/Necromant.h"
#include "Heros/Swordsman.h"

class DebugMain {
    public:
    static void mainF();
};

#endif //PROJECT_X_DEBUGMAIN_H