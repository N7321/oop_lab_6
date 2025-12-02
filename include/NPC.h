#ifndef NPC_H
#define NPC_H

#include <string>
#include <sstream>

class NPC {
protected:
    std::string name;
    int x, y;
    
public:
    NPC(const std::string& n, int xPos, int yPos);
    virtual ~NPC() = default;
    
    virtual std::string getType() const = 0;
    virtual std::string getSymbol() const = 0;
    virtual bool canAttack(NPC* other) const = 0;
    virtual int getAttackPower() const = 0;
    virtual int getHealth() const = 0;
    virtual void takeDamage(int damage) = 0;
    
    std::string getName() const;
    int getX() const;
    int getY() const;
    double distanceTo(NPC* other);
    virtual std::string save() const;
};

#endif