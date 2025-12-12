#include <gtest/gtest.h>
#include "dragon.h"
#include "frog.h"
#include "knight.h"

TEST(NPCTest, CreationAndMovement) {
    auto dragon = std::make_shared<Dragon>("Dragon1", 100, 100);
    auto frog = std::make_shared<Frog>("Frog1", 200, 200);
    auto knight = std::make_shared<Knight>("Knight1", 300, 300);
    
    EXPECT_EQ(dragon->getName(), "Dragon1");
    EXPECT_EQ(dragon->getMoveDistance(), 50);
    EXPECT_EQ(dragon->getAttackDistance(), 30);
    
    EXPECT_EQ(frog->getMoveDistance(), 1);
    EXPECT_EQ(frog->getAttackDistance(), 10);
    
    EXPECT_EQ(knight->getMoveDistance(), 30);
    EXPECT_EQ(knight->getAttackDistance(), 10);
    
    EXPECT_TRUE(dragon->isAlive());
    dragon->kill();
    EXPECT_FALSE(dragon->isAlive());
}

TEST(NPCTest, DiceRoll) {
    auto dragon = std::make_shared<Dragon>("Dragon1", 0, 0);
    
    for (int i = 0; i < 100; i++) {
        int roll = dragon->rollDice();
        EXPECT_GE(roll, 1);
        EXPECT_LE(roll, 6);
    }
}

TEST(NPCTest, DistanceCheck) {
    auto npc1 = std::make_shared<Dragon>("Dragon1", 0, 0);
    auto npc2 = std::make_shared<Dragon>("Dragon2", 29, 0);
    auto npc3 = std::make_shared<Dragon>("Dragon3", 31, 0);
    
    EXPECT_TRUE(npc1->isClose(npc2));
    EXPECT_FALSE(npc1->isClose(npc3));
}