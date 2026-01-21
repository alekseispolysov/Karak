//
// Created by janhavlis on 06.12.25.
//

#ifndef PLAYERFACTORY_H
#define PLAYERFACTORY_H

#include "Player.h"
#include "Coords.h"

class PlayerFactory {
public:
    static Player* create(char type, Coords start = {0, 0});
};

#endif //PLAYERFACTORY_H
