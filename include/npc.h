#pragma once

#include <memory>
#include <string>
#include <mutex>
#include <random>
#include <vector>

class FightVisitor;
class IFightObserver;

enum class NpcType {
    Dragon,
    Frog,
    Knight
};

class NPC : public std::enable_shared_from_this<NPC> {
protected:
    std::string name;
    int x, y;
    bool alive;
    mutable std::mutex mtx;
    int move_distance;
    int attack_distance;
    
public:
    NPC(const std::string& name, int x, int y, int move_dist, int attack_dist);
    virtual ~NPC() = default;
    
    virtual bool accept(const std::shared_ptr<FightVisitor>& attacker) = 0;
    virtual bool fight(const std::shared_ptr<class Dragon>& other) = 0;
    virtual bool fight(const std::shared_ptr<class Frog>& other) = 0;
    virtual bool fight(const std::shared_ptr<class Knight>& other) = 0;
    
    virtual void move(int max_x, int max_y);
    int rollDice() const;
    bool isClose(const std::shared_ptr<NPC>& other) const;
    
    std::string getName() const { return name; }
    int getX() const { std::lock_guard<std::mutex> lock(mtx); return x; }
    int getY() const { std::lock_guard<std::mutex> lock(mtx); return y; }
    bool isAlive() const { return alive; }
    void kill() { alive = false; }
    int getMoveDistance() const { return move_distance; }
    int getAttackDistance() const { return attack_distance; }
    
    virtual std::string getType() const = 0;
    
    void subscribe(const std::shared_ptr<IFightObserver>& observer);
    void fightNotify(const std::shared_ptr<NPC>& defender, bool win);
    
private:
    std::vector<std::shared_ptr<IFightObserver>> observers;
};

using NPCPtr = std::shared_ptr<NPC>;