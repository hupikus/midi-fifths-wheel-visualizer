#include <stddef.h>

#include "fonts.h"

Font default_font;
Font note_font;
Font ui_font;

void InitFonts()
{
    default_font = LoadFont("assets/Spicy Sauce.ttf");
    GenerateNoteFont(32.0);
    GenerateUIFont(96.0);
}

void GenerateNoteFont(float size)
{
    note_font = LoadFontEx("assets/Spicy Sauce.ttf", size, NULL, 0);
}

void GenerateUIFont(float size)
{
    ui_font = LoadFontEx("assets/Giphurs-Black.ttf", size, NULL, 0);
}
