#ifndef COLORS_H
#define COLORS_H
#include <raylib.h>
#include "keys.h"

#define BACKGROUND (Color){ 24, 24, 27, 255 }
#define CIRCLE_COLOR (Color){200, 200, 200, 100}

#define NOTE_TEXT_COLOR (Color){225, 225, 225, 255}
#define NOTE_OUTLINE_COLOR (Color){175, 175, 175, 255}
#define NOTE_DULL_COLOR (Color){40, 40, 40, 255}

#define UI_PANEL_COLOR (Color){40, 40, 40, 255}
#define UI_PANEL_SELECTED_COLOR (Color){60, 60, 60, 255}
#define UI_PANEL_PRESSED_COLOR (Color){90, 90, 90, 255}
#define UI_PANEL_OUTLINE_COLOR (Color){200, 200, 200, 255}

#define UI_PANEL_SELECTED_HIGHLIGHT_COLOR (Color){156, 156, 156, 70}
#define UI_PANEL_ERROR_HIGHLIGHT_COLOR (Color){236, 41, 15, 87}

#define UI_TEXT_COLOR (Color){225, 225, 225, 255}

extern Color startColor;
extern Color endColor;

extern Color octaveColors[OCTAVE_COUNT];

void UpdateColors();
Color GetKeyColor(int key);

#endif // COLORS_H
