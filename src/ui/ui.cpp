#include "ui/ui.h"
#include "ui/button.h"
#include "ui/palette.h"
#include "ui/status.h"
#include <raylib.h>
#include "state.h"

void handleUI() {
    handleToggleButton();
    handleRestartButton();
    handleFinishButton();
    handleHelpButton();
    palette_handleInput();
}

void drawUI() {
    drawToggleButton();
    drawRestartButton();
    drawFinishButton();
    drawHelpButton();
    palette_draw();
    renderStatus();
}

Cell getSelectedState() {
    return palette_getSelectedState();
}
