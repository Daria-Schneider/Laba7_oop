#pragma once

#include <memory>
#include <iostream>
#include <fstream>
#include <mutex>
#include "npc.h"

class IFightObserver {
public:
    virtual ~IFightObserver() = default;
    virtual void onFight(const std::shared_ptr<NPC>& attacker, 
                        const std::shared_ptr<NPC>& defender, 
                        bool win) = 0;
};

class TextObserver : public IFightObserver {
private:
    static std::mutex console_mutex;
    
public:
    void onFight(const std::shared_ptr<NPC>& attacker, 
                const std::shared_ptr<NPC>& defender, 
                bool win) override;
};

class FileObserver : public IFightObserver {
private:
    std::ofstream logfile;
    std::mutex file_mutex;
    
public:
    FileObserver(const std::string& filename = "log.txt");
    ~FileObserver();
    
    void onFight(const std::shared_ptr<NPC>& attacker, 
                const std::shared_ptr<NPC>& defender, 
                bool win) override;
};