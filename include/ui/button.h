#pragma once

// Toggle button handling (mode switch)
void handleToggleButton();
void drawToggleButton();

// Restart button: resets the world to an empty grid and resets status
void handleRestartButton();
void drawRestartButton();
// Finish button: compute the dominant color on the map and show it centered
void handleFinishButton();
void drawFinishButton();
// Help button: open a YouTube help/search page
void handleHelpButton();
void drawHelpButton();
// Compute dominant color for current map and display it centered
void computeAndShowDominant();
// (Erase button removed — use palette index 0 to erase)
