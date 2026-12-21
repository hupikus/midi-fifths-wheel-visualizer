#include <stdlib.h>
#include <unistd.h>
#include <assert.h>

#include <rtmidi/rtmidi_c.h>
#include "midi/midi.h"

#include "options.h"
#include "keys.h"

#include "widgets/midi_select/widget.h"

RtMidiInPtr midi_in = NULL;
size_t port = 0;
unsigned int optimize_count = 0;

bool running = true;
bool connected = false;

#define MIDI_OFF 0
#define MIDI_ON 64

#define MIDI_NOTE_OFF 0x80
#define MIDI_NOTE_ON 0x90


#include <stdio.h>
void MidiCallback(double timestamp,
                   const unsigned char *msg,
                   size_t msg_size,
                   void *user_data)
{
    if (msg_size < 1) return;

    unsigned char status = msg[0] & 0xF0;
    unsigned char channel = msg[0] & 0x0F;

    if (msg_size < 3) return;

    if (status == MIDI_NOTE_ON)
    {
        //assert(msg[2] > 0);
        PressKey(msg[1]);
        //printf("Note pressed\n");
    } else if (status == MIDI_NOTE_OFF) {
        //assert(msg[2] == 0);
        ReleaseKey(msg[1]);
        //printf("Note released\n");
    }
}

void disconnect()
{
    if (midi_in == NULL || !connected) return;

    rtmidi_in_cancel_callback(midi_in);
    rtmidi_close_port(midi_in);
    connected = false;
}

void midi_error(const char *msg)
{
    fprintf(stderr, "%s.\n", msg);

    return;

    //fprintf(stderr, "ok=%d msg=%p\n", midi_in->ok, (void *)midi_in->msg);
    if (midi_in == NULL || midi_in->msg == NULL) {
        fprintf(stderr, "Unknown.\n");
    } else {
        fprintf(stderr, "%s\n", midi_in->msg);
    }
}

void error_usleep()
{
    usleep(ERROR_RECONNECT_TIME * 1000);
}

void *InitMidi(void *arg)
{
    midi_in = rtmidi_in_create_default();

    if (midi_in == NULL || !midi_in->ok || midi_in->ptr == NULL)
    {
        midi_error("Failed to initialize RtMidi client");
        if (midi_in) rtmidi_in_free(midi_in);
        midi_in = NULL;
        return NULL;
    }

    enum RtMidiApi api = rtmidi_in_get_current_api(midi_in);

    fprintf(stderr, "RtMidi version: %s\n", rtmidi_get_version());
    fprintf(stderr, "RtMidi API: %s\n", rtmidi_api_name(api));

    while (running) {
        size_t count = rtmidi_get_port_count(midi_in);

        if (!midi_in->ok) {
            midi_error("RtMidi failed to report device count");
            UI_SetFailStatus(port, true);

            midi_in->ok = true;
            error_usleep();
            continue;
        }

        // Selected device, fallback to the first available
        size_t selection = MIDI_SELECTION;
        if (selection >= count) {
            selection = 0;
        }


        if (connected && port >= count)
        {
            disconnect();
        }

        // Go through all available devices
        for (size_t dev_port = 0; dev_port < count; ++dev_port)
        {
            int buflen = 256;
            char buffer[buflen];
            buffer[0] = '\0';

            rtmidi_get_port_name(midi_in, dev_port, &buffer[0], &buflen);
            if (!buffer[0] || !midi_in->ok) {
                midi_error("Failed to get device name");
                UI_SetFailStatus(dev_port, true);

                midi_in->ok = true;
                continue;
            }

            UI_SetMidiDevice(&buffer[0], dev_port);
            // Continue if either not connected or connected on a different port
            if (dev_port == selection && (!connected || port != dev_port)) {
                
                if (connected) {
                    disconnect();
                }

                printf("Connecting to device %s on port %zu\n", &buffer[0], dev_port);
                rtmidi_open_port(midi_in, dev_port, "Keyboard");

                if (!midi_in->ok) {
                    midi_error("Failed to connect to device");
                    UI_SetFailStatus(dev_port, true);

                    midi_in->ok = true;
                    break;
                }
                rtmidi_in_set_callback(midi_in, MidiCallback, NULL);

                port = dev_port;
                connected = true;
                UI_SetFailStatus(port, false);
            }
        }

        // Device outside the scanned range should disappear from the UI
        if (count > 0) {
            UI_SetMaxPort(count - 1);
        }

        if (++optimize_count >= LIST_OPTIMIZE_PERIOD) {
            optimize_count = 0;
            UI_OptimizeMidiList();
        }

        usleep(RECONNECT_TIME * 1000);
    }

    disconnect();

    rtmidi_in_free(midi_in);
    midi_in = NULL;
    return NULL;
}

void TerminateMidi()
{
    running = false;
}
