#include "../include/NPC.h"
#include <cmath>

NPC::NPC(const std::string& n, int xPos, int yPos) 
    : name(n), x(xPos), y(yPos) {}

std::string NPC::getName() const { return name; }
int NPC::getX() const { return x; }
int NPC::getY() const { return y; }

double NPC::distanceTo(NPC* other) {
    int dx = x - other->x;
    int dy = y - other->y;
    return std::sqrt(dx*dx + dy*dy);
}

std::string NPC::save() const {
    std::stringstream ss;
    ss << getType() << "," << name << "," << x << "," << y;
    return ss.str();
}