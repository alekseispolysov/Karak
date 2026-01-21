//
// Created by Aleksei on 02.11.2025.
//

#include "Player.h"

#include "Random.h"

Player::Player(Coords currentPos, char herotype) {
    // create inventory for player here automatically (Empty)
    m_lives = 5;
    /// Player needs two positions in order to track his las location. If needed he would be send back
    m_currentPos.x = currentPos.x;
    m_currentPos.y = currentPos.y;
    m_lastPos.x = m_currentPos.x;
    m_lastPos.y = m_currentPos.y;
    m_herotype = herotype;
    m_inventory = new Inventory();
    m_playersTemporaryBuff = 0;
    // find skills throw herotype and assign it here

}

Player::~Player() {
}

bool Player::pickObject(Item *item) {
// function that returns true, if hero can pick up an item and picked it up, else returns false
    return m_inventory->isFull();

}

void Player::regenerateLives() {
    m_lives = 5;
}

bool Player::loseLive() {

    m_lives--;
    if (m_lives <= 0) {
        return false;
    }
    return true;
}

void Player::addLive() {
    if (m_lives < 5) {
        m_lives = m_lives + 1;
    }
}
void Player::addLive(int amount) {
    if (m_lives < 5) {
        if (m_lives + amount > 5) {
            m_lives = 5;
        } else {
            m_lives = m_lives + amount;
        }
    }
}


Coords Player::getCurrentPos() {
    return m_currentPos;
}

int Player::getLives() {
    return m_lives;
}

std::array<int, 2> Player::getCurrentPosArray() {
    return std::array<int, 2>{m_currentPos.x, m_currentPos.y};
}

int Player::getPlayerTemporaryBuffAndRemoveIt() {
    int buff = m_playersTemporaryBuff;
    m_playersTemporaryBuff = 0;
    return buff;
}

void Player::setPlayerTemporaryBuff(int buff) {
    m_playersTemporaryBuff = buff;
}


char Player::getHeroType() {
    return m_herotype;
}

Inventory * Player::getInventory() {
    return m_inventory;
}

void Player::move(int x, int y) {
    m_lastPos.x = m_currentPos.x;
    m_lastPos.y = m_currentPos.y;
    m_currentPos.x = x;
    m_currentPos.y = y;
}



int Player::battleAttackSpeciality() {

    return 0;
}

int Player::battleDefenceSpeciality(int enemyDamage, char enemyType) {
    return enemyDamage;
}

void Player::moveBack() {
    m_currentPos.x = m_lastPos.x;
    m_currentPos.y = m_lastPos.y;
}

void Player::takeLives(int lives) {
}

bool Player::canSpendLives(int lives) {
    return false;
}

char Player::resolveNecro(int playerRoll, int enemyRoll) {
    return 'N';
}

/// function tells us, if player is knight or not in fight
char Player::resolveKnight(int playerPower, int enemyPower) {
    return 'N';
}

bool Player::wantToFight() {
    return true;
}

int Player::calculatePassiveDamageFromInventoryItems() {
    int passiveAttackDamageFromInventoryItems = 0;
    std::vector<Item*> inventoryItems = getInventory()->getAllItems();
    for (int inventoryItemIndex = 0; inventoryItemIndex < inventoryItems.size(); inventoryItemIndex++) {
        if (inventoryItems.at(inventoryItemIndex)->getType() == 'w') {
            passiveAttackDamageFromInventoryItems += inventoryItems.at(inventoryItemIndex)->getPower();
        }
    }

    return passiveAttackDamageFromInventoryItems;
}

int Player::calculateAttackDamage(int additional) {
    int attackDamage = additional;
    int playerRoll = Random::rollRandom();
    attackDamage += playerRoll + battleAttackSpeciality() + calculatePassiveDamageFromInventoryItems() + getPlayerTemporaryBuffAndRemoveIt();

    return attackDamage;
}



std::array<int,2> Player::getLastPosition() {
    return  {m_lastPos.x,m_lastPos.y};
}




