//
// Created by Aleksei on 23.11.2025.
//

#ifndef KARAKPLAYERFIGHTENEMYIMPLIMENTACE_KNIGHT_H
#define KARAKPLAYERFIGHTENEMYIMPLIMENTACE_KNIGHT_H

#include "../../PlayerFightImplementation/Player.h"
#include "../../PlayerFightImplementation/Random.h"
#include "../../FrontendImplementation/TerminalManager.h"
#include <unordered_map>

class Knight : public Player {
public:
    int battleAttackSpeciality() override;

    char resolveKnight(int playerPower, int enemyPower) override;

    Knight(Coords currentPos, char herotype) : Player(currentPos, herotype) {
    };
    ~Knight(){};
};


#endif //KARAKPLAYERFIGHTENEMYIMPLIMENTACE_KNIGHT_H