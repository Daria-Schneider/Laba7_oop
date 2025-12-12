#pragma once

#include "npc.h"
#include "fight_visitor.h"

class Knight : public NPC
{
public:
    Knight(const std::string& name, int x, int y);
    
    bool accept(const std::shared_ptr<FightVisitor>& attacker) override;
    
    bool fight(const std::shared_ptr<Dragon>& other) override;
    bool fight(const std::shared_ptr<Frog>& other) override;
    bool fight(const std::shared_ptr<Knight>& other) override;
    
    std::string getType() const override { return "Knight"; }
};