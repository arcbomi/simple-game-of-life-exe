#include "game.h"
#include <cstdlib>
#include <ctime>
#include <string>
#include <algorithm>
#include <vector>
#include <cctype>



Cell mapA[M][N];
Cell mapB[M][N];
bool useA = true;


bool editMode = true;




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


void clear()
{
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            mapA[i][j] = mapB[i][j] = PALETTE[0];
        }
    }
    useA = true;
}



void toggleCell(int x, int y, const Cell &cell)
{
    if (x < 0 || x >= N || y < 0 || y >= M) return;
    Cell (*cur)[N] = useA ? mapA : mapB;
    cur[y][x] = cell;
}



const Cell (*getCurrentMap())[N]
{
    return useA ? mapA : mapB;
}





void calculate(const Cell now[M][N], Cell next[M][N]) {
    auto isAlive = [](const Cell &c) {
        return !isEmpty(c);
    };

    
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




void renewMap() {
    if (useA) {
        calculate(mapA, mapB);
    } else {
        calculate(mapB, mapA);
    }
    useA = !useA;
}



void step() {
    renewMap();
}








void loadMapFromString(const char *s) {
    if (!s) return;
    std::string raw(s);
    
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

    
    auto charToIdx = [](char c)->int {
        if (c >= '0' && c <= '9') return c - '0';
        return 0;
    };

    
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
            
            for (int i = 0; i < M; ++i) {
                for (int j = 0; j < N; ++j) {
                    int idx = charToIdx(raw[j]);
                    if (idx < 0) idx = 0;
                    if (idx >= PALETTE_COUNT) idx = 0;
                    mapA[i][j] = mapB[i][j] = PALETTE[idx];
                }
            }
        } else {
            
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
    editMode = true; 
}
