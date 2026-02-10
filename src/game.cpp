#include "game.h"
#include <cstdlib>
#include <ctime>
#include <string>
#include <algorithm>
#include <vector>
#include <cctype>

// Two buffers for double-buffered simulation: mapA and mapB. Use
// the Cell wrapper (id + Color). id==0 means empty.
Cell mapA[M][N];
Cell mapB[M][N];
bool useA = true;
// editMode: when true user input is applied to the grid; when false the
// simulation advances automatically each step.
bool editMode = true;

// Use the shared palette from state.cpp (declared in state.h)

// randomize(): fill both buffers with a random state from SIM_PALETTE.
void randomize()
{
    std::srand((unsigned)std::time(nullptr));
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            int idx = std::rand() % PALETTE_COUNT;
            mapA[i][j] = mapB[i][j] = PALETTE[idx];
        }
    }
    useA = true;
}

// clear(): set all cells in both buffers to empty.
void clear()
{
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            mapA[i][j] = mapB[i][j] = PALETTE[0];
        }
    }
    useA = true;
}

// toggleCell(x,y,cell): set the cell at (x,y) in the *current* buffer to
// the given cell (id+color). Bounds-checked. Used by the editor to paint cells.
void toggleCell(int x, int y, const Cell &cell)
{
    if (x < 0 || x >= N || y < 0 || y >= M) return;
    Cell (*cur)[N] = useA ? mapA : mapB;
    cur[y][x] = cell;
}

// getCurrentMap(): return a pointer to the current grid buffer for read-only
// access by renderers or other modules.
const Cell (*getCurrentMap())[N]
{
    return useA ? mapA : mapB;
}

// calculate(now,next): compute the next generation from 'now' and store the
// result into 'next' using Conway's Game of Life rules applied to binary
// occupancy (any non-empty cell counts as alive). For births choose the
// majority neighbor palette entry.
void calculate(const Cell now[M][N], Cell next[M][N]) {
    auto isAlive = [](const Cell &c) {
        return !isEmpty(c);
    };

    // helper: find palette index for a cell by id (returns 0 if not found)
    auto findPaletteIndex = [](const Cell &c)->int {
        for (int k = 0; k < PALETTE_COUNT; ++k) {
            if (PALETTE[k].id == c.id) return k;
        }
        return 0;
    };

    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            int count = 0;
            int colorCounts[PALETTE_COUNT] = {0};
            for (int di = -1; di <= 1; ++di) {
                for (int dj = -1; dj <= 1; ++dj) {
                    if (di == 0 && dj == 0) continue;
                    int ni = i + di;
                    int nj = j + dj;
                    if (ni >= 0 && ni < M && nj >= 0 && nj < N) {
                                    if (isAlive(now[ni][nj])) {
                                        count++;
                                        int idx = findPaletteIndex(now[ni][nj]);
                                        if (idx >= 0 && idx < PALETTE_COUNT) colorCounts[idx]++;
                                    }
                    }
                }
            }

            if (count == 3) {
                // choose most frequent neighbor palette entry as birth color
                int best = 0; int bestv = -1;
                for (int k = 1; k < PALETTE_COUNT; ++k) {
                    if (colorCounts[k] > bestv) { bestv = colorCounts[k]; best = k; }
                }
                next[i][j] = PALETTE[best];
            } else if (count == 2) {
                next[i][j] = now[i][j];
            } else {
                next[i][j] = PALETTE[0];
            }
        }
    }
}

// renewMap(): compute the next generation into the inactive buffer, then
// flip the active buffer by toggling useA. After calling renewMap, the
// previously inactive buffer becomes the current buffer.
void renewMap() {
    if (useA) {
        calculate(mapA, mapB);
    } else {
        calculate(mapB, mapA);
    }
    useA = !useA;
}

// step(): advance the simulation by one generation. It's a thin wrapper
// around renewMap to keep a simple public API.
void step() {
    renewMap();
}

// loadMapFromString: parses a compact textual map and writes it into both
// buffers. Rules:
// - If the string contains ';' we'll treat it as semicolon-separated rows.
// - If the length equals M*N we fill row-major.
// - If the length equals N we treat it as a single row and replicate it.
// - Characters '0'..'9' map to palette indices. Out-of-range indices clamp
//   to 0. Any other character is ignored (treated as 0).
void loadMapFromString(const char *s) {
    if (!s) return;
    std::string raw(s);
    // strip spaces
    raw.erase(std::remove_if(raw.begin(), raw.end(), [](unsigned char c){ return std::isspace(c); }), raw.end());

    std::vector<std::string> rows;
    if (raw.find(';') != std::string::npos) {
        size_t start = 0;
        while (start < raw.size()) {
            size_t pos = raw.find(';', start);
            if (pos == std::string::npos) pos = raw.size();
            rows.push_back(raw.substr(start, pos - start));
            start = pos + 1;
        }
    }

    // helper to map a character to palette index
    auto charToIdx = [](char c)->int {
        if (c >= '0' && c <= '9') return c - '0';
        return 0;
    };

    // prepare an empty grid (default = PALETTE[0])
    for (int i = 0; i < M; ++i) for (int j = 0; j < N; ++j) mapA[i][j] = mapB[i][j] = PALETTE[0];

    if (!rows.empty()) {
        for (int r = 0; r < (int)rows.size() && r < M; ++r) {
            const std::string &row = rows[r];
            for (int c = 0; c < (int)row.size() && c < N; ++c) {
                int idx = charToIdx(row[c]);
                if (idx < 0) idx = 0;
                if (idx >= PALETTE_COUNT) idx = 0;
                mapA[r][c] = mapB[r][c] = PALETTE[idx];
            }
        }
    } else {
        // no semicolons; treat as linear or single-row
        if ((int)raw.size() == M * N) {
            for (int i = 0; i < M; ++i) {
                for (int j = 0; j < N; ++j) {
                    int pos = i * N + j;
                    int idx = charToIdx(raw[pos]);
                    if (idx < 0) idx = 0;
                    if (idx >= PALETTE_COUNT) idx = 0;
                    mapA[i][j] = mapB[i][j] = PALETTE[idx];
                }
            }
        } else if ((int)raw.size() == N) {
            // single row, replicate downwards
            for (int i = 0; i < M; ++i) {
                for (int j = 0; j < N; ++j) {
                    int idx = charToIdx(raw[j]);
                    if (idx < 0) idx = 0;
                    if (idx >= PALETTE_COUNT) idx = 0;
                    mapA[i][j] = mapB[i][j] = PALETTE[idx];
                }
            }
        } else {
            // fallback: fill top-left with as many characters as provided
            int max = std::min((int)raw.size(), M * N);
            for (int p = 0; p < max; ++p) {
                int i = p / N;
                int j = p % N;
                int idx = charToIdx(raw[p]);
                if (idx < 0) idx = 0;
                if (idx >= PALETTE_COUNT) idx = 0;
                mapA[i][j] = mapB[i][j] = PALETTE[idx];
            }
        }
    }

    useA = true;
    editMode = true; // switch to edit mode so user can tweak if desired
}