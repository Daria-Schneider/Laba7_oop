#include "npc.h"
#include "observer.h"
#include <cmath>
#include <random>
#include <chrono>

NPC::NPC(const std::string& name, int x, int y, int move_dist, int attack_dist) 
    : name(name), x(x), y(y), alive(true), 
      move_distance(move_dist), attack_distance(attack_dist) {}

void NPC::move(int max_x, int max_y) {
    std::lock_guard<std::mutex> lock(mtx);
    
    static thread_local std::mt19937 gen(
        std::chrono::steady_clock::now().time_since_epoch().count());
    
    std::uniform_int_distribution<> dist_move(-move_distance, move_distance);
    std::uniform_int_distribution<> dist_type(0, 3);
    
    int dx = 0, dy = 0;
    
    int direction = dist_type(gen);
    switch (direction) {
        case 0: dx = dist_move(gen); break;
        case 1: dy = dist_move(gen); break;
        case 2: dx = dist_move(gen); dy = dist_move(gen); break;
    }
    
    int new_x = x + dx;
    int new_y = y + dy;
    
    if (new_x >= 0 && new_x <= max_x) x = new_x;
    if (new_y >= 0 && new_y <= max_y) y = new_y;
}

int NPC::rollDice() const {
    static thread_local std::mt19937 gen(
        std::chrono::steady_clock::now().time_since_epoch().count());
    std::uniform_int_distribution<> dist(1, 6);
    return dist(gen);
}

bool NPC::isClose(const std::shared_ptr<NPC>& other) const {
    if (!other || !other->isAlive()) return false;
    
    std::lock_guard<std::mutex> lock(mtx);
    int other_x = other->getX();
    int other_y = other->getY();
    
    int dx = x - other_x;
    int dy = y - other_y;
    double distance = std::sqrt(dx * dx + dy * dy);
    
    return distance <= attack_distance;
}

void NPC::subscribe(const std::shared_ptr<IFightObserver>& observer) {
    observers.push_back(observer);
}

void NPC::fightNotify(const std::shared_ptr<NPC>& defender, bool win) {
    for (auto& observer : observers) {
        observer->onFight(shared_from_this(), defender, win);
    }
}