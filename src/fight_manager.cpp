#include "fight_manager.h"
#include "fight_visitor.h"
#include <iostream>
#include <chrono>

using namespace std::chrono_literals;

void FightManager::addEvent(FightEvent&& event) {
    std::lock_guard<std::mutex> lock(queue_mutex);
    events.push(std::move(event));
    cv.notify_one();
}

void FightManager::processEvents() {
    while (running) {
        std::unique_lock<std::mutex> lock(queue_mutex);
        
        if (events.empty()) {
            cv.wait_for(lock, 100ms, [this]() { return !events.empty() || !running; });
            if (!running) break;
        }
        
        if (!events.empty()) {
            FightEvent event = std::move(events.front());
            events.pop();
            lock.unlock();
            
            if (event.attacker->isAlive() && event.defender->isAlive()) {
                auto visitor = std::make_shared<FightVisitor>(event.attacker);
                bool success = event.defender->accept(visitor);
                
                if (success) {
                    event.defender->kill();
                }
            }
        }
        
        std::this_thread::sleep_for(50ms);
    }
}

void FightManager::stop() {
    running = false;
    cv.notify_all();
}