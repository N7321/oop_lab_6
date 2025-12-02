#include "../include/Orc.h"

Orc::Orc(const std::string& name, int x, int y) 
    : NPC(name, x, y), health(MAX_HEALTH) {}

std::string Orc::getType() const { 
    return "Орк"; 
}

std::string Orc::getSymbol() const { 
    return "👹"; 
}

bool Orc::canAttack(NPC* other) const {
    return true;
}

int Orc::getAttackPower() const {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(10, 100);
    return dis(gen);
}

int Orc::getHealth() const { 
    return health; 
}

void Orc::takeDamage(int damage) {
    health -= damage;
    if(health < 0) {
        health = 0;
    }
}