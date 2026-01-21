//
// Created by admin on 1/7/2026.
//

#include "tileFactory.h"
#include "Hallway.h"
#include "Room.h"
#include "../PlayerFightImplementation/Random.h"

tileFactory::tileFactory() {
}

Tile *tileFactory::createRandomTile() {
    int whichCardType = Random::rollRandom(0,100);
    Tile* card = nullptr;
    if (whichCardType > 20) {
        card = new Room();
    }else {
        card = new Hallway();
    }
    return card;
}
