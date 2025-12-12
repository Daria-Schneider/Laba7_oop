#include <gtest/gtest.h>
#include <sstream>
#include "npc_factory.h"

TEST(FactoryTest, CreateNPC) {
    auto dragon = NPCFactory::create(NpcType::Dragon, "TestDragon", 10, 20);
    auto frog = NPCFactory::create(NpcType::Frog, "TestFrog", 30, 40);
    auto knight = NPCFactory::create(NpcType::Knight, "TestKnight", 50, 60);
    
    EXPECT_NE(dragon, nullptr);
    EXPECT_NE(frog, nullptr);
    EXPECT_NE(knight, nullptr);
    
    EXPECT_EQ(dragon->getType(), "Dragon");
    EXPECT_EQ(frog->getType(), "Frog");
    EXPECT_EQ(knight->getType(), "Knight");
}

TEST(FactoryTest, MovementParams) {
    auto dragon = NPCFactory::create(NpcType::Dragon, "Dragon", 0, 0);
    auto frog = NPCFactory::create(NpcType::Frog, "Frog", 0, 0);
    auto knight = NPCFactory::create(NpcType::Knight, "Knight", 0, 0);
    
    // Проверяем параметры перемещения из таблицы
    EXPECT_EQ(dragon->getMoveDistance(), 50);
    EXPECT_EQ(dragon->getAttackDistance(), 30);
    
    EXPECT_EQ(frog->getMoveDistance(), 1);
    EXPECT_EQ(frog->getAttackDistance(), 10);
    
    EXPECT_EQ(knight->getMoveDistance(), 30);
    EXPECT_EQ(knight->getAttackDistance(), 10);
}