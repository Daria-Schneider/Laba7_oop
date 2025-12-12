#include <iostream>
#include <fstream>
#include <memory>
#include <vector>
#include <random>
#include <thread>
#include <mutex>
#include <chrono>
#include <atomic>
#include <iomanip>

#include "npc.h"
#include "npc_factory.h"
#include "observer.h"
#include "fight_manager.h"

using namespace std::chrono_literals;

std::mutex console_mutex;
std::mutex npc_mutex;
std::atomic<bool> game_running{true};

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void drawMap(const std::vector<std::shared_ptr<NPC>>& npcs, int width, int height) {
    const int MAP_WIDTH = 50;
    const int MAP_HEIGHT = 20;
    
    char map[MAP_HEIGHT][MAP_WIDTH];
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = '.';
        }
    }
    
    std::lock_guard<std::mutex> lock(npc_mutex);
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            int x = (npc->getX() * MAP_WIDTH) / width;
            int y = (npc->getY() * MAP_HEIGHT) / height;
            
            if (x >= 0 && x < MAP_WIDTH && y >= 0 && y < MAP_HEIGHT) {
                char symbol = '?';
                std::string type = npc->getType();
                
                if (type == "Dragon") symbol = 'D';
                else if (type == "Frog") symbol = 'F';
                else if (type == "Knight") symbol = 'K';
                
                map[y][x] = symbol;
            }
        }
    }
    
    std::lock_guard<std::mutex> console_lock(console_mutex);
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            std::cout << map[y][x];
        }
        std::cout << std::endl;
    }
}

void printStatistics(const std::vector<std::shared_ptr<NPC>>& npcs) {
    std::lock_guard<std::mutex> lock(console_mutex);
    
    int total = npcs.size();
    int alive = 0;
    int dragons = 0, frogs = 0, knights = 0;
    int alive_dragons = 0, alive_frogs = 0, alive_knights = 0;
    
    for (const auto& npc : npcs) {
        std::string type = npc->getType();
        
        if (type == "Dragon") {
            dragons++;
            if (npc->isAlive()) alive_dragons++;
        } else if (type == "Frog") {
            frogs++;
            if (npc->isAlive()) alive_frogs++;
        } else if (type == "Knight") {
            knights++;
            if (npc->isAlive()) alive_knights++;
        }
        
        if (npc->isAlive()) alive++;
    }
    
    std::cout << "\n=== GAME STATISTICS ===" << std::endl;
    std::cout << "Total NPCs: " << total << std::endl;
    std::cout << "Alive: " << alive << " (" << (alive * 100 / total) << "%)" << std::endl;
    std::cout << "Dead: " << (total - alive) << std::endl;
    std::cout << "\nBy type:" << std::endl;
    std::cout << "  Dragons: " << alive_dragons << "/" << dragons << " alive" << std::endl;
    std::cout << "  Frogs: " << alive_frogs << "/" << frogs << " alive" << std::endl;
    std::cout << "  Knights: " << alive_knights << "/" << knights << " alive" << std::endl;
}

void checkProximity(std::vector<std::shared_ptr<NPC>>& npcs) {
    std::lock_guard<std::mutex> lock(npc_mutex);
    
    for (size_t i = 0; i < npcs.size(); i++) {
        if (!npcs[i]->isAlive()) continue;
        
        for (size_t j = i + 1; j < npcs.size(); j++) {
            if (!npcs[j]->isAlive()) continue;
            
            if (npcs[i]->isClose(npcs[j])) {
                FightManager::getInstance().addEvent({npcs[i], npcs[j]});
            }
        }
    }
}

int main() {
    const int MAX_X = 500;
    const int MAX_Y = 500;
    const int GAME_DURATION = 30;
    const int NUM_NPCS = 50;
    
    std::vector<std::shared_ptr<NPC>> npcs;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> type_dist(0, 2);
    
    auto text_observer = std::make_shared<TextObserver>();
    auto file_observer = std::make_shared<FileObserver>("battle_log.txt");
    
    std::cout << "Generating " << NUM_NPCS << " NPCs..." << std::endl;
    
    for (int i = 0; i < NUM_NPCS; i++) {
        NpcType type = static_cast<NpcType>(type_dist(gen));
        std::string type_name;
        
        switch (type) {
            case NpcType::Dragon: type_name = "Dragon"; break;
            case NpcType::Frog: type_name = "Frog"; break;
            case NpcType::Knight: type_name = "Knight"; break;
        }
        
        auto npc = NPCFactory::create(type, 
            type_name + "_" + std::to_string(i),
            gen() % MAX_X,
            gen() % MAX_Y);
            
        npc->subscribe(text_observer);
        npc->subscribe(file_observer);
        
        npcs.push_back(npc);
    }
    
    std::cout << "Starting game for " << GAME_DURATION << " seconds..." << std::endl;
    std::this_thread::sleep_for(2s);
    
    std::thread fight_thread([]() {
        FightManager::getInstance().processEvents();
    });
    
    std::thread move_thread([&npcs, MAX_X, MAX_Y]() {
        while (game_running) {
            {
                std::lock_guard<std::mutex> lock(npc_mutex);
                for (auto& npc : npcs) {
                    if (npc->isAlive()) {
                        npc->move(MAX_X, MAX_Y);
                    }
                }
            }
            
            checkProximity(npcs);
            
            std::this_thread::sleep_for(100ms);
        }
    });
    
    auto start_time = std::chrono::steady_clock::now();
    int seconds_passed = 0;
    
    while (seconds_passed < GAME_DURATION) {
        auto current_time = std::chrono::steady_clock::now();
        seconds_passed = std::chrono::duration_cast<std::chrono::seconds>(
            current_time - start_time).count();
        
        clearScreen();
        
        std::lock_guard<std::mutex> lock(console_mutex);
        std::cout << "=== NPC BATTLE SIMULATION (Variant 13) ===" << std::endl;
        std::cout << "Time: " << seconds_passed << "/" << GAME_DURATION << " seconds" << std::endl;
        std::cout << "Controls: Dragon(50,30) | Frog(1,10) | Knight(30,10)" << std::endl;
        std::cout << "===========================================" << std::endl;
        
        drawMap(npcs, MAX_X, MAX_Y);
        
        std::cout << "\nLegend: D-Dragon, F-Frog, K-Knight, .-empty" << std::endl;
        std::cout << "Check battle_log.txt for detailed fight history" << std::endl;
        
        std::this_thread::sleep_for(1s);
    }
    
    game_running = false;
    
    FightManager::getInstance().stop();
    move_thread.join();
    fight_thread.join();
    
    clearScreen();
    printStatistics(npcs);
    
    std::ofstream out_file("survivors.txt");
    out_file << "Survivors after " << GAME_DURATION << " seconds:\n";
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            out_file << npc->getType() << " " << npc->getName() 
                     << " at (" << npc->getX() << ", " << npc->getY() << ")\n";
        }
    }
    out_file.close();
    
    std::cout << "\nSurvivors saved to survivors.txt" << std::endl;
    std::cout << "Battle log saved to battle_log.txt" << std::endl;
    
    return 0;
}