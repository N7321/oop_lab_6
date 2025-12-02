#include "../include/NPCFactory.h"
#include "../include/Orc.h"
#include "../include/Druid.h"
#include "../include/SlaveTrader.h"
#include <sstream>
#include <stdexcept>

std::unique_ptr<NPC> NPCFactory::createNPC(const std::string& type, 
                                           const std::string& name, 
                                           int x, int y) {
    if (type == "Орк") {
        return std::make_unique<Orc>(name, x, y);
    } else if (type == "Друид") {
        return std::make_unique<Druid>(name, x, y);
    } else if (type == "Работорговец") {
        return std::make_unique<SlaveTrader>(name, x, y);
    }
    throw std::runtime_error("Unknown NPC type: " + type);
}

std::unique_ptr<NPC> NPCFactory::loadfromString(const std::string& data) {
    std::stringstream ss(data);
    std::string type, name;
    int x, y;
    
    std::getline(ss, type, ',');
    std::getline(ss, name, ',');
    ss >> x;
    ss.ignore();
    ss >> y;
    
    return createNPC(type, name, x, y);
}