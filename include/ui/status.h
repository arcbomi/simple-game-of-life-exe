#pragma once

#include <raylib.h>

// Initialize the generation counter
void initStatus();

// Increment the generation counter
void incrementGeneration();

// Render the current generation count
void renderStatus();

// Return the current generation counter (for CLI-driven stop conditions)
int getGeneration();