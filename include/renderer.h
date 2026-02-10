#pragma once

#pragma once

#include <raylib.h>
#include "state.h"

// Function to render the current game state (reads Cell grid via getCurrentMap)
void renderGame();

// Optional helpers (not used everywhere): render a single cell at grid coords
void renderCell(int x, int y, const Cell &cell);
