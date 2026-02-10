#include "ui/palette.h"
#include <raylib.h>
#include "state.h"

// Palette layout (top-left)
static const int PALETTE_X = 10;
// Move palette a bit lower to avoid overlapping the status overlay
static const int PALETTE_Y = 64;
static const int PALETTE_CELL = 20;
static const int PALETTE_SPACING = 6;

// Selected palette index (internal)
static int selectedColor = 1;

void palette_handleInput() {
    Vector2 mousePos = GetMousePosition();
    for (int i = 0; i < PALETTE_COUNT; ++i) {
        int cx = PALETTE_X + i * (PALETTE_CELL + PALETTE_SPACING);
        int cy = PALETTE_Y;
        bool inside = (mousePos.x >= cx && mousePos.x <= cx + PALETTE_CELL && mousePos.y >= cy && mousePos.y <= cy + PALETTE_CELL);
        if (inside && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            selectedColor = i; // pick color id
        }
    }
}

void palette_draw() {
    for (int i = 0; i < PALETTE_COUNT; ++i) {
        int cx = PALETTE_X + i * (PALETTE_CELL + PALETTE_SPACING);
        int cy = PALETTE_Y;
        Color col = PALETTE[i].col;
        DrawRectangle(cx, cy, PALETTE_CELL, PALETTE_CELL, col);
        if (selectedColor == i) {
            DrawRectangleLines(cx - 1, cy - 1, PALETTE_CELL + 2, PALETTE_CELL + 2, BLACK);
        } else {
            DrawRectangleLines(cx, cy, PALETTE_CELL, PALETTE_CELL, LIGHTGRAY);
        }
    }
}

Cell palette_getSelectedState() {
    return PALETTE[selectedColor];
}

void palette_setSelectedIndex(int idx) {
    if (idx < 0) idx = 0;
    if (idx >= PALETTE_COUNT) idx = PALETTE_COUNT - 1;
    selectedColor = idx;
}

int palette_getSelectedIndex() {
    return selectedColor;
}
