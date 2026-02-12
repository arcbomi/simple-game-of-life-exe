#pragma once
#include <string>

// Return localized string for a key. Keys used in UI: "run","edit","restart","finish","help","dominant"
std::string i18n_get(const char *key);

// Initialize i18n system: loads UI font (appFont) with required glyph ranges
// Returns true if a TTF was loaded and glyphs generated, false if default font used.
bool i18n_init();
