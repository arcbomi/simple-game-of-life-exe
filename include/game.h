#pragma once

#define M 100
#define N 100

#include <raylib.h>
#include "state.h"

// Global data structures: use Raylib `Color` directly for each cell.
// A special color (LIGHTGRAY) represents an empty cell.
extern Cell mapA[M][N];
extern Cell mapB[M][N];
extern bool useA;
extern bool editMode; // New variable to track edit mode

// Function declarations
void randomize();
void clear();
void calculate(const Cell now[M][N], Cell next[M][N]);
void renewMap();
void step();
void toggleCell(int x, int y, const Cell &cell); // accept a Cell wrapper
const Cell (*getCurrentMap())[N];
// Load a map from a textual representation. See implementation for format
// rules; accepts strings like:
//   "11001..."  (linear, fills row-major; if length==N repeats per-row)
//   "001;110;000" (semicolon-separated rows)
//   "--map=..." handled by main; this function just accepts the payload.
void loadMapFromString(const char *s);
