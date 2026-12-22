#include <math.h>
#include <raylib.h>

#include "widget.h"
#include "shaders.h"

#include "colors.h"
#include "widgets/layout.h"

#include "keys.h"

#define OPTIMIZE_TIME NOTE_FADE_TIME * 3.0
float optimize_timer = 0.0;

void DrawNoteGlow(circleTransform t, Color color)
{
    DrawCircleGlow(t.position, t.radius, t.radius * NOTE_GLOW_SCALE, color);
}

Vector2 GetNotePosition(circleTransform t, int order)
{
    double angle = (-M_PI * 0.5) + (M_PI * 2.0) * (order / (float)OCTAVE);
    return (Vector2){
        t.position.x + cos(angle) * t.radius,
        t.position.y + sin(angle) * t.radius,
    };
}

void Notes(circleTransform t)
{
    ClearNotePolygon();
    bool pressed[OCTAVE];
    for (int i = 0; i < OCTAVE; ++i) {
        int note = GetFifthsWheelNote(i);
        pressed[note] = IsNotePressed(note);
        if (pressed[note]) {
            AddToNotePolygon(i);
        }
    }

    double time = GetTime();

    NotePolygon(t);

    for (int i = 0; i < OCTAVE; ++i) {
        int note = GetFifthsWheelNote(i);

        circleTransform noteCircle;

        noteCircle.position = GetNotePosition(t, i);
        noteCircle.radius = t.radius * NOTE_RADIUS_SCALE;

        Color col = NOTE_DULL_COLOR;
        DrawCircleSector(noteCircle.position, noteCircle.radius, 0, 360, 100, col);

        int pick = GetLaterPressedKey(note);
        if (pick != -1) {
            col = GetKeyColor(pick);

            if (!pressed[note]) {
                float fade = 1.0 - ((time - GetKeyToggleTime(pick)) / NOTE_FADE_TIME);
                if (fade >= 0.0) {
                    col.a = (fade * 255.0);
                } else {
                    col.a = 0;
                }
            }
            
            if (col.a != 0) {
                DrawNoteGlow(noteCircle, col);
                DrawCircleSector(noteCircle.position, noteCircle.radius, 0, 360, 100, col);
            }
        } else {
            DrawCircleSectorLines(noteCircle.position, noteCircle.radius, 0, 360, 100, NOTE_OUTLINE_COLOR);
        }

        NoteText(noteCircle, note);
    }

    optimize_timer += GetFrameTime();
    if (optimize_timer >= OPTIMIZE_TIME) {
        FilterReleasedKeys(NOTE_FADE_TIME);
        optimize_timer = 0.0;
    }

}

