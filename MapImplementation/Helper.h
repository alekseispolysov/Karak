//
// Created by admin on 11/12/2025.
//

#ifndef KARAKMAPIMPLEMENTACE_CARDTYPE_H
#define KARAKMAPIMPLEMENTACE_CARDTYPE_H

#include <map>
#include <vector>
#include <string>

class Helper {
public:
    static std::vector<std::map<int,std::string>> allTypes;
    static int s_allTypesSize;
    static int getSizeByTypeIndex(int index);
    static int getRandNum(int from, int to);
    static int s_discoveredCards;
    static bool s_dragonSpawned;
    static bool s_winstate;
    static bool s_looseState;
};


#endif //KARAKMAPIMPLEMENTACE_CARDTYPE_H