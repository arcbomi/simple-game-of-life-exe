#include "i18n.h"
#include "config.h"
#include "font.h"
#include <raylib.h>
#include <vector>
#include <io.h>
#include <stdio.h>
#include <map>

static const std::map<std::string, std::map<std::string, std::string>> TRANSLATIONS = {
    { "en", {
        { "run", "Run" },
        { "edit", "Edit" },
        { "restart", "Restart" },
        { "finish", "Finish" },
        { "help", "?" },
        { "dominant", "Dominant id: %d" }
    } },
    { "ru", {
        { "run", "Запустить" },
        { "edit", "Редактировать" },
        { "restart", "Перезапустить" },
        { "finish", "Завершить" },
        { "help", "?" },
        { "dominant", "Доминирующий id: %d" }
    } },
    { "kk", {
        // NOTE: these are basic placeholders in Latin Kazakh; please replace with native-reviewed translations if needed
        { "run", "Jürgizu" },
        { "edit", "Tüzetiw" },
        { "restart", "Qayta jürgizu" },
        { "finish", "Ayaqtaw" },
        { "help", "?" },
        { "dominant", "Dominant id: %d" }
    } }
};

std::string i18n_get(const char *key) {
    const Config &cfg = getAppConfig();
    std::string lang = cfg.lang;
    if (lang.empty()) lang = "en";
    // normalize to first two letters
    if (lang.size() > 2) lang = lang.substr(0,2);
    auto it = TRANSLATIONS.find(lang);
    if (it != TRANSLATIONS.end()) {
        auto it2 = it->second.find(key);
        if (it2 != it->second.end()) return it2->second;
    }
    // fallback to English
    auto itEn = TRANSLATIONS.find("en");
    if (itEn != TRANSLATIONS.end()) {
        auto it3 = itEn->second.find(key);
        if (it3 != itEn->second.end()) return it3->second;
    }
    // last resort: return key
    return std::string(key);
}

bool i18n_init() {
    const char *fontPath = "assets/DejaVuSans.ttf";
    if (_access(fontPath, 0) != -1) {
        // Build glyph list: ASCII, Cyrillic, Latin Extended-A (for Kazakh Latin letters)
        std::vector<int> glyphs;
        for (int c = 32; c < 127; ++c) glyphs.push_back(c);
        for (int c = 0x0400; c <= 0x04FF; ++c) glyphs.push_back(c);
        for (int c = 0x0100; c <= 0x017F; ++c) glyphs.push_back(c);
        appFont = LoadFontEx(fontPath, 32, glyphs.data(), (int)glyphs.size());
    } else {
        appFont = GetFontDefault();
    }

    if (appFont.texture.id != 0) {
        printf("i18n: Loaded font from %s, texture id=%d, baseSize=%d\n", fontPath, appFont.texture.id, appFont.baseSize);
    } else {
        printf("i18n: Using default font (limited glyph coverage)\n");
    }

    // Debug: print sample translation bytes
    const std::string sample = i18n_get("run");
    printf("i18n 'run' as string: %s\n", sample.c_str());
    printf("i18n 'run' bytes in hex: ");
    for (unsigned char c : sample) printf("%02X ", c);
    printf("\n");

    return (appFont.texture.id != 0);
}
