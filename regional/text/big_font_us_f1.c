/* US File 1's big font: font file 7, kept in a block of system memory of its own. The other builds do not have it. */
#include "common.h"
#include "options.h"

#define BIG_FONT 7
#define BIG_FONT_BYTES 0x280000
#define BIG_FONT_GLYPHS 0x600

extern s32 gBigFontMemory;      /* the handle of the block, or 0 */
extern char *D_00216C20[];      /* the font files */

s32 flPS2GetSystemMemoryHandle(u32 size, s32 mode);
u8 *flPS2GetSystemBuffAdrs(s32 handle);
s32 flPS2ReleaseSystemMemory(s32 handle);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
void set_up_main_list_in_own_memory(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp);

/* Gives the big font's memory back. */
void release_big_font(void) {
    if (gBigFontMemory != 0) {
        flPS2ReleaseSystemMemory(gBigFontMemory);
        gBigFontMemory = 0;
        gOptions.fontLoaded = 0;
    }
}

/* Reads the big font into its own memory and makes it the font. */
void load_big_font(void) {
    u8 *buf;

    if (gBigFontMemory == 0) {
        gBigFontMemory = flPS2GetSystemMemoryHandle(BIG_FONT_BYTES, 1);
        if (gBigFontMemory == 0) {
            return;
        }
    }
    buf = flPS2GetSystemBuffAdrs(gBigFontMemory);
    if (buf == NULL) {
        release_big_font();
        return;
    }
    gfx_decode_image_dispatch(D_00216C20[BIG_FONT], buf, 1, 0);
    gOptions.fontLoaded = 1;
    set_up_main_list_in_own_memory(BIG_FONT, buf, BIG_FONT_GLYPHS, gOptions.fontTbp);
}
