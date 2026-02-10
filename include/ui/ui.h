#pragma once

#include <raylib.h>
#include "state.h"

// Handle UI input (buttons, etc.)
void handleUI();

// Draw UI overlays (buttons, status)
void drawUI();

// Draw color palette and query selected draw state (returns a Cell)
Cell getSelectedState();
