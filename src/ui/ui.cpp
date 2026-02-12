#include "ui/ui.h"
#include "ui/button.h"
#include "ui/palette.h"
#include "ui/status.h"
#include <raylib.h>
#include "state.h"

// handleUI(): public UI input processing. Should be called once per frame
// before editor/simulation input so UI receives mouse clicks first. It
// delegates to smaller modules (button, palette).
void handleUI() {
    handleToggleButton();
    handleRestartButton();
    handleFinishButton();
    handleHelpButton();
    palette_handleInput();
}

// drawUI(): public UI rendering. Delegates to submodules and draws status.
void drawUI() {
    drawToggleButton();
    drawRestartButton();
    drawFinishButton();
    drawHelpButton();
    palette_draw();
    renderStatus();
}

// Public accessor forwarded to palette module
Cell getSelectedState() {
    return palette_getSelectedState();
}
