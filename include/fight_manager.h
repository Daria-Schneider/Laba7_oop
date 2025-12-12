#pragma once

#include <queue>
#include <memory>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include "npc.h"

struct FightEvent {
    std::shared_ptr<NPC> attacker;
    std::shared_ptr<NPC> defender;
};

class FightManager {
private:
    std::queue<FightEvent> events;
    std::mutex queue_mutex;
    std::condition_variable cv;
    std::atomic<bool> running;
    
    FightManager() : running(true) {}
    
public:
    static FightManager& getInstance() {
        static FightManager instance;
        return instance;
    }
    
    FightManager(const FightManager&) = delete;
    FightManager& operator=(const FightManager&) = delete;
    
    void addEvent(FightEvent&& event);
    void processEvents();
    void stop();
    bool isRunning() const { return running; }
};