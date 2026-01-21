//
// Created by Filip Koudela on 15.11.2025.
//

#include "Item.h"

Item::Item(std::string name) {
    m_name = name;
    m_description = name;
    m_type = ' ';
    m_power = 0;
}
Item::Item(std::string name, std::string description,char type, int power) {
    m_name = name;
    m_description = description;
    m_type = type;
    m_power = power;
}
Item::~Item() {

}
std::string Item::getName() {
    return m_name;
}
std::string Item::getDescription() {
    return m_description;
}
char Item::getType() {
    return m_type;
}


int Item::getPower() {
    return m_power;
}
