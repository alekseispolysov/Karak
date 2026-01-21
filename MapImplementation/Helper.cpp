//
// Created by admin on 11/12/2025.
//

#include "Helper.h"

#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <random>

int Helper::getSizeByTypeIndex(int index) {
    return Helper::allTypes.at(index).size();
}

//entrances to cards are represented by type and index (example 0,"1010").
//Type is used to keep track of what shape the entrances have
//index is used to keep track which way the entrances are facing
//
std::vector<std::map<int,std::string>> Helper::allTypes ={
    {
        //entrance shape +
        {0, "1111"}
    },
    {
        //entrance shape: opposite sides
                {0, "1010"},
                {1, "0101"}
    },
    {
        //entrance shape: L turn
                {0, "1100"},
                {1, "0110"},
                {2, "0011"},
                {3, "1001"}
    },
    {
        //entrance shape: T turn
                {0, "1110"},
                {1, "0111"},
                {2, "1011"},
                {3, "1101"}
    }
};
int Helper::s_allTypesSize = Helper::allTypes.size();
int Helper::s_discoveredCards = 0;
bool Helper::s_dragonSpawned = false;
bool Helper::s_winstate = false;
bool Helper::s_looseState = false;


