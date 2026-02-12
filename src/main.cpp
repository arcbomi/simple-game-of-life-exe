#include <stdio.h>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <io.h>
#include <algorithm>
#include <thread>
#include <vector>
#include <raylib.h>
#include "game.h"
#include "renderer.h"
#include "editor.h"
#include "ui/ui.h"
#include "ui/status.h"
#include "ui/button.h"
#include "cli.h"
#include "game_cmd.h"
#include "font.h"
#include "i18n.h"

Font appFont;

int main(int argc, char** argv) {
    clear();
    parseCommandLineArgs(argc, argv);
    if (cli_shouldStart()) {
        editMode = false;
    }
    initStatus();
    if (cli_shouldNoGui()) {
        editMode = false;
        int endN = cli_getEndGenerations();
        while (endN == 0 || getGeneration() < endN) {
            step();
            incrementGeneration();
        }
        if (cli_shouldReturnEndMap()) {
            printEndMapToStdout();
        }
        return 0;
    }
    InitWindow(N * 8, M * 8, "Game of Life");
    SetTargetFPS(60);
    i18n_init();
    while (!WindowShouldClose()) {
        handleUI();
        if (editMode) {
            handleEditing();
        } else {
            step();
            incrementGeneration();
            int endN = cli_getEndGenerations();
            if (endN > 0 && getGeneration() >= endN) {
                editMode = true;
                computeAndShowDominant();
            }
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);
        renderGame();
        drawUI();
        EndDrawing();
    }
    if (cli_shouldReturnEndMap()) {
        printEndMapToStdout();
    }
    CloseWindow();
    return 0;
}
