//
// Created by Aleksei on 23.11.2025.
//

#ifndef KARAKPLAYERFIGHTENEMYIMPLIMENTACE_MAGE_H
#define KARAKPLAYERFIGHTENEMYIMPLIMENTACE_MAGE_H

#include "../../PlayerFightImplementation/Player.h"
#include "../../InventoryImplementation/Inventory.h"
#include "../../InventoryImplementation/Item.h"

class Mage : public Player {
public:
    int battleAttackSpeciality() override;
public:
    Mage(Coords currentPos, char herotype) : Player(currentPos, herotype) {
    };
    ~Mage() {}
};


#endif //KARAKPLAYERFIGHTENEMYIMPLIMENTACE_MAGE_H