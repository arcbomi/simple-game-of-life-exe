#include "editor.h"
#include "ui/ui.h"





void handleEditing() {
    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
        Vector2 mousePos = GetMousePosition();
        int x = (int)mousePos.x / 8;
        int y = (int)mousePos.y / 8;
        Cell sel = getSelectedState();
        
        toggleCell(x, y, sel); 
    }

    
    if (IsKeyPressed(KEY_ENTER)) {
        editMode = false;
    }
}




