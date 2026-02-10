#include "state.h"

// Define the shared palette used by the game and UI. Keep this stable so
// both renderer and game logic agree on ids and colors.
const Cell PALETTE[PALETTE_COUNT] = {
    { 0, LIGHTGRAY },
    { 1, { 0, 121, 241, 255 } },
    { 2, { 230, 41, 55, 255 } },
    { 3, { 0, 228, 48, 255 } },
    { 4, { 253, 249, 0, 255 } },
    { 5, { 255, 0, 255, 255 } },
    { 6, { 0, 255, 255, 255 } }
};

Cell paletteAt(int idx) {
    if (idx < 0) idx = 0;
    if (idx >= PALETTE_COUNT) idx = 0;
    return PALETTE[idx];
}
