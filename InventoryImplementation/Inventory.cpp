//
// Created by Filip Koudela on 15.11.2025.
//

#include "Inventory.h"
#include <array>
#include <iostream>
#include <vector>
#include "../FrontendImplementation/TerminalManager.h"


Inventory::Inventory() {
    m_items = {};
    m_terminalManager = TerminalManager::getInstance();
}


void Inventory::addItem(Item *item) {
    if (getFreeSlots() > 0) {
        m_items.push_back(item);
        std::cout << "Item added" << std::endl;
    }
}
void Inventory::removeItemByIndex(int index) {
    if (0 <=index && index < m_items.size()) {
        Item* item = m_items.at(index);
        m_items.erase(m_items.begin() + index);
        delete item;
        std::cout << "Item removed at index " << index << std::endl;
    }
}
Item* Inventory::getItemByIndex(int index) {
    Item* item = nullptr;
    if (0 <=index && index < m_items.size()) {
        item = m_items.at(index);
    }
    return item;
}
bool Inventory::hasItem(Item* item) {
    return true;
}
int Inventory::getFreeSlots() {
    return 6-m_items.size();
}

bool Inventory::isFull() {

    return m_items.size() == 6;
}
void Inventory::printItems() {
    if (m_items.size() > 0) {
        std::cout << "Inventory: " << std::endl;
        for (int i = 0; i < m_items.size(); i++) {
            std::cout << i << ": " << m_items.at(i)->getDescription() << std::endl;
        }
    }
    else {
        std::cout << "Inventory is empty";
    }
}
Inventory::~Inventory() {
    for (Item* item : m_items) {
        delete item;
    }
}

std::vector<Item*> Inventory::getAllItems() {
    return m_items;
}

int Inventory::getNumberOfScrolls() {
    int numberOfScrolls = 0;
    for (auto item: m_items) {
        if (item->getName() == "Scroll") {
            numberOfScrolls++;
        }
    }
    return numberOfScrolls;
}

Item * Inventory::manageInventory() {
    auto terminalManager = TerminalManager::getInstance();

    if (m_items.size() > 0) {
        std::vector<std::pair<char, std::string>> inventoryMenu;
        for (int inventoryItemIndex = 0; inventoryItemIndex < m_items.size(); inventoryItemIndex++) {
            inventoryMenu.push_back({'0' + inventoryItemIndex, m_items.at(inventoryItemIndex)->getName()});
        }

        inventoryMenu.push_back({'q', "to quit the inventory"});

        char option = TerminalManager::getInstance()->actionMenu(inventoryMenu);

        if (option == 'q') {
            terminalManager->writeImmediateOutput("You have quited the inventory.");
            return nullptr;
        } else {
            return m_items.at(option - '0');
        }
    }
    else {
        terminalManager->writeImmediateOutput("You have no items in your inventory!");
        return nullptr;
    }
}


void Inventory::removeItemByPointer(Item* item) {
    auto it = std::find(m_items.begin(), m_items.end(), item);
    if (it != m_items.end()) {
        delete *it;                   // free memory
        m_items.erase(it);            // remove from vector
    }
}
Item* Inventory::workInInventory() {
    m_terminalManager->writeImmediateOutput("What do you wish to do?");
    const std::vector<std::pair<char, std::string>> actionMap = {
        {'d', "Delete item"},
        {'l', "Look through items"}
    };
    char input = m_terminalManager->actionMenu(actionMap);
    switch (input) {
        case 'd': {
            Item* item = manageInventory();
            removeItemByPointer(item);
            break;
        }
        case 'l': {
            Item* item = manageInventory();
            return item;
            break;
        }
    }
    return nullptr;
}
