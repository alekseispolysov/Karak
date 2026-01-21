//
// Created by janhavlis on 06.12.25.
//

#include "PlayerFactory.h"
#include "Coords.h"
#include "Heros/Knight.h"
#include "Heros/Mage.h"
#include "Heros/Necromant.h"
#include "Heros/Robber.h"
#include "Heros/Swordsman.h"
#include <stdexcept>

Player* PlayerFactory::create(char type, Coords start) {
    switch(type) {
        case 'k': return new Knight(start, type);
        case 'm': return new Mage(start, type);
        case 'n': return new Necromant(start, type);
        case 'r': return new Robber(start, type);
        case 's': return new SwordsMan(start, type);
        default:
            throw std::invalid_argument("Unknown player type");
    }
}
