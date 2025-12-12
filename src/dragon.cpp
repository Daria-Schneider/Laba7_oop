#include "dragon.h"
#include "frog.h"
#include "knight.h"

Dragon::Dragon(const std::string& name, int x, int y) 
    : NPC(name, x, y, 50, 30) {}

bool Dragon::accept(const std::shared_ptr<FightVisitor>& attacker) {
    return attacker->visit(std::dynamic_pointer_cast<Dragon>(shared_from_this()));
}

bool Dragon::fight(const std::shared_ptr<Dragon>& other) {
    fightNotify(other, true);
    return true;
}

bool Dragon::fight(const std::shared_ptr<Frog>& other) {
    fightNotify(other, true);
    return true;
}

bool Dragon::fight(const std::shared_ptr<Knight>& other) {
    fightNotify(other, true);
    return true;
}