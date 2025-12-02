#ifndef SLAVE_TRADER_H
#define SLAVE_TRADER_H

#include "NPC.h"
#include <random>

class SlaveTrader : public NPC {
private:
    int health;
    static const int MAX_HEALTH = 65;
    
public:
    SlaveTrader(const std::string& name, int x, int y);
    
    std::string getType() const override;
    std::string getSymbol() const override;
    bool canAttack(NPC* other) const override;
    int getAttackPower() const override;
    int getHealth() const override;
    void takeDamage(int damage) override;
};

#endif