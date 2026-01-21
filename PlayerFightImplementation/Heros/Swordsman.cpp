//
// Created by Aleksei on 23.11.2025.
//

#include "Swordsman.h"

int SwordsMan::battleAttackSpeciality() {

    return 1;
}

int SwordsMan::battleDefenceSpeciality(int enemyDamage, char enemyType) {
    return (enemyDamage-1);
}
