#include "../include/Editor.h"
#include "../include/NPCFactory.h"
#include "../include/Observer.h"
#include "../include/NPC.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <memory>
#include <algorithm>
#include <string>
#include <random>


class FightVisitor {
private:
    Subject& subject;
    double rangeDamage;
    
public:
    FightVisitor(Subject& subj, double range) 
        : subject(subj), rangeDamage(range) {}
    
    void fight(NPC* attacker, NPC* defender) {
        if(attacker == defender) {
            return;
        }
        if(attacker->distanceTo(defender) > rangeDamage) {
            return;
        }

        if(attacker->canAttack(defender)) {
            int attackPower = attacker->getAttackPower();
            int defHealth = defender->getHealth();

            subject.notify(attacker->getName() + " (" + attacker->getType() + 
                      ") атакует " + defender->getName() + " (" + defender->getType() + 
                      ") с силой " + std::to_string(attackPower));
            defender->takeDamage(attackPower);

            if(defender->getHealth() <= 0) {
                subject.notify("☠️ " + defender->getName() + " (" + defender->getType() + 
                          ") убит " + attacker->getName() + " (" + attacker->getType() + ")");
            }

            if(defender->getHealth() > 0 && defender->canAttack(attacker)) {
                int defenderPower = defender->getAttackPower();
                subject.notify(defender->getName() + " (" + defender->getType() + 
                          ") контратакует с силой " + std::to_string(defenderPower));
                attacker->takeDamage(defenderPower);    
            }

            if(attacker->getHealth() <= 0) {
                subject.notify("☠️ " + attacker->getName() + " (" + attacker->getType() + 
                              ") убит " + defender->getName() + " (" + defender->getType() + ")");
            }
        }
    }
};


Editor::Editor() {
    eventSub = std::make_unique<Subject>();
    console = std::make_unique<ConsoleLog>();
    file = std::make_unique<FileLog>();
    
    eventSub->attach(console.get());
    eventSub->attach(file.get());
}

Editor::~Editor() {
    
}

void Editor::addNPC(const std::string& type, const std::string& name, int x, int y) {
    if(x < 0 || x > 500 || y < 0 || y > 500) {
        std::cout << "Границы координат от 0 до 500 по обеим осям" << std::endl;
        return;
    }
    auto npc = NPCFactory::createNPC(type, name, x, y);
    eventSub->notify("Добавлен " + type + ": " + name + " в (" + 
                   std::to_string(x) + ", " + std::to_string(y) + ")");
    npcs.push_back(std::move(npc));
}

void Editor::printAll() const {
    std::cout << "\n=== ВСЕ NPC В ПОДЗЕМЕЛЬЕ ===" << std::endl;
    std::cout << "Всего NPC: " << npcs.size() << std::endl;
    
    for (const auto& npc : npcs) {
        std::cout << npc->getSymbol() << " " << npc->getName() 
                << " (" << npc->getType() << ") "
                << "Позиция: (" << npc->getX() << ", " << npc->getY() << ") "
                << "Здоровье: " << npc->getHealth() << std::endl;
    }
}

void Editor::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if(!file) {
        std::cout << "Не удалось сохранить в файл" << std::endl;
        return;
    }
    for(auto& npc: npcs) {
        file << npc->save() << std::endl;
    }
    file.close();
    eventSub->notify("Сохранено " + std::to_string(npcs.size()) + " NPC в файл " + filename);
}

void Editor::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if(!file) {
        std::cout << "Не удалось загрузить из файла" << std::endl;
        return;
    }
    npcs.clear();
    std::string line;
    int count = 0;
    while (std::getline(file, line)) {
        if(!line.empty()) {
            try {
                auto npc = NPCFactory::loadfromString(line);
                npcs.push_back(std::move(npc));
                count++;
            } catch(std::exception& error) {
                std::cout << "Ошибка загрузки NPC: " << error.what() << std::endl;
            }
        }
    }
    file.close();
    eventSub->notify("Загружено " + std::to_string(count) + " NPC из файла " + filename);
}

void Editor::startBattle(double range) {
    if (npcs.empty()) {
        std::cout << "На поле сейчас только микробы (типо никого нет)" << std::endl;
        return;
    }
    eventSub->notify("⚔️ НАЧАЛО БИТВЫ! Дальность атаки: " + std::to_string(range) + " метров");
    
    FightVisitor battleVisitor(*eventSub, range);
    int initialCount = npcs.size();
    
    for(size_t i = 0; i < npcs.size(); ++i) {
        if(npcs[i]->getHealth() <= 0) continue;

        for(size_t j = 0; j < npcs.size(); ++j) {
            if(i == j || npcs[j]->getHealth() <= 0) continue;
            
            battleVisitor.fight(npcs[i].get(), npcs[j].get());
        }
    }

    removeDeadNPCs();
    
    int deadCount = initialCount - npcs.size();
    eventSub->notify("🔥 БИТВА ЗАКОНЧЕНА! Выжило: " + 
                   std::to_string(npcs.size()) + ", Погибло: " + 
                   std::to_string(deadCount));
}

void Editor::removeDeadNPCs() {
    auto it = npcs.begin();
    while(it != npcs.end()) {
        if((*it)->getHealth() <= 0) {
            eventSub->notify("💀 " + (*it)->getName() + " (" + (*it)->getType() + ") удалён из подземелья");
            it = npcs.erase(it);
        } else {
            ++it;
        }
    }
}

int Editor::getNPCCount() const { 
    return npcs.size(); 
}