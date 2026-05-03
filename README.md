# TuxAch - Linux Achievement System

A background daemon that gamifies your Linux experience. It monitors system usage and unlocks achievements when you reach certain milestones.

## Usage for Players

1. Download the latest release archive from the Releases page.
2. Extract the files to a folder.
3. Open a terminal in that folder.
4. Run the executable: `./linux_achievements`

## Usage for Developers

You can create custom achievement packs using C++.

1. Include `linux_achievements.h` in your project.
2. Inherit from the AchievementPlugin class.
3. Compile your plugin as a shared library: 

`g++ -shared -fPIC your_plugin.cpp -o your_plugin.so`

4. Place the .so file in the same directory as the main executable.

## Requirements

- Linux operating system
- notify-send command for desktop notifications
- g++ compiler for building plugins
