#include <math.h>
#include <raylib.h>

#include "widget.h"
#include "shaders.h"

#include "colors.h"
#include "widgets/layout.h"

#include "keys.h"

#define OPTIMIZE_TIME 1.3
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

// Get 0..1 fade value of released note
float GetKeyFade(double time, int key)
{
    float fade = 1.0 - ((time - GetKeyToggleTime(key)) / NOTE_FADE_TIME);
    if (fade <= 0.0) fade = 0.0;
    if (fade >= 1.0) fade = 1.0;
    return fade;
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

            // Fade only released notes
            if (!pressed[note]) {
                float fade = GetKeyFade(time, pick);
                col.a = (fade * 255.0);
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

