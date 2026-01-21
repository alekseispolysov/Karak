//
// Created by Aleksei on 23.11.2025.
//

#ifndef KARAKPLAYERFIGHTENEMYIMPLIMENTACE_ROBBER_H
#define KARAKPLAYERFIGHTENEMYIMPLIMENTACE_ROBBER_H

#include "../../PlayerFightImplementation/Player.h"
#include "../../FrontendImplementation/TerminalManager.h"
#include <iostream>

class Robber :public Player {
public:
    Robber(Coords currentPos, char herotype) : Player(currentPos, herotype) {
    };
    bool wantToFight() override;
    ~Robber(){};
};


#endif //KARAKPLAYERFIGHTENEMYIMPLIMENTACE_ROBBER_H