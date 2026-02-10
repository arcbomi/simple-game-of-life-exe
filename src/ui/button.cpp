#include "ui/button.h"
#include <raylib.h>
#include "game.h"
#include "ui/status.h"
#include <vector>
#include "state.h"

// Button area (pixels)
static const int BTN_W = 100;
static const int BTN_H = 28;
static const int BTN_PADDING = 10;
// Show dominant overlay state (moved up so functions can reference it)
static bool showDominant = false;
static Cell dominantCell;
// Small helpers to avoid repetition: compute button rectangle for a given row
static Rectangle buttonRect(int row) {
    int winW = GetScreenWidth();
    int bx = winW - BTN_W - BTN_PADDING;
    int by = BTN_PADDING + row * (BTN_H + 8);
    Rectangle r;
    r.x = (float)bx;
    r.y = (float)by;
    r.width = (float)BTN_W;
    r.height = (float)BTN_H;
    return r;
}

static bool buttonClicked(const Rectangle &r) {
    Vector2 m = GetMousePosition();
    return (m.x >= r.x && m.x <= r.x + r.width && m.y >= r.y && m.y <= r.y + r.height && IsMouseButtonPressed(MOUSE_LEFT_BUTTON));
}

static void drawButton(const Rectangle &r, const char *label, Color bg) {
    DrawRectangle((int)r.x, (int)r.y, (int)r.width, (int)r.height, bg);
    int fontSize = 14;
    int tw = MeasureText(label, fontSize);
    DrawText(label, (int)(r.x + (r.width - tw) / 2), (int)(r.y + (r.height - fontSize) / 2), fontSize, RAYWHITE);
}

void handleToggleButton() {
    Rectangle r = buttonRect(0);
    if (buttonClicked(r)) {
        // Toggle run/edit state. Always hide the dominant overlay when toggling.
        editMode = !editMode;
        showDominant = false;
    }
}

void drawToggleButton() {
    Rectangle r = buttonRect(0);
    Color bg = editMode ? DARKGREEN : DARKGRAY;
    drawButton(r, editMode ? "Run" : "Edit", bg);
}

void handleRestartButton() {
    Rectangle r = buttonRect(1);
    if (buttonClicked(r)) {
        // Clear map and status
        clear();
        initStatus();
        // Enter edit mode and clear any dominant/winner overlay
        editMode = true;
        showDominant = false;
    }
}

void drawRestartButton() {
    Rectangle r = buttonRect(1);
    drawButton(r, "Restart", DARKGRAY);
}

// Finish button implementation

static int findPaletteIndexForId(int id) {
    for (int k = 0; k < PALETTE_COUNT; ++k) {
        if (PALETTE[k].id == id) return k;
    }
    return 0;
}

void handleFinishButton() {
    Rectangle r = buttonRect(2);
    if (!buttonClicked(r)) return;
    // Pause the simulation and compute/show the dominant color
    editMode = true;
    computeAndShowDominant();
}

void drawFinishButton() {
    Rectangle r = buttonRect(2);
    drawButton(r, "Finish", DARKGRAY);

    if (!showDominant) return;

    // Draw a centered swatch and label showing the dominant color
    int winW = GetScreenWidth();
    int winH = GetScreenHeight();
    int sw = 64;
    int sx = (winW - sw) / 2;
    int sy = (winH - sw) / 2;
    DrawRectangle(sx, sy, sw, sw, dominantCell.col);
    DrawRectangleLines(sx, sy, sw, sw, BLACK);

    const char *label = TextFormat("Dominant id: %d", dominantCell.id);
    int fontSize = 20;
    int tw = MeasureText(label, fontSize);
    DrawText(label, (winW - tw) / 2, sy + sw + 8, fontSize, BLACK);
}

void computeAndShowDominant() {
    // compute dominant palette index (ignore id==0)
    std::vector<int> counts(PALETTE_COUNT, 0);
    const Cell (*cur)[N] = getCurrentMap();
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            int id = cur[i][j].id;
            if (id == 0) continue;
            int idx = findPaletteIndexForId(id);
            if (idx >= 0 && idx < PALETTE_COUNT) counts[idx]++;
        }
    }

    int best = 0;
    int bestv = -1;
    for (int k = 1; k < PALETTE_COUNT; ++k) {
        if (counts[k] > bestv) { bestv = counts[k]; best = k; }
    }
    dominantCell = PALETTE[best];
    showDominant = true;
}

// Erase button removed — keep palette API (palette_setSelectedIndex) if needed
