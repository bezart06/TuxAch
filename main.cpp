#include "linux_achievements.h"
#include <iostream>
#include <fstream>
#include <dlfcn.h>
#include <unistd.h>
#include <set>

void triggerNotification(const Achievement& ach) {
    std::string command = "notify-send -i " + ach.icon + " 'Achievement Unlocked: " + ach.title + "' '" + ach.description + "'";
    std::system(command.c_str());
}

std::string getSaveFilePath() {
    const char* home = getenv("HOME");
    if (!home) return "achievements_save.txt";
    return std::string(home) + "/.config/linux_achievements_save.txt";
}

std::set<std::string> loadUnlockedState() {
    std::set<std::string> unlocked;
    std::ifstream file(getSaveFilePath());
    std::string line;
    if (file.is_open()) {
        while (std::getline(file, line)) {
            unlocked.insert(line);
        }
        file.close();
    }
    return unlocked;
}

void saveUnlockedState(const std::string& id) {
    std::ofstream file(getSaveFilePath(), std::ios::app);
    if (file.is_open()) {
        file << id << "\n";
        file.close();
    }
}

int main(int argc, char* argv[]) {
    bool debugMode = false;
    std::string debugTriggerId = "";

    if (argc > 1) {
        std::string arg = argv[1];
        if (arg == "--debug") debugMode = true;
        else if (arg == "--trigger" && argc > 2) debugTriggerId = argv[2];
    }

    void* pluginHandle = dlopen("./base_achievements.so", RTLD_LAZY);
    if (!pluginHandle) {
        std::cerr << "Failed to load plugin: " << dlerror() << '\n';
        return 1;
    }

    CreatePluginFunc createPlugin = (CreatePluginFunc)dlsym(pluginHandle, "create");
    AchievementPlugin* basePlugin = createPlugin();

    std::vector<Achievement> myAchievements = basePlugin->initializeAchievements();

    std::set<std::string> alreadyUnlocked = loadUnlockedState();

    if (debugMode) {
        std::cout << "[DEBUG] Loaded " << alreadyUnlocked.size() << " previously unlocked achievements.\n";
    }

    for (auto& ach : myAchievements) {
        if (alreadyUnlocked.find(ach.id) != alreadyUnlocked.end()) {
            ach.unlocked = true;
        }
    }

    if (!debugTriggerId.empty()) {
        for (auto& ach : myAchievements) {
            if (ach.id == debugTriggerId) {
                triggerNotification(ach);
                saveUnlockedState(ach.id);
                std::cout << "[DEBUG] Force triggered and saved: " << ach.title << "\n";
            }
        }
        return 0;
    }

    std::cout << "Running achievement daemon in background...\n";
    while (true) {
        basePlugin->evaluate(myAchievements);

        for (auto& ach : myAchievements) {
            if (ach.unlocked && alreadyUnlocked.find(ach.id) == alreadyUnlocked.end()) {

                triggerNotification(ach);
                if (debugMode) std::cout << "[DEBUG] Unlocked new: " << ach.title << "\n";

                alreadyUnlocked.insert(ach.id);
                saveUnlockedState(ach.id);
            }
        }
        sleep(3);
    }

    return 0;
}
