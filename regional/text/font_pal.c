/* The PAL games' font functions that the other builds do not have. */
#include "common.h"
#include "drawlist.h"
#include "options.h"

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

void *memcpy(void *dst, const void *src, u32 n);

/* The pixels of a glyph of a one bit font, expanded to 4 bits a pixel (0 or 3) into this frame's upload buffer when
   the font is packed. The glyphs come after a 0x100 byte header and unk90 tables of 0x200 bytes. */
u8 *expand_1bit_glyph_for_frame(DrawList *dl, s32 glyph) {
    u8 *src = (u8 *)((s32)dl->font + 0x100 + (dl->unk90 << 9) + glyph * dl->glyphBytes);
    u8 *dst;
    u32 y;
    s32 x;
    s32 width;
    s32 rest;
    u8 *start;
    u32 b;
    u32 left;
    u32 right;

    if (dl->packed == 0 && dl->unk14 == 1) {
        return src;
    }
    dst = dl->glyphBuf[dl->cur] + dl->uploadBytes * dl->count;
    if (dl->packed == 0) {
        memcpy(dst, src, dl->glyphBytes);
        return dst;
    }
    start = dst;
    width = (u32)dl->glyphSize >> 3;
    rest = dl->glyphSize & 7;
    for (y = 0; y < dl->glyphSize; y++) {
        for (x = 0; x < width; x++) {
            b = *src++;
            left = (b & 0x80) >> 7;
            right = (b & 0x40) >> 2;
            left |= left << 1;
            right |= right << 1;
            dst[0] = left | right;
            left = (b & 0x20) >> 5;
            left |= left << 1;
            right = b & 0x10;
            right |= right << 1;
            dst[1] = left | right;
            dst = (u8 *)((s32)dst + 2);   /* match: dst += 2 folds into the next stores */
            left = (b & 8) >> 3;
            left |= left << 1;
            right = (b & 4) << 2;
            right |= (b & 4) << 3;
            dst[0] = left | right;
            left = (b & 2) >> 1;
            b &= 1;
            left |= left << 1;
            right = b << 4;
            b <<= 5;
            right |= b;
            dst[1] = left | right;
            dst += 2;
        }
        if (rest != 0) {
            b = *src++;
            left = (b & 0x80) >> 7;
            right = (b & 0x40) >> 2;
            left |= left << 1;
            right |= right << 1;
            dst[0] = left | right;
            left = (b & 0x20) >> 5;
            left |= left << 1;
            right = b & 0x10;
            right |= right << 1;
            dst[1] = left | right;
            dst += 2;
        }
    }
    return start;
}
#endif
