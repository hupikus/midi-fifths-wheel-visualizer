#include <math.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>

#include "widgets/layout.h"
#include "labels.h"
#include "fonts.h"
#include "colors.h"


#define UI_FONT_SCALE 0.66
#define UI_FONT_OCCUPY_SCALE 0.93
#define FONT_SIZE_DECREASE_STEP 0.945
#define MAX_DECREASE_STEPS 14
void DeviceLabel(const char *str, Rectangle box)
{
    if (str == NULL || *str == '\0') return;

    float dest_width = box.width * UI_FONT_OCCUPY_SCALE;
    float size = fmaxf(box.height * UI_FONT_SCALE, MIN_UI_FONT_SIZE);

    // Get string dimensions
    int index = GetGlyphIndex(note_font, str[0]);
    GlyphInfo glyph = note_font.glyphs[index];
    Vector2 fontDimensions = MeasureTextEx(note_font, str, size, 0);
    fontDimensions.y = note_font.recs[index].height;

    // Decrease size until it fits
    size *= FONT_SIZE_DECREASE_STEP;
    for (int i = 0; i < MAX_DECREASE_STEPS && size > MIN_UI_FONT_SIZE; ++i) {
        size *= FONT_SIZE_DECREASE_STEP;
        fontDimensions.x *= FONT_SIZE_DECREASE_STEP;
        fontDimensions.y *= FONT_SIZE_DECREASE_STEP;

        if (fontDimensions.x < dest_width) break;
    }

    // Then truncate until it fits
    char *str_new = NULL;
    size_t len = strlen(str);
    if (fontDimensions.x > dest_width) {
        if (len < 3) return;
        str_new = strdup(str);

        str_new[len - 1] = '.';
        str_new[len - 2] = '.';
        str_new[len - 3] = '.';

        // Estimate new length assuming the monospace characters
        size_t estimate_len = len * (dest_width / fontDimensions.x);
        if (estimate_len < 3) return;

        while (len > estimate_len && len > 3) {
            // Shift the terminator and the ellipsis 1 symbol left
            len -= 1;
            str_new[len] = '\0';
            str_new[len - 3] = '.';

            Vector2 newFontDimensions = MeasureTextEx(note_font, str_new, size, 0);
            if (newFontDimensions.x < dest_width) break;
        }
        str = str_new;
    }

    Vector2 pos = {
        box.x + (box.width - dest_width) * 0.5f - glyph.offsetX,
        box.y + box.height * 0.5f - fontDimensions.y * 0.5f - glyph.offsetY
    };
    DrawTextEx(ui_font, str, pos, size, 0, NOTE_TEXT_COLOR);

    if (str_new != NULL) {
        free(str_new);
    }
}
