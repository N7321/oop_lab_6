#include "../include/SlaveTrader.h"

SlaveTrader::SlaveTrader(const std::string& name, int x, int y) 
    : NPC(name, x, y), health(MAX_HEALTH) {}

std::string SlaveTrader::getType() const { 
    return "Работорговец"; 
}

std::string SlaveTrader::getSymbol() const { 
    return "🤡"; 
}

bool SlaveTrader::canAttack(NPC* other) const {
    return other->getType() == "Друид";
}

int SlaveTrader::getAttackPower() const {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(10, 20);
    return dis(gen);
}

int SlaveTrader::getHealth() const { 
    return health; 
}

void SlaveTrader::takeDamage(int damage) {
    health -= damage;
    if(health < 0) {
        health = 0;
    }
}