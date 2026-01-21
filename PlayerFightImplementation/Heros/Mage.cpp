//
// Created by Aleksei on 23.11.2025.
//

#include "Mage.h"

int Mage::battleAttackSpeciality() {
    int newDamage = 0;
    newDamage = m_inventory->getNumberOfScrolls() * 1;

    return newDamage;
}