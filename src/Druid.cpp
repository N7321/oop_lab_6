#include "../include/Druid.h"

Druid::Druid(const std::string& name, int x, int y) 
    : NPC(name, x, y), health(MAX_HEALTH) {}

std::string Druid::getType() const { 
    return "Друид"; 
}

std::string Druid::getSymbol() const { 
    return "🧙"; 
}

bool Druid::canAttack(NPC* other) const {
    return false;
}

int Druid::getAttackPower() const {
    return 0;
}

int Druid::getHealth() const { 
    return health; 
}

void Druid::takeDamage(int damage) {
    health -= damage;
    if(health < 0) {
        health = 0;
    }
}