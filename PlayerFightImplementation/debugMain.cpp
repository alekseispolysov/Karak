//
// Created by Aleksei on 29.11.2025.
//

//
// Created by Aleksei on 29.11.2025.
//


// This is a debug file.


#include "debugMain.h"

void DebugMain::mainF() {

    Connector* conn = new Connector();

    Coords coords = {1, 1};

    Enemy* enemy = new Enemy(8, coords, 'e');

    Player* player = new Necromant(coords, 'e');

    Fight* fight = new Fight(player, enemy, conn);

    char result = fight->resolveFight();


    std::cout << "The result of the fight is:" << result << std::endl;

}