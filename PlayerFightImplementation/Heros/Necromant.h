//
// Created by Aleksei on 23.11.2025.
//



#ifndef KARAKPLAYERFIGHTENEMYIMPLIMENTACE_NECROMANT_H
#define KARAKPLAYERFIGHTENEMYIMPLIMENTACE_NECROMANT_H

#include "../../PlayerFightImplementation/Player.h"
#include "../../FrontendImplementation/TerminalManager.h"
#include <unordered_map>

class Necromant : public Player {
public:
    void takeLives(int lives) override;
    bool canSpendLives(int lives) override;
    char resolveNecro(int playerRoll, int enemyRoll) override;
    int battleDefenceSpeciality(int enemyDamage, char enemyType) override;

    Necromant(Coords currentPos, char herotype) : Player(currentPos, herotype) {
    };
    ~Necromant(){};
};


#endif //KARAKPLAYERFIGHTENEMYIMPLIMENTACE_NECROMANT_H