//
// Created by Filip Koudela on 15.11.2025.
//

#ifndef INVENTORY_ITEM_H
#define INVENTORY_ITEM_H
#include <iostream>


class Item {
protected:
    std::string m_name;
    std::string m_description;
    char m_type;
    int m_power;
public:

    Item(std::string name);
    Item(std::string name, std::string description, char type, int power);
    ~Item();
    char getType();
    std::string getName();
    std::string getDescription();
    int getPower();
};


#endif //INVENTORY_ITEM_H