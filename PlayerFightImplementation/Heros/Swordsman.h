//
// Created by Aleksei on 23.11.2025.
//

#ifndef KARAKPLAYERFIGHTENEMYIMPLIMENTACE_SWORDSMAN_H
#define KARAKPLAYERFIGHTENEMYIMPLIMENTACE_SWORDSMAN_H

#include "../../PlayerFightImplementation/Player.h"

class SwordsMan : public Player {
public:
    int battleAttackSpeciality() override;
    int battleDefenceSpeciality(int enemyDamage, char enemyType) override;
    SwordsMan(Coords currentPos, char herotype) : Player(currentPos, herotype) {
    };
    ~SwordsMan(){};
};


#endif //KARAKPLAYERFIGHTENEMYIMPLIMENTACE_SWORDSMAN_H