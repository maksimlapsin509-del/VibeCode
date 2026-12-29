#pragma once

#include <Geode/Geode.hpp>

// Global, saved state of the mod. Everything lives in this namespace so the
// GUI and the game hooks always read the same values.
namespace vc {
    // Cheats tab
    inline bool speedHack = false;
    inline int speed = 100; // hundredths: 100 = 1.00x, range 10..500 (0.10x..5.00x)
    inline bool noclip = false;
    inline bool autoCoins = false;
    inline bool verifyHack = false;

    // Settings tab
    inline bool autoRetry = false;
    inline bool freezeAttempts = false;
    inline bool hidePlayer = false;
    inline bool rgbPlayer = false;
    inline bool hitboxes = false;
    inline bool showFps = false;
    inline bool animations = true;
    inline bool hideTrail = false; // reserved (not shown in GUI yet)

    inline void load() {
        auto mod = geode::Mod::get();
        speedHack = mod->getSavedValue<bool>("speed-hack", false);
        speed = mod->getSavedValue<int>("speed", 100);
        if (speed < 10) speed = 10;
        if (speed > 500) speed = 500;
        noclip = mod->getSavedValue<bool>("noclip", false);
        autoCoins = mod->getSavedValue<bool>("auto-coins", false);
        verifyHack = mod->getSavedValue<bool>("verify-hack", false);

        autoRetry = mod->getSavedValue<bool>("auto-retry", false);
        freezeAttempts = mod->getSavedValue<bool>("freeze-attempts", false);
        hidePlayer = mod->getSavedValue<bool>("hide-player", false);
        rgbPlayer = mod->getSavedValue<bool>("rgb-player", false);
        hitboxes = mod->getSavedValue<bool>("hitboxes", false);
        showFps = mod->getSavedValue<bool>("show-fps", false);
        animations = mod->getSavedValue<bool>("animations", true);
    }

    inline void saveBool(char const* key, bool value) {
        geode::Mod::get()->setSavedValue<bool>(key, value);
    }

    inline void saveSpeed() {
        geode::Mod::get()->setSavedValue<int>("speed", speed);
    }
}

namespace vibecode {
    // Opens the menu, or closes it if it is already open.
    void toggleMenu();
    void closeMenu();
    // Finishes the current level immediately (main.cpp).
    void instantComplete();
}
