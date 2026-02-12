#include "game_cmd.h"
#include "game.h"
#include <cstdio>
#include <string>

void printEndMapToStdout() {
    const Cell (*cur)[N] = getCurrentMap();
    for (int i = 0; i < M; ++i) {
        std::string line;
        line.reserve(N);
        for (int j = 0; j < N; ++j) {
            int id = cur[i][j].id;
            char ch = '0' + (id % 10);
            line.push_back(ch);
        }
        std::printf("%s\n", line.c_str());
    }
}

