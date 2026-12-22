#include <string.h>
#include <raylib.h>

#include "keys.h"

bool keys_pressed[MIDI_RANGE] = {0};
double keys_last_toggled[MIDI_RANGE] = {0};

unsigned int pressed_count = 0;

bool IsMidiKeyPressed(int key)
{
    if (key < 0 || key >= MIDI_RANGE) return false;
    return keys_pressed[key];
}

bool IsNotePressed(int note)
{
    if (note < 0 || note >= OCTAVE) return false;
    for (int key = note; key < MIDI_RANGE; key += OCTAVE) {
        if (IsMidiKeyPressed(key)) {
            return true;
        }
    }
    return false;
}

double GetKeyToggleTime(int key)
{
    if (key < 0 || key >= MIDI_RANGE) return -1.0;
    return keys_last_toggled[key];
}

// Returns later pressed (or released) key or -1. Prefers pressed keys.
int GetLaterPressedKey(int note)
{
    double max = 0.0;
    int max_key = -1;
    bool has_pressed_keys = false;

    if (note < 0 || note >= OCTAVE) return -1;
    for (int key = note; key < MIDI_RANGE; key += OCTAVE) {
        bool pressed = IsMidiKeyPressed(key);
        double time = GetKeyToggleTime(key);

        if ((pressed == has_pressed_keys && time > max) || (pressed && !has_pressed_keys)) {
            max = time;
            max_key = key;
        }
        has_pressed_keys |= pressed;
    }
    return max_key;
}

// Reset keys whose release time is above the given treshold
void FilterReleasedKeys(double fade_time)
{
    double due_time = GetTime() + fade_time;

    for (int key = 0; key < MIDI_RANGE; ++key) {
        if (!IsMidiKeyPressed(key) && GetKeyToggleTime(key) >= due_time) {
            keys_last_toggled[key] = 0.0;
        }
    }
}

void ResetReleasedKeys()
{
    memset(keys_last_toggled, 0, sizeof(keys_last_toggled));
}

void PressKey(int key)
{
    if (key < 0 || key >= MIDI_RANGE) return;
    keys_pressed[key] = true;
    keys_last_toggled[key] = GetTime();
    pressed_count += 1;
}

void ReleaseKey(int key)
{
    if (key < 0 || key >= MIDI_RANGE) return;
    keys_pressed[key] = false;
    keys_last_toggled[key] = GetTime();
    pressed_count -= 1;
}

const char *notes[OCTAVE] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
const char *GetNoteName(int note)
{
    if (note < 0 || note >= OCTAVE) return "Cb";
    return notes[note];
}

const int fifths_wheel[OCTAVE] = {F, C, G, D, A, E, B, Gb, Db, Ab, Eb, Bb};
int GetFifthsWheelNote(int order)
{
    if (order < 0 || order >= OCTAVE) return -1;
    return fifths_wheel[order];
}
