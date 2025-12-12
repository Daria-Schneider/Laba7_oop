#include "frog.h"
#include "dragon.h"
#include "knight.h"

Frog::Frog(const std::string& name, int x, int y) 
    : NPC(name, x, y, 1, 10) {}

bool Frog::accept(const std::shared_ptr<FightVisitor>& attacker) {
    return attacker->visit(std::dynamic_pointer_cast<Frog>(shared_from_this()));
}

bool Frog::fight(const std::shared_ptr<Dragon>& other) {
    fightNotify(other, true);
    return true;
}

bool Frog::fight(const std::shared_ptr<Frog>& other) {
    fightNotify(other, true);
    return true;
}

bool Frog::fight(const std::shared_ptr<Knight>& other) {
    fightNotify(other, true);
    return true;
}