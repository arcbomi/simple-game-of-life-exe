#pragma once
#include <string>

struct Config {
    bool lattice = true; // draw grid lines
    bool render = true;  // not used, kept for compatibility
    int sleep = 100;     // ms between generations
    int space = 8;       // pixel size per cell
    std::string caption = "Game of Life (raylib)";
    bool createMap = true;
    std::string help_url = ""; // optional URL for help/tutorial (can be set in .conf)
    std::string lang = "en"; // language code for UI strings (e.g. "en", "zh")
};

// Load configuration from a simple key=value .conf file in the working directory
Config loadConfigFromFile(const char* path = ".conf");

// Function declarations
std::string getConfig(const char* configFile, const char* vName);
Config fileConfig();
// Return the loaded application config (cached). Call early in startup if needed.
const Config &getAppConfig();
