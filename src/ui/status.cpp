#include "ui/status.h"

#include "ui/palette.h"
#include "state.h"

#include "font.h"

static int generation = 0;

void initStatus() {
    generation = 0;
}
#include "font.h"

void incrementGeneration() {
    generation++;
}

int getGeneration() {
    return generation;
}
void renderStatus() {
    const char *genLabel = TextFormat("Generation: %d", generation);
    Vector2 gpos; gpos.x = 10; gpos.y = 10;
    DrawTextEx(appFont, genLabel, gpos, 20, 0, BLACK);
    int sel = palette_getSelectedIndex();
    const char *toolLabel = (sel == 0) ? "Tool: Eraser" : "Tool: Brush";
    int tx = 10;
    int ty = 10 + 24;
    Vector2 tpos; tpos.x = (float)tx; tpos.y = (float)ty;
    DrawTextEx(appFont, toolLabel, tpos, 14, 0, BLACK);
    if (sel != 0) {
        int sw = 14;
        Vector2 tsize = MeasureTextEx(appFont, toolLabel, 14, 0);
        int sx = tx + (int)tsize.x + 8;
        int sy = ty;
        DrawRectangle(sx, sy, sw, sw, PALETTE[sel].col);
        DrawRectangleLines(sx, sy, sw, sw, BLACK);
    }
}
