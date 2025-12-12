#include "knight.h"
#include "dragon.h"
#include "frog.h"

Knight::Knight(const std::string& name, int x, int y) 
    : NPC(name, x, y, 30, 10) {}

bool Knight::accept(const std::shared_ptr<FightVisitor>& attacker) {
    return attacker->visit(std::dynamic_pointer_cast<Knight>(shared_from_this()));
}

bool Knight::fight(const std::shared_ptr<Dragon>& other) {
    fightNotify(other, true);
    return true;
}

bool Knight::fight(const std::shared_ptr<Frog>& other) {
    fightNotify(other, true);
    return true;
}

bool Knight::fight(const std::shared_ptr<Knight>& other) {
    fightNotify(other, true);
    return true;
}