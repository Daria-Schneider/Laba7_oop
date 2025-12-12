#include <gtest/gtest.h>

#include "dragon.h"
#include "frog.h"
#include "knight.h"
#include "fight_visitor.h"

class MockObserver : public IFightObserver {
public:
    bool fightObserved = false;
    std::shared_ptr<NPC> lastAttacker;
    std::shared_ptr<NPC> lastDefender;
    bool lastSuccess = false;

    void onFight(const std::shared_ptr<NPC>& attacker, 
                 const std::shared_ptr<NPC>& defender, 
                 bool success) override {
        fightObserved = true;
        lastAttacker = attacker;
        lastDefender = defender;
        lastSuccess = success;
    }
};

TEST(VisitorTest, FightRules) {
    auto dragon = std::make_shared<Dragon>("Dragon", 0, 0);
    auto frog = std::make_shared<Frog>("Frog", 0, 0);
    auto knight = std::make_shared<Knight>("Knight", 0, 0);

    auto observer = std::make_shared<MockObserver>();

    auto visitor1 = std::make_shared<FightVisitor>(frog, observer);
    frog->accept(visitor1);

    EXPECT_TRUE(observer->fightObserved);
    EXPECT_EQ(observer->lastAttacker, frog);
    EXPECT_EQ(observer->lastDefender, frog);
}

TEST(VisitorTest, VisitorAttacker) {
    auto knight = std::make_shared<Knight>("Knight", 0, 0);
    auto visitor = std::make_shared<FightVisitor>(knight);

    EXPECT_EQ(visitor->getAttacker(), knight);
}