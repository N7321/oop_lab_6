#ifndef DRUID_H
#define DRUID_H

#include "NPC.h"

class Druid : public NPC {
private:
    int health;
    static const int MAX_HEALTH = 70;
    
public:
    Druid(const std::string& name, int x, int y);
    
    std::string getType() const override;
    std::string getSymbol() const override;
    bool canAttack(NPC* other) const override;
    int getAttackPower() const override;
    int getHealth() const override;
    void takeDamage(int damage) override;
};

#endif