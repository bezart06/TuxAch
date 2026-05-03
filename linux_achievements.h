#ifndef LINUX_ACHIEVEMENTS_H
#define LINUX_ACHIEVEMENTS_H

#include <string>
#include <vector>

struct Achievement {
    std::string id;
    std::string title;
    std::string description;
    std::string icon; // path to icon, e.g., "terminal"
    bool unlocked = false;
};

// The interface every plugin must implement
class AchievementPlugin {
public:
    virtual ~AchievementPlugin() = default;
    virtual std::string getPluginName() = 0;
    virtual std::vector<Achievement> initializeAchievements() = 0;

    virtual void evaluate(std::vector<Achievement>& achievements) = 0;
};

// C-linkage factory functions for loading the shared library
extern "C" {
    typedef AchievementPlugin* (*CreatePluginFunc)();
    typedef void (*DestroyPluginFunc)(AchievementPlugin*);
}

#endif
