#include <iostream>
#include "include/Editor.h"

int main() {
    std::cout << "=== ТЕСТ РЕДАКТОРА ПОДЗЕМЕЛЬЯ BALAGUR FATE 3 ===\n\n";
    
    Editor editor;
    
    // 1. Создаем разных NPC
    std::cout << "1. Создаем персонажей:\n";
    editor.addNPC("Орк", "Долболоб", 100, 100);
    editor.addNPC("Друид", "Пеньковский", 150, 150);
    editor.addNPC("Работорговец", "Ьызсццсут", 120, 120);
    editor.addNPC("Орк", "Тупорыл", 200, 200);
    editor.addNPC("Друид", "Корягин", 50, 50);
    
    // 2. Показываем всех
    std::cout << "\n2. Список всех NPC:\n";
    editor.printAll();
    
    // 3. Сохраняем в файл
    std::cout << "\n3. Сохраняем в файл...\n";
    editor.saveToFile("dungeon.txt");
    
    // 4. Начинаем первую битву (малая дальность - никто не достанет)
    std::cout << "\n4. Первая битва (дальность 10 метров):\n";
    editor.startBattle(10.0);
    editor.printAll();
    
    // 5. Добавляем еще NPC вблизи
    std::cout << "\n5. Добавляем NPC поближе друг к другу:\n";
    editor.addNPC("Орк", "Лалала", 101, 101);
    editor.addNPC("Друид", "Лопухов", 102, 102);
    editor.addNPC("Работорговец", "Абв", 103, 103);
    
    // 6. Вторая битва (большая дальность - все достанут)
    std::cout << "\n6. Вторая битва (дальность 100 метров):\n";
    editor.startBattle(100.0);
    editor.printAll();
    
    // 7. Загружаем из файла (должны появиться первоначальные NPC)
    std::cout << "\n7. Загружаем сохранение из файла:\n";
    editor.loadFromFile("dungeon.txt");
    editor.printAll();
    
    // 8. Проверяем взаимодействие
    std::cout << "\n8. Тестируем специальные правила:\n";
    std::cout << "   - Орк должен атаковать всех\n";
    std::cout << "   - Работорговец должен атаковать только друидов\n";
    std::cout << "   - Друид никого не атакует\n";
    
    Editor testEditor;
    testEditor.addNPC("Орк", "ТестовыйОрк", 10, 10);
    testEditor.addNPC("Друид", "ТестовыйДруид", 11, 11);
    testEditor.addNPC("Работорговец", "ТестовыйТорговец", 12, 12);
    
    std::cout << "\n9. Финальная битва (дальность 5 метров):\n";
    testEditor.startBattle(5.0);
    testEditor.printAll();
    
    // 10. Проверяем edge case - битва без NPC
    std::cout << "\n10. Проверяем пустое подземелье:\n";
    Editor emptyEditor;
    emptyEditor.startBattle(100.0);
    
    std::cout << "\n=== ТЕСТ ЗАВЕРШЕН ===\n";
    std::cout << "Смотрите подробный лог в файле log.txt\n";
    
    return 0;
}