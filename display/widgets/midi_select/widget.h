#ifndef UI_MIDI_SELECT_H
#define UI_MIDI_SELECT_H
#include "widgets/widgets.h"
#include <stdint.h>

#define LIST_OPTIMIZE_PERIOD 12

void MidiSelector_Layout(int width, int height);
void MidiSelector_Draw(void);
void MidiSelector_Input(struct mouseState *mouse);

void UI_SetMidiDevice(const char *dev_name, size_t dev_port);
void UI_SetMaxPort(size_t port);
void UI_OptimizeMidiList(void);
void UI_ClearMidiList(void);

size_t GetMidiListSize(void);
const char *GetDeviceName(size_t id);

#endif // UI_MIDI_SELECT_H
