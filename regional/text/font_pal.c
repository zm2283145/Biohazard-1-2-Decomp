/* The PAL games' font functions that the other builds do not have. */
#include "common.h"
#include "drawlist.h"
#include "options.h"

#ifdef VERSION_F1_PAL
/* Sets both the width and height of the characters on the current text draw list. */
void set_font_square_size(s32 size) {
    gTextDrawList->size = size;
    gTextDrawList->height = size;
}
#endif

/* Sets the width of the characters and their height, on the list that text goes to now. */
void set_font_width_and_height(s32 width, s32 height) {
    gTextDrawList->size = width;
    gTextDrawList->height = height;
}

#ifdef VERSION_F2_PAL
void release_vram_block(u32 addr);
extern u16 gFontVramBlock;

/* Gives back the font's texture block and empties the main list. */
void release_font_texture(void) {
    release_vram_block(gFontVramBlock);
    gFontVramBlock = 0;
    gDrawList.cur = 0;
    gDrawList.count = 0;
    gDrawList.start = gDrawList.ptr = gDrawList.buf[0];
}

u32 utf82unicode(char **text);
s32 lookup_font_codepoint(DrawList *dl, u32 c);
s32 is_glyph_in_range(DrawList *dl, u32 glyph);

/* Tells how the font shows the first character of text (UTF-8 text, or with isPointer the address of a pointer to
   it): 0 for the end of the text, a line break or no font, -1 when the font lacks it, else 1 or 2 for the two widths. */
s32 get_character_width_class(char **text, s32 isPointer) {
    DrawList *dl;
    char *string;
    u32 c;
    s32 glyph;

    if (gOptions.fontReady == 0 && gOptions.unk2A == 0) {
        return 0;
    }
    dl = &gDrawList;
    if (isPointer == 0) {
        string = (char *)text;
        if (string == NULL) {
            return 0;
        }
        c = utf82unicode(&string);
    } else {
        if (text == NULL) {
            return 0;
        }
        c = utf82unicode(text);
    }
    if (c == 0) {
        return 0;
    }
    if (c == '\n') {
        return 0;
    }
    glyph = lookup_font_codepoint(dl, c);
    if ((u32)glyph >= dl->glyphs) {
        return -1;
    }
    if (is_glyph_in_range(dl, glyph) == 1) {
        return 1;
    }
    return 2;
}

/* Decodes the UTF-8 character at text into *code. Returns its length in bytes (1 to 3), or -1 when it is not valid. */
s32 decode_utf8_character(u8 *text, s32 *code) {
    s32 second;
    s32 third;

    *code = *text;
    if (*code < 0x80) {
        return 1;
    }
    if (*code >= 0xC0 && *code < 0xE0) {
        second = text[1];
        if (second == 0) {
            return -1;
        }
        if (second < 0x80 || second > 0xBF) {
            return -1;
        }
        *code = (*code & 0x1F) << 6 | (second & 0x3F);
        return 2;
    }
    if (*code >= 0xE0 && *code < 0xF0) {
        second = text[1];
        if (second == 0) {
            return -1;
        }
        text = (u8 *)((s32)text + 2);   /* match: text += 2 folds the 2 into the load below */
        if (second < 0x80 || second > 0xBF) {
            return -1;
        }
        third = *text;
        if (third == 0) {
            return -1;
        }
        if (third < 0x80 || third > 0xBF) {
            return -1;
        }
        *code = (*code & 0xF) << 12 | (second & 0x3F) << 6 | (third & 0x3F);
        return 3;
    }
    *code = -1;
    return -1;
}

#endif
