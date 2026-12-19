#include <stdbool.h>
#include <stddef.h>
#include <memory.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include <raylib.h>

#include "widget.h"
#include "labels.h"
#include "widgets/layout.h"
#include "colors.h"

bool selected = false;
bool pressed = true;

bool expanded = true;

Rectangle btn;

void MidiSelector_Layout(int width, int height)
{
    btn = (Rectangle){
        UI_MARGIN,
        UI_MARGIN,
        width * SIDE_BUTTON_WIDTH,
        height * SIDE_BUTTON_HEIGHT
    };
}

void MidiSelector_Draw(void)
{
    Color col = UI_PANEL_COLOR;
    if (selected) {
        col = UI_PANEL_SELECTED_COLOR;
        if (pressed) {
            col = UI_PANEL_PRESSED_COLOR;
        }
    }
    DrawRectangleRec(btn, col);
    DrawRectangleLinesEx(btn, 1, UI_PANEL_OUTLINE_COLOR);

    DeviceLabel(0, "Default MIDI Device", btn);
}

void MidiSelector_Input(struct mouseState *mouse)
{
    selected = false;
    pressed = false;

    if (mouse->x <= btn.x) { return; }
    if (mouse->x >= btn.x + btn.width) { return; }
    if (mouse->y <= btn.y) { return; }
    if (mouse->y >= btn.y + btn.height) { return; }

    selected = true;
    pressed = mouse->left.down;

    if (mouse->left.pressed) {
        // Clicked
        expanded = !expanded;
    }
}
