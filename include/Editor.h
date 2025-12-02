#ifndef EDITOR_H
#define EDITOR_H

#include <string>
#include <memory>
#include <vector>

// Предварительные объявления
class NPC;
class Subject;
class ConsoleLog;
class FileLog;
class FightVisitor;

class Editor {
public:
    Editor();
    ~Editor();
    
    // Запрещаем копирование
    Editor(const Editor&) = delete;
    Editor& operator=(const Editor&) = delete;
    
    // Методы редактора
    void addNPC(const std::string& type, const std::string& name, int x, int y);
    void printAll() const;
    void saveToFile(const std::string& filename);
    void loadFromFile(const std::string& filename);
    void startBattle(double range);
    int getNPCCount() const;

private:
    std::vector<std::unique_ptr<NPC>> npcs;
    std::unique_ptr<Subject> eventSub;
    std::unique_ptr<ConsoleLog> console;
    std::unique_ptr<FileLog> file;
    std::unique_ptr<FightVisitor> visitor;
    
    void removeDeadNPCs();
};

#endif