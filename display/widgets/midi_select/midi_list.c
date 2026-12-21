#include <stdbool.h>
#include <stddef.h>
#include <memory.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include <raylib.h>

#include "widgets/midi_select/widget.h"

// Valid device count
size_t midiListSize = 0;
size_t GetMidiListSize() { return midiListSize; }

typedef struct {
	const char *name;
	size_t port;
} midiDevice;

typedef struct midiListItem {
    midiDevice item;
    bool enabled;
    struct midiListItem *next;
} midiListItem;

midiListItem midiList = {0};

// Get next valid device in the list or return NULL.
midiListItem *getNextDevice(midiListItem *dev)
{
    while (dev->next != NULL && !dev->next->enabled) {
        dev = dev->next;
    }
    if (dev->next == NULL) return NULL;
    return dev->next;
}

// Initialize a new device
bool initDevice(midiListItem * dev, const char *dev_name, size_t dev_port)
{
    const char *name = strdup(dev_name);
    if (name == NULL) return false;

    dev->item = (midiDevice){name, dev_port};

    dev->next = NULL;
    dev->enabled = true;
    midiListSize += 1;
    return true;
}

// Free device from memory
void listItemFree(midiListItem *dev, bool head)
{
    if (dev == NULL) return;
    if (dev->item.name != NULL) {
        free(dev->item.name);
    }
    if (!head) {
        free(dev);
    } else {
        *dev = (midiListItem){0};
    }
}

// Insert a new device with given name and port.
// Disable all other devices occupying the same port.
void UI_SetMidiDevice(const char *dev_name, size_t dev_port)
{
    if (dev_name == NULL) return;
    midiListItem *dev = &midiList;
    bool first = true;
    // Whether the device was already created / enabled
    // Walks the rest of the list to disable devices on the same port
    bool created = false;

    while (1) {
        if (dev->item.port == dev_port) {
            if (dev->item.name != NULL && strcmp(dev->item.name, dev_name) == 0) {
                if (!created && !dev->enabled) {
                    dev->enabled = true;
                    midiListSize += 1;
                    created = true;
                }
            } else {
                // Populating the head
                if (!created && first) {
                    midiListItem *next = dev->next;
                    created = initDevice(dev, dev_name, dev_port);
                    dev->next = next;
                }

                // Or disabling the port match
                if (dev->enabled) {
                    assert(midiListSize > 0);
                    midiListSize -= 1;
                    dev->enabled = false;
                }
            }
        }

        if (dev->next != NULL) {
            dev = dev->next;
        } else { break; }

        first = false;
    }

    // Device already created
    if (created) return;

    assert(dev != NULL);

    midiListItem *new_dev = malloc(sizeof(midiListItem));
    if (new_dev == NULL) return;

    initDevice(new_dev, dev_name, dev_port);

    dev->next = new_dev;
}

// Remove all disabled devices from list
void UI_OptimizeMidiList()
{
    midiListItem *dev = &midiList;

    while (dev->next != NULL) {
        midiListItem *next = dev->next;
        if (!next->enabled) {
            dev->next = next->next;

            listItemFree(next, false);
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
        listItemFree(dev, false);
        dev = next;
    }

    listItemFree(&midiList, true);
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
