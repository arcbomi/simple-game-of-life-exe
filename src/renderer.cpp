#include "renderer.h"
#include "game.h"

// renderGame(): draw the visible cells for the current generation. This
// function should only perform drawing calls (no BeginDrawing/EndDrawing)
// so the caller (main loop) can manage frame begin/end and background.
void renderGame() {
    const Cell (*currentMap)[N] = getCurrentMap();
    for (int y = 0; y < M; ++y) {
        for (int x = 0; x < N; ++x) {
            const Cell &c = currentMap[y][x];
            if (isEmpty(c)) continue;
            DrawRectangle(x * 8, y * 8, 8, 8, c.col);
        }
    }
}

void renderCell(int x, int y, const Cell &cell) {
    if (isEmpty(cell)) return;
    DrawRectangle(x * 8, y * 8, 8, 8, cell.col);
}