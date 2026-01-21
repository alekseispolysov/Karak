//
// Created by Filip Koudela on 11.12.2025.
//

#ifndef PROJECT_X_BASICITEMFACTORY_H
#define PROJECT_X_BASICITEMFACTORY_H
#include "Item.h"

class BasicItemFactory {
public:
    BasicItemFactory();
    Item* createItem();
    Item* createWeapon();
    Item* createPotion();
    Item* createScroll();
};


#endif //PROJECT_X_BASICITEMFACTORY_H