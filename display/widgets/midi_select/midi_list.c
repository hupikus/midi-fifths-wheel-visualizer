#include <stdbool.h>
#include <stddef.h>
#include <memory.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include <raylib.h>

#include "widgets/midi_select/widget.h"

size_t midiListSize = 0;
size_t GetMidiListSize() { return midiListSize; }

typedef struct {
	const char *name;
	unsigned int port;
} midiDevice;

typedef struct midiListItem {
    midiDevice item;
    bool enabled;
    struct midiListItem *next;
} midiListItem;

midiListItem midiList = {0};

// Insert a new device with given name and port.
// Disable all other devices occupying the same port.
void UI_SetMidiDevice(const char *dev_name, size_t dev_port)
{
    if (dev_name == NULL) return;
    midiListItem *dev = &midiList;

    while (1) {
        if (dev->item.port == dev_port) {
            if (dev->item.name != NULL && strcmp(dev->item.name, dev_name) == 0) {
                dev->enabled = true;
                midiListSize += 1;
                return;
            } else {
                assert(midiListSize >= 0);
                midiListSize -= 1;
                dev->enabled = false;
            }
        }

        if (dev->next != NULL) {
            dev = dev->next;
        } else { break; }

    }

    assert(dev != NULL);

    midiListItem *new_dev = malloc(sizeof(midiListItem));
    new_dev->item = (midiDevice){strdup(dev_name), dev_port};
    new_dev->next = NULL;
    new_dev->enabled = true;

    dev->next = new_dev;
    midiListSize += 1;
}

// Remove all disabled devices from UI
void UI_OptimizeMidiList()
{
    midiListItem *dev = &midiList;

    while (dev->next != NULL) {
        midiListItem *next = dev->next;
        if (!next->enabled) {
            dev->next = next->next;
            free(next);
        } else {
            dev = next;
        }
    }
}

void UI_ClearMidiList()
{
    midiListSize = 0;
    midiListItem *dev = midiList.next;

    while (dev != NULL) {
        midiListItem *next = dev->next;
        free(dev);
        dev = next;
    }

    midiList = (midiListItem){0};
}

// Get next valid device in the list or return NULL.
midiListItem *getNextDevice(midiListItem *dev)
{
    while (dev->next != NULL && !dev->next->enabled) {
        dev = dev->next;
    }
    if (dev->next == NULL) return NULL;
    return dev->next;
}

// Get valid device's name at given id, ignoring disabled devices
// If id is out of bounds, return NULL
const char *GetDeviceName(size_t id)
{
    midiListItem *dev = &midiList;
    if (!dev->enabled) {
        dev = getNextDevice(dev);
        if (dev == NULL) return NULL;
    }

    while (id > 0) {
        dev = getNextDevice(dev);
        if (dev == NULL) return NULL;
        id -= 1;
    }

    return dev->item.name;
}
