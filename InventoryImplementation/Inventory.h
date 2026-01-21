//
// Created by Filip Koudela on 15.11.2025.
//

#ifndef INVENTORY_INVENTORY_H
#define INVENTORY_INVENTORY_H
#include <iostream>
#include <vector>
#include <array>
#include "../FrontendImplementation/TerminalManager.h"
#include <algorithm>
#include "Item.h"


class Player;

class Inventory {
private:
    std::vector<Item*> m_items;
    TerminalManager* m_terminalManager;
public:
    Inventory();
    void addItem(Item* item);
    void removeItemByIndex(int index);
    bool hasItem(Item* item);
    int getFreeSlots();
    std::vector<Item*> getAllItems();
    bool isFull();
    void printItems();
    Item* getItemByIndex(int index);
    ~Inventory();
    int getNumberOfScrolls();
    Item* manageInventory();
    void removeItemByPointer(Item* item);
    Item* workInInventory();
};


#endif //INVENTORY_INVENTORY_HH