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
	char *name;
	size_t port;
} midiDevice;

typedef struct midiListItem {
    midiDevice item;
    bool enabled;
    bool failed;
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

// Get first valid device in the list or return NULL.
midiListItem *getFirstDevice()
{
    midiListItem *dev = &midiList;
    if (!dev->enabled) {
        dev = getNextDevice(dev);
        if (dev == NULL) return NULL;
    }
    return dev;
}

void setEnabled(midiListItem *dev, bool enabled)
{
    if (dev == NULL) return;
    if (enabled == dev->enabled) return;

    if (enabled) {
        dev->enabled = true;
        dev->failed = false;
        midiListSize += 1;
    } else {
        dev->enabled = false;
        assert(midiListSize > 0);
        midiListSize -= 1;
    }
}

// Initialize a new device on ZERO ALLOCATED memory or a valid object.
bool initDevice(midiListItem * dev, const char *dev_name, size_t dev_port)
{
    setEnabled(dev, false);

    // Free the old name
    if (dev->item.name != NULL) {
        free(dev->item.name);
        dev->item.name = NULL;
    }

    char *name = strdup(dev_name);
    if (name == NULL) return false;

    dev->item = (midiDevice){name, dev_port};
    dev->next = NULL;
    dev->failed = false;

    setEnabled(dev, true);
    return true;
}

// Free device from memory
void listItemFree(midiListItem *dev, bool head)
{
    if (dev == NULL) return;
    setEnabled(dev, false);
    if (dev->item.name != NULL) {
        free(dev->item.name);
        dev->item.name = NULL;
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
    // Whether the device was already created / enabled
    // Walks the rest of the list to disable devices on the same port
    bool created = false;

    while (1) {
        if (dev->item.port == dev_port) {
            if (dev->item.name != NULL && strcmp(dev->item.name, dev_name) == 0) {
                if (!created) {
                    setEnabled(dev, true);
                    created = true;
                } else {
                    // A duplicate
                    setEnabled(dev, false);
                }
            } else {
                // Populating the head if it's disabled
                if (!created && !dev->enabled) {
                    midiListItem *next = dev->next;

                    created = initDevice(dev, dev_name, dev_port);
                    dev->next = next;
                    if (!created) {
                        setEnabled(dev, false);
                    }
                }
                // Or disabling the port match
                else {
                    setEnabled(dev, false);
                }
            }
        }

        if (dev->next != NULL) {
            dev = dev->next;
        } else { break; }
    }

    // Device already created
    if (created) return;

    assert(dev != NULL);

    midiListItem *new_dev = calloc(1, sizeof(midiListItem));
    if (new_dev == NULL) return;

    if (!initDevice(new_dev, dev_name, dev_port)) {
        listItemFree(new_dev, false);
        return;
    }

    dev->next = new_dev;
}

// Disable all enabled devices with that port.
void UI_SetMaxPort(size_t port)
{
    midiListItem *dev = getFirstDevice();

    while (dev != NULL) {
        if (dev->item.port > port) {
            setEnabled(dev, false);
        }

        dev = getNextDevice(dev);
    }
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
    midiListItem *dev = midiList.next;

    while (dev != NULL) {
        midiListItem *next = dev->next;
        listItemFree(dev, false);
        dev = next;
    }

    listItemFree(&midiList, true);
    midiListSize = 0;
}


// Get valid device's name at given port.
// Returns the first match.
// If not found, returns NULL.
const char *GetDeviceName(size_t port)
{
    midiListItem *dev = getFirstDevice();

    while (dev != NULL) {
        if (dev->item.port == port) {
            return dev->item.name;
        }
        dev = getNextDevice(dev);
    }
    return NULL;
}

// Gets failed flag of the first valid device at given port.
// If not found, returns false.
bool UI_GetFailStatus(size_t port)
{
    midiListItem *dev = getFirstDevice();

    while (dev != NULL) {
        if (dev->item.port == port) {
            return dev->failed;
        }
        dev = getNextDevice(dev);
    }
    return false;
}

// Sets failed flag of all valid device at given port, if found.
void UI_SetFailStatus(size_t port, bool status)
{
    midiListItem *dev = getFirstDevice();

    while (dev != NULL) {
        if (dev->item.port == port) {
            dev->failed = status;
        }
        dev = getNextDevice(dev);
    }
}
