#include "fight_visitor.h"
#include "dragon.h"
#include "frog.h"
#include "knight.h"

FightVisitor::FightVisitor(const std::shared_ptr<NPC>& attacker, 
                          const std::shared_ptr<IFightObserver>& observer)
    : attacker(attacker), observer(observer) {}

bool FightVisitor::visit(const std::shared_ptr<Dragon>& defender) {
    int attack_power = attacker->rollDice();
    int defense_power = defender->rollDice();
    bool success = (attack_power > defense_power);
    
    if (observer) {
        observer->onFight(attacker, defender, success);
    }
    return success;
}

bool FightVisitor::visit(const std::shared_ptr<Frog>& defender) {
    int attack_power = attacker->rollDice();
    int defense_power = defender->rollDice();
    bool success = (attack_power > defense_power);
    
    if (observer) {
        observer->onFight(attacker, defender, success);
    }
    return success;
}

bool FightVisitor::visit(const std::shared_ptr<Knight>& defender) {
    int attack_power = attacker->rollDice();
    int defense_power = defender->rollDice();
    bool success = (attack_power > defense_power);
    
    if (observer) {
        observer->onFight(attacker, defender, success);
    }
    return success;
}