#include "observer.h"

std::mutex TextObserver::console_mutex;

void TextObserver::onFight(const std::shared_ptr<NPC>& attacker, 
                          const std::shared_ptr<NPC>& defender, 
                          bool win) {
    if (win) {
        std::lock_guard<std::mutex> lock(console_mutex);
        std::cout << attacker->getType() << " " << attacker->getName() 
                  << " attacks " << defender->getType() << " " << defender->getName() 
                  << " at (" << defender->getX() << ", " << defender->getY() << ") -> ";
        std::cout << (win ? "KILLED" : "MISSED") << std::endl;
    }
}

FileObserver::FileObserver(const std::string& filename) {
    logfile.open(filename, std::ios::app);
}

FileObserver::~FileObserver() {
    if (logfile.is_open()) {
        logfile.close();
    }
}

void FileObserver::onFight(const std::shared_ptr<NPC>& attacker, 
                          const std::shared_ptr<NPC>& defender, 
                          bool win) {
    if (logfile.is_open()) {
        std::lock_guard<std::mutex> lock(file_mutex);
        logfile << attacker->getType() << " " << attacker->getName() 
                << " attacks " << defender->getType() << " " << defender->getName() 
                << " at (" << defender->getX() << ", " << defender->getY() << ") -> "
                << (win ? "KILLED" : "MISSED") << "\n";
        logfile.flush();
    }
}