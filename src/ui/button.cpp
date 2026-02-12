#include "ui/button.h"
#include <raylib.h>
#include "game.h"
#include "ui/status.h"
#include "config.h"
#include "i18n.h"
#include "font.h"
#include <vector>
#include <string>
#include "state.h"

// Button area (pixels)
// Button sizing (pixels) — increased for better touch/click targets
static const int BTN_W = 140;
static const int BTN_H = 36;
static const int BTN_PADDING = 12;
// Vertical spacing between buttons
static const int BTN_SPACING = 12;
// Show dominant overlay state (moved up so functions can reference it)
static bool showDominant = false;
static Cell dominantCell;
// Default help URL used when none provided in .conf
static const char *DEFAULT_HELP_URL = "https://www.youtube.com/results?search_query=game+of+life+tutorial";
// Small helpers to avoid repetition: compute button rectangle for a given row
static Rectangle buttonRect(int row) {
    int winW = GetScreenWidth();
    int bx = winW - BTN_W - BTN_PADDING;
    int by = BTN_PADDING + row * (BTN_H + BTN_SPACING);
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
    // Larger font to match bigger buttons
    int fontSize = 18;
    Vector2 size = MeasureTextEx(appFont, label, (float)fontSize, 0);
    int tw = (int)size.x;
    Vector2 pos;
    pos.x = r.x + (r.width - tw) / 2;
    pos.y = r.y + (r.height - fontSize) / 2;
    DrawTextEx(appFont, label, pos, (float)fontSize, 0, RAYWHITE);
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
    std::string label = editMode ? i18n_get("run") : i18n_get("edit");
    drawButton(r, label.c_str(), bg);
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
    std::string label = i18n_get("restart");
    drawButton(r, label.c_str(), DARKGRAY);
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
    std::string btnLabel = i18n_get("finish");
    drawButton(r, btnLabel.c_str(), DARKGRAY);

    if (!showDominant) return;

    // Draw a centered swatch and label showing the dominant color
    int winW = GetScreenWidth();
    int winH = GetScreenHeight();
    int sw = 64;
    int sx = (winW - sw) / 2;
    int sy = (winH - sw) / 2;
    DrawRectangle(sx, sy, sw, sw, dominantCell.col);
    DrawRectangleLines(sx, sy, sw, sw, BLACK);

    std::string fmt = i18n_get("dominant");
    const char *domLabel = TextFormat(fmt.c_str(), dominantCell.id);
    int fontSize = 20;
    Vector2 dsize = MeasureTextEx(appFont, domLabel, (float)fontSize, 0);
    int tw = (int)dsize.x;
    Vector2 dpos;
    dpos.x = (winW - tw) / 2;
    dpos.y = sy + sw + 8;
    DrawTextEx(appFont, domLabel, dpos, (float)fontSize, 0, BLACK);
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

// Help button: open YouTube search/tutorial when clicked
void handleHelpButton() {
    Rectangle r = buttonRect(3);
    if (!buttonClicked(r)) return;
    // Try to open the URL in the default browser. Prefer URL from .conf (key: help_url).
    std::string fromConf = getConfig(".conf", "help_url");
    const char *u = fromConf.empty() ? DEFAULT_HELP_URL : fromConf.c_str();
    OpenURL(u);
}

void drawHelpButton() {
    Rectangle r = buttonRect(3);
    std::string label = i18n_get("help");
    drawButton(r, label.c_str(), DARKGRAY);
}

// Erase button removed — keep palette API (palette_setSelectedIndex) if needed
