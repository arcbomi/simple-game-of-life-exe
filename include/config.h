#pragma once
#include <string>

struct Config {
    bool lattice = true;
    bool render = true;
    int sleep = 100;
    int space = 8;
    std::string caption = "Game of Life (raylib)";
    bool createMap = true;
    std::string help_url = "";
    std::string lang = "en";
};

Config loadConfigFromFile(const char* path = ".conf");

std::string getConfig(const char* configFile, const char* vName);
Config fileConfig();
const Config &getAppConfig();
