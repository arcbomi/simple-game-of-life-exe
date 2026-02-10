#include "ui/status.h"

#include "ui/palette.h"
#include "state.h"

static int generation = 0;

// initStatus(): reset generation counter to zero. Call once when starting
// a new simulation or when resetting.
void initStatus() {
    generation = 0;
}

// incrementGeneration(): advance the internal generation counter by one.
// Called every time the simulation steps forward.
void incrementGeneration() {
    generation++;
}

int getGeneration() {
    return generation;
}

// renderStatus(): draw status overlays (currently only generation count) at
// a fixed position. Keep this rendering lightweight so it can be called
// every frame.
void renderStatus() {
    DrawText(TextFormat("Generation: %d", generation), 10, 10, 20, BLACK);
    // Also show current tool (brush vs eraser) and a small color swatch
    int sel = palette_getSelectedIndex();
    const char *toolLabel = (sel == 0) ? "Tool: Eraser" : "Tool: Brush";
    int tx = 10;
    int ty = 10 + 24; // below generation text
    DrawText(toolLabel, tx, ty, 14, BLACK);
    // If brush, draw a small color box to the right of the label
    if (sel != 0) {
        int sw = 14;
        int sx = tx + MeasureText(toolLabel, 14) + 8;
        int sy = ty;
        DrawRectangle(sx, sy, sw, sw, PALETTE[sel].col);
        DrawRectangleLines(sx, sy, sw, sw, BLACK);
    }
}