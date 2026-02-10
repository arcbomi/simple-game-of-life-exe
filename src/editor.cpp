#include "editor.h"
#include "ui/ui.h"

// handleEditing(): process user input when in edit mode.
// - left mouse down: paint cells with the currently selected color (from UI)
// - (ENTER key) switch out of edit mode into simulation mode
// This function intentionally does not render UI; rendering is handled by the UI module.
void handleEditing() {
    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
        Vector2 mousePos = GetMousePosition();
        int x = (int)mousePos.x / 8;
        int y = (int)mousePos.y / 8;
        Cell sel = getSelectedState();
        // Only draw with left mouse button. Right-click no longer erases.
        toggleCell(x, y, sel); // Draw selected cell while dragging
    }

    // Toggle edit mode with ENTER key
    if (IsKeyPressed(KEY_ENTER)) {
        editMode = false;
    }
}

// Editor module only implements editing input. UI (buttons/palette/status)
// has been moved to `ui.*` to keep responsibilities separated.
