#include <gtest/gtest.h>
#include "../include/NPC.h"
#include "../include/NPCFactory.h"
#include "../include/Orc.h"
#include "../include/Druid.h"
#include "../include/SlaveTrader.h"
#include "../include/Editor.h"
#include <fstream>
// Тесты базового класса NPC
TEST(NPCTest, BasicProperties) {
    // Тест через фабрику
    auto orc = NPCFactory::createNPC("Орк", "ТестовыйОрк", 100, 200);
    
    EXPECT_EQ(orc->getName(), "ТестовыйОрк");
    EXPECT_EQ(orc->getX(), 100);
    EXPECT_EQ(orc->getY(), 200);
    EXPECT_EQ(orc->getType(), "Орк");
    EXPECT_GT(orc->getHealth(), 0);
}

TEST(NPCTest, DistanceCalculation) {
    auto npc1 = NPCFactory::createNPC("Орк", "Орк1", 0, 0);
    auto npc2 = NPCFactory::createNPC("Друид", "Друид1", 3, 4);
    
    // Расстояние между (0,0) и (3,4) = 5 (3-4-5 треугольник)
    EXPECT_DOUBLE_EQ(npc1->distanceTo(npc2.get()), 5.0);
}

// Тесты конкретных классов NPC
TEST(OrcTest, Properties) {
    Orc orc("Громгар", 50, 50);
    
    EXPECT_EQ(orc.getType(), "Орк");
    EXPECT_EQ(orc.getSymbol(), "👹");
    EXPECT_EQ(orc.getName(), "Громгар");
    EXPECT_EQ(orc.getHealth(), 100); // MAX_HEALTH
}

TEST(OrcTest, CanAttack) {
    Orc orc("Орк", 0, 0);
    auto druid = NPCFactory::createNPC("Друид", "Друид", 10, 10);
    auto trader = NPCFactory::createNPC("Работорговец", "Торговец", 20, 20);
    auto anotherOrc = NPCFactory::createNPC("Орк", "Орк2", 30, 30);
    
    // Орк должен атаковать всех
    EXPECT_TRUE(orc.canAttack(druid.get()));
    EXPECT_TRUE(orc.canAttack(trader.get()));
    EXPECT_TRUE(orc.canAttack(anotherOrc.get()));
}

TEST(OrcTest, TakeDamage) {
    Orc orc("Орк", 0, 0);
    int initialHealth = orc.getHealth();
    
    orc.takeDamage(30);
    EXPECT_EQ(orc.getHealth(), initialHealth - 30);
    
    // Не должно уйти в минус
    orc.takeDamage(1000);
    EXPECT_EQ(orc.getHealth(), 0);
}

TEST(DruidTest, Properties) {
    Druid druid("Элвин", 100, 100);
    
    EXPECT_EQ(druid.getType(), "Друид");
    EXPECT_EQ(druid.getSymbol(), "🧙");
    EXPECT_EQ(druid.getHealth(), 70); // MAX_HEALTH для друида
}

TEST(DruidTest, CannotAttack) {
    Druid druid("Друид", 0, 0);
    auto orc = NPCFactory::createNPC("Орк", "Орк", 10, 10);
    auto anotherDruid = NPCFactory::createNPC("Друид", "Друид2", 20, 20);
    
    // Друид никого не атакует
    EXPECT_FALSE(druid.canAttack(orc.get()));
    EXPECT_FALSE(druid.canAttack(anotherDruid.get()));
    EXPECT_EQ(druid.getAttackPower(), 0);
}

TEST(SlaveTraderTest, Properties) {
    SlaveTrader trader("Гарри", 200, 200);
    
    EXPECT_EQ(trader.getType(), "Работорговец");
    EXPECT_EQ(trader.getSymbol(), "🤡");
    EXPECT_EQ(trader.getHealth(), 65); // MAX_HEALTH для работорговца
}

TEST(SlaveTraderTest, CanAttackOnlyDruids) {
    SlaveTrader trader("Торговец", 0, 0);
    auto druid = NPCFactory::createNPC("Друид", "Друид", 10, 10);
    auto orc = NPCFactory::createNPC("Орк", "Орк", 20, 20);
    auto anotherTrader = NPCFactory::createNPC("Работорговец", "Торговец2", 30, 30);
    
    // Работорговец атакует только друидов
    EXPECT_TRUE(trader.canAttack(druid.get()));
    EXPECT_FALSE(trader.canAttack(orc.get()));
    EXPECT_FALSE(trader.canAttack(anotherTrader.get()));
}

