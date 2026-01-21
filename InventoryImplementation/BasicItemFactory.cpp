//
// Created by Filip Koudela on 11.12.2025.
//

#include "BasicItemFactory.h"
#include "Item.h"
#include "../MapImplementation/Helper.h"
#include "../PlayerFightImplementation/Random.h"

BasicItemFactory::BasicItemFactory() {

}
Item* BasicItemFactory::createItem() {
    //int randomNumber = Helper::getRandNum(0,4);
    int randomNumber = Random::rollRandom(0, 4);
    Item* item;
    switch (randomNumber) {
        case 0:
            item = createWeapon();
            break;
        case 1:
            item = createPotion();
            break;
        case 2:
            item = createScroll();
            break;

        case 4:
            item = createWeapon();
            break;
        default:
            item = nullptr;
    }
    return item;
}

Item *BasicItemFactory::createWeapon() {
    int randomNumber = Random::rollRandom(0, 2);
    Item* item;
    switch (randomNumber) {
        case 0:
            item = new Item("Dagger", "Dagger deals 1 damage", 'w', 1);
            break;
        case 1:
            item = new Item("Sword", "Sword deals 2 damage", 'w', 2);
            break;
        case 2:
            item = new Item("Axe", "Axe deals 3 damage", 'w', 3);
            break;
    }
    return item;
}

Item *BasicItemFactory::createPotion() {
    return new Item("Potion of health", "This potion heals 2 HP", 'p', 2);
}

Item *BasicItemFactory::createScroll() {
    return new Item("Scroll", "Scroll deals 1 dmg and is destroyed upon use.", 's', 1);
}