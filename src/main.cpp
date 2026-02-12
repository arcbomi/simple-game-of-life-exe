#include <stdio.h>
#include <iostream>
#include <string>
#include <string>
#include <fstream>
#include <sstream>
#include <io.h>
#include <algorithm>
#include <thread>
#include <vector> // Include missing vector header
#include <raylib.h> // Add raylib include statement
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
#include <vector>

// Define the application font instance (extern declared in include/font.h)
Font appFont;

int main(int argc, char** argv) {
    // main(): program entry. Sets up the window and enters the main loop.
    // Loop order (per-frame):
    //  1) handleUI()   - process clicks on UI widgets (palette, buttons)
    //  2) if editMode: handleEditing() - process painting input
    //     else: step() and incrementGeneration() - advance simulation
    //  3) BeginDrawing/ClearBackground
    //  4) renderGame()  - draw cells
    //  5) drawUI()      - overlay UI and status
    //  6) EndDrawing()

    // Initialize game state
    clear(); // Start with a clean grid

    // Parse any command-line options (e.g. --map "...", --start, --end N, --no-gui)
    parseCommandLineArgs(argc, argv);

    // honor --start: begin simulation immediately instead of edit mode
    if (cli_shouldStart()) {
        editMode = false;
    }

    initStatus(); // Initialize generation counter

    // If requested, run headless (no GUI): simulate until --end generations
    if (cli_shouldNoGui()) {
        // In no-GUI mode editing isn't supported; force simulation mode
        editMode = false;

        int endN = cli_getEndGenerations();
        // If no --end was provided, run indefinitely; it's recommended to use --end with --no-gui
        while (endN == 0 || getGeneration() < endN) {
            step();
            incrementGeneration();
        }

        if (cli_shouldReturnEndMap()) {
            printEndMapToStdout();
        }

        return 0;
    }

    // Initialize rendering (GUI mode)
    InitWindow(N * 8, M * 8, "Game of Life");
    SetTargetFPS(60);

    // Initialize internationalization (loads UI font and translations)
    i18n_init();

    // Main game loop
    while (!WindowShouldClose()) {
        // Handle UI input (buttons, status)
        handleUI();

        if (editMode) {
            // In edit mode we accept painting input from the user.
            handleEditing();
        } else {
            // In simulation mode we advance the world and update status.
                step();
                incrementGeneration(); // Increment generation counter
                // If --end N was supplied, stop after N generations
                int endN = cli_getEndGenerations();
                if (endN > 0 && getGeneration() >= endN) {
                    // Pause the simulation instead of exiting so the user can inspect.
                    editMode = true;
                    // compute and show dominant color centered on screen
                    computeAndShowDominant();
                }
        }

        // Render: drawing/will be double-buffered by raylib internally.
        BeginDrawing();
        ClearBackground(RAYWHITE);
        renderGame();
        drawUI(); // draw UI overlays (button + status)
        EndDrawing();
    }

    // Close the window
    // Optionally print the final map to stdout if requested
    if (cli_shouldReturnEndMap()) {
        printEndMapToStdout();
    }
    CloseWindow();

    return 0;
}