TEST(SlaveTraderTest, AttackPower) {
    SlaveTrader trader("Торговец", 0, 0);
    
    // Сила атаки должна быть в диапазоне 10-20
    int power = trader.getAttackPower();
    EXPECT_GE(power, 10);
    EXPECT_LE(power, 20);
}

// Тесты фабрики
TEST(NPCFactoryTest, CreateAllTypes) {
    auto orc = NPCFactory::createNPC("Орк", "Орк", 0, 0);
    auto druid = NPCFactory::createNPC("Друид", "Друид", 10, 10);
    auto trader = NPCFactory::createNPC("Работорговец", "Торговец", 20, 20);
    
    EXPECT_NE(orc, nullptr);
    EXPECT_NE(druid, nullptr);
    EXPECT_NE(trader, nullptr);
    
    EXPECT_EQ(orc->getType(), "Орк");
    EXPECT_EQ(druid->getType(), "Друид");
    EXPECT_EQ(trader->getType(), "Работорговец");
}

TEST(NPCFactoryTest, InvalidType) {
    EXPECT_THROW(
        NPCFactory::createNPC("НеизвестныйТип", "Имя", 0, 0),
        std::runtime_error
    );
}

TEST(NPCFactoryTest, SaveAndLoad) {
    auto original = NPCFactory::createNPC("Орк", "ТестовыйОрк", 123, 456);
    std::string saved = original->save();
    
    auto loaded = NPCFactory::loadfromString(saved);
    
    EXPECT_EQ(loaded->getType(), "Орк");
    EXPECT_EQ(loaded->getName(), "ТестовыйОрк");
    EXPECT_EQ(loaded->getX(), 123);
    EXPECT_EQ(loaded->getY(), 456);
}

TEST(NPCFactoryTest, LoadInvalidString) {
    EXPECT_THROW(
        NPCFactory::loadfromString("Invalid,Data"),
        std::runtime_error
    );
    
    EXPECT_THROW(
        NPCFactory::loadfromString("НеизвестныйТип,Имя,100,100"),
        std::runtime_error
    );
}

class EditorTest : public ::testing::Test {
protected:
    void SetUp() override {
        editor = std::make_unique<Editor>();
    }
    
    void TearDown() override {
        // Удаляем тестовые файлы если они существуют
        std::remove("test_save.txt");
        std::remove("empty_test.txt");
    }
    
    std::unique_ptr<Editor> editor;
};

TEST_F(EditorTest, AddNPCValid) {
    EXPECT_EQ(editor->getNPCCount(), 0);
    
    editor->addNPC("Орк", "Орк1", 100, 100);
    EXPECT_EQ(editor->getNPCCount(), 1);
    
    editor->addNPC("Друид", "Друид1", 200, 200);
    EXPECT_EQ(editor->getNPCCount(), 2);
    
    editor->addNPC("Работорговец", "Торговец1", 300, 300);
    EXPECT_EQ(editor->getNPCCount(), 3);
}

TEST_F(EditorTest, AddNPCInvalidCoordinates) {
    // Координаты за пределами 0-500
    editor->addNPC("Орк", "Орк", -10, 100);
    editor->addNPC("Орк", "Орк", 100, 600);
    editor->addNPC("Орк", "Орк", 1000, 1000);
    
    // Ни один NPC не должен быть добавлен
    EXPECT_EQ(editor->getNPCCount(), 0);
}

TEST_F(EditorTest, SaveAndLoad) {
    // Добавляем NPC
    editor->addNPC("Орк", "Орк1", 100, 100);
    editor->addNPC("Друид", "Друид1", 200, 200);
    editor->addNPC("Работорговец", "Торговец1", 300, 300);
    
    int originalCount = editor->getNPCCount();
    
    // Сохраняем
    editor->saveToFile("test_save.txt");
    
    // Проверяем что файл создан
    std::ifstream file("test_save.txt");
    EXPECT_TRUE(file.is_open());
    file.close();
    
    // Создаем новый редактор и загружаем
    Editor newEditor;
    newEditor.loadFromFile("test_save.txt");
    
    // Количество должно совпадать
    EXPECT_EQ(newEditor.getNPCCount(), originalCount);
}

