#pragma once
#include "state.h"

// Palette input/drawing and selection API
void palette_handleInput();
void palette_draw();
Cell palette_getSelectedState();
// Programmatically set selected palette index (0 = empty)
void palette_setSelectedIndex(int idx);
// Return currently selected palette index
int palette_getSelectedIndex();
