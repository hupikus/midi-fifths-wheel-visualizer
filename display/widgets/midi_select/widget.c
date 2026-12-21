#include <stdbool.h>
#include <stddef.h>
#include <memory.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>

#include <raylib.h>

#include "widget.h"
#include "labels.h"
#include "widgets/layout.h"
#include "colors.h"
#include "options.h"

bool selected = false;
bool pressed = true;

bool expanded = false;

size_t list_item_selected = 0;

Rectangle btn;
Rectangle list;
Rectangle list_entry;

void MidiSelector_Layout(int width, int height)
{
    btn = (Rectangle){
        UI_MARGIN,
        UI_MARGIN,
        width * SIDE_BUTTON_WIDTH,
        height * SIDE_BUTTON_HEIGHT
    };

    list = (Rectangle){
        btn.x,
        btn.y + btn.height,
        WIDTH / 2,
        btn.height * (GetMidiListSize() > 0 ? GetMidiListSize() : 1)
    };

    list_entry = (Rectangle){
        list.x,
        list.y - 1,
        list.width,
        btn.height
    };
}

void MidiSelector_Draw(void)
{
    // Top leftmost button
    Color col = UI_PANEL_COLOR;
    if (selected || expanded) {
        col = UI_PANEL_SELECTED_COLOR;
        if (pressed) {
            col = UI_PANEL_PRESSED_COLOR;
        }
    }
    DrawRectangleRec(btn, col);
    if (UI_GetFailStatus(MIDI_SELECTION)) {
        DrawRectangleRec(btn, UI_PANEL_ERROR_HIGHLIGHT_COLOR);
    }
    DrawRectangleLinesEx(btn, 1, UI_PANEL_OUTLINE_COLOR);

    size_t len = GetMidiListSize();
    size_t selection = MIDI_SELECTION;
    if (selection >= len) {
        selection = 0;
    }

    const char *label = "No Devices";
    if (len > 0) {
        label = GetDeviceName(selection);
    }
    DeviceLabel(label, btn);

    // Full devices list, if expanded
    if (expanded) {

        size_t iter_len = len;
        if (iter_len == 0) iter_len = 1;

        Rectangle list_item = list_entry;
        for (size_t i = 1; i <= iter_len; ++i) {

            col = UI_PANEL_COLOR;
            if (list_item_selected == i) {
                col = UI_PANEL_SELECTED_COLOR;
                if (pressed) {
                    col = UI_PANEL_PRESSED_COLOR;
                }
            }

            DrawRectangleRec(list_item, col);
            if (UI_GetFailStatus(i - 1)) {
                DrawRectangleRec(list_item, UI_PANEL_ERROR_HIGHLIGHT_COLOR);
            // Highlight selected if selection is not fallback
            } else if (selection == i && selection == MIDI_SELECTION) {
                DrawRectangleRec(list_item, UI_PANEL_SELECTED_HIGHLIGHT_COLOR);
            }

            DrawRectangleLinesEx(list_item, 1, UI_PANEL_OUTLINE_COLOR);

            if (i == 1 && len == 0) {
                DeviceLabel("No Devices", list_item);
            } else {
                DeviceLabel(GetDeviceName(i - 1), list_item);
            }

            list_item.y += list_item.height - 1;
        }
    }
}

void BTN_Input(struct mouseState *mouse)
{
    selected = false;
    pressed = false;

    if (mouse->x <= btn.x) { return; }
    if (mouse->x >= btn.x + btn.width) { return; }
    if (mouse->y <= btn.y) { return; }
    if (mouse->y >= btn.y + btn.height) { return; }

    selected = true;

    if (mouse->left.pressed) {
        // Clicked
        expanded = !expanded;
    }
}

void ListItem_Input(struct mouseState *mouse)
{
    if (!expanded) return;

    size_t len = GetMidiListSize();
    if (len == 0) len = 1;
    
    Rectangle list_item = list_entry;

    for (size_t i = 1; i <= len; ++i) {
        list_item_selected = i;

        if (mouse->x <= list_item.x) { list_item_selected = 0; }
        if (mouse->x >= list_item.x + list_item.width) { list_item_selected = 0; }
        if (mouse->y <= list_item.y) { list_item_selected = 0; }
        if (mouse->y >= list_item.y + list_item.height) { list_item_selected = 0; }

        if (list_item_selected == i) {
            if (mouse->left.pressed) {

                // MIDI device selected
                if (GetMidiListSize() > 0) {
                    MIDI_SELECTION = i - 1;
                }
                expanded = false;
            }

            break;
        }

        list_item.y += list_item.height - 1;
    }
}

void MidiSelector_Input(struct mouseState *mouse)
{
    pressed = mouse->left.down;
    BTN_Input(mouse);
    ListItem_Input(mouse);
}