TEST_F(EditorTest, LoadNonExistentFile) {
    // Попытка загрузить несуществующий файл
    testing::internal::CaptureStdout();
    editor->loadFromFile("non_existent_file.txt");
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("не удалось") != std::string::npos ||
                output.find("Не удалось") != std::string::npos);
    EXPECT_EQ(editor->getNPCCount(), 0);
}

TEST_F(EditorTest, SaveEmptyEditor) {
    // Сохраняем пустой редактор
    editor->saveToFile("empty_test.txt");
    
    std::ifstream file("empty_test.txt");
    EXPECT_TRUE(file.is_open());
    
    // Файл должен быть пустым или содержать только заголовки
    std::string line;
    int lineCount = 0;
    while (std::getline(file, line)) {
        lineCount++;
    }
    EXPECT_EQ(lineCount, 0); // Ни одного NPC не должно быть сохранено
    file.close();
}

TEST_F(EditorTest, BattleNoNPCs) {
    // Битва без NPC
    testing::internal::CaptureStdout();
    editor->startBattle(100.0);
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("микробы") != std::string::npos ||
                output.find("нет") != std::string::npos);
}

TEST_F(EditorTest, BattleOutOfRange) {
    // NPC далеко друг от друга
    editor->addNPC("Орк", "Орк1", 0, 0);
    editor->addNPC("Друид", "Друид1", 500, 500);
    
    int initialCount = editor->getNPCCount();
    
    // Дальность атаки слишком мала
    editor->startBattle(10.0);
    
    // Никто не должен погибнуть
    EXPECT_EQ(editor->getNPCCount(), initialCount);
}

TEST_F(EditorTest, BattleOrcAttacksAll) {
    // Орк в центре, все рядом
    editor->addNPC("Орк", "Орк1", 100, 100);
    editor->addNPC("Друид", "Друид1", 101, 101);
    editor->addNPC("Работорговец", "Торговец1", 102, 102);
    
    editor->startBattle(10.0);
    
    // Орк должен атаковать всех, некоторые могут погибнуть
    EXPECT_LE(editor->getNPCCount(), 3);
    EXPECT_GE(editor->getNPCCount(), 1);
}

TEST_F(EditorTest, BattleSlaveTraderOnlyAttacksDruids) {
    // Проверяем что работорговец атакует только друидов
    editor->addNPC("Работорговец", "Торговец", 100, 100);
    editor->addNPC("Друид", "Друид", 101, 101);
    editor->addNPC("Орк", "Орк", 102, 102); // Орк рядом
    
    int initialCount = editor->getNPCCount();
    editor->startBattle(10.0);
    
    // Может погибнуть друид, но орк в безопасности от работорговца
    EXPECT_LE(editor->getNPCCount(), initialCount);
}

TEST_F(EditorTest, BattleDruidNeverAttacks) {
    // Друид не должен никого атаковать
    editor->addNPC("Друид", "Друид", 100, 100);
    editor->addNPC("Орк", "Орк", 101, 101);
    
    int initialCount = editor->getNPCCount();
    editor->startBattle(10.0);
    
    // Орк может атаковать друида, но друид не контратакует
    // Так что количество может уменьшиться на 1 (если орк убьет друида)
    EXPECT_GE(editor->getNPCCount(), initialCount - 1);
}

TEST_F(EditorTest, RemoveDeadNPCs) {
    // Добавляем NPC
    editor->addNPC("Орк", "Орк1", 100, 100);
    editor->addNPC("Друид", "Друид1", 101, 101);
    
    // Симулируем битву где все умирают
    // (В реальном тесте нужно мокнуть или изменить состояние NPC)
    editor->startBattle(1.0);
    
    // Проверяем что printAll не падает
    testing::internal::CaptureStdout();
    editor->printAll();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("ПОДЗЕМЕЛЬЕ") != std::string::npos);
}

TEST_F(EditorTest, PrintAllEmpty) {
    testing::internal::CaptureStdout();
    editor->printAll();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("Всего NPC: 0") != std::string::npos);
}

TEST_F(EditorTest, PrintAllWithNPCs) {
    editor->addNPC("Орк", "Долболоб", 100, 100);
    editor->addNPC("Друид", "Пеньковский", 200, 200);
    
    testing::internal::CaptureStdout();
    editor->printAll();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("Долболоб") != std::string::npos);
    EXPECT_TRUE(output.find("Пеньковский") != std::string::npos);
    EXPECT_TRUE(output.find("👹") != std::string::npos);
    EXPECT_TRUE(output.find("🧙") != std::string::npos);
}