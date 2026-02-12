#include "config.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <io.h>
#include <windows.h>

// Implementation of getConfig
std::string getConfig(const char* configFile, const char* vName) {
    std::ifstream cFile(configFile);
    if (cFile.is_open()) {
        std::string line;
        while (std::getline(cFile, line)) {
            line.erase(std::remove_if(line.begin(), line.end(), isspace), line.end());
            if (line.empty() || line[0] == '#') continue;
            auto eq = line.find('=');
            if (eq == std::string::npos) continue;
            auto name = line.substr(0, eq);
            auto val = line.substr(eq + 1);
            if (name == vName) return val;
        }
    } else {
        // optional: don't show a modal message box here in library code
    }
    return std::string();
}

// Implementation of fileConfig
Config fileConfig() {
    Config cfg;
    const char* path = ".conf";
    if (_access(path, 0) != -1) {
        std::string v;
        v = getConfig(path, "lattice"); if (!v.empty()) std::istringstream(v) >> cfg.lattice;
        v = getConfig(path, "render"); if (!v.empty()) std::istringstream(v) >> cfg.render;
        v = getConfig(path, "sleep"); if (!v.empty()) cfg.sleep = std::stoi(v);
        v = getConfig(path, "space"); if (!v.empty()) cfg.space = std::stoi(v);
        v = getConfig(path, "caption"); if (!v.empty()) cfg.caption = v;
    v = getConfig(path, "help_url"); if (!v.empty()) cfg.help_url = v;
        v = getConfig(path, "lang"); if (!v.empty()) cfg.lang = v;
        v = getConfig(path, "createMap"); if (!v.empty()) std::istringstream(v) >> cfg.createMap;
    }
    return cfg;
}

// Cached application config. Loads once from .conf on first call.
const Config &getAppConfig() {
    static Config cfg = fileConfig();
    return cfg;
}
