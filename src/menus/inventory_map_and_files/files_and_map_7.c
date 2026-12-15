// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* BOTH GAMES | menus > inventory map and files > files_and_map_7.c */
/* GAME.BIN: the files screen's icon upload (both games). The pixel address function sits above its caller as a
   static, as in the original unit, so the caller keeps its argument registers across the call. */

#include "common.h"

/* The files screen state (D_00720AA0): the icon texture's stride and pixels and the packet cursor. */
typedef struct {
    u8 pad0[0x9C];
    s32 stride; /* 0x9C */
    u8 padA0[4];
    u8 *pixels; /* 0xA4 */
    u8 padA8[0xC0 - 0xA8];
    u32 *cursor; /* 0xC0 */
    u8 padC4[0xD0 - 0xC4];
    s32 ready; /* 0xD0 */
} FileWin;

extern s32 D_00720B44[];
extern u8 D_003065D5[];
extern FileWin D_00720AA0;
u32 *build_file_icon_packet(FileWin *w, u32 *p, u32 src, s32 clutIndex);

/* The pixel row y of the file icon's picture. */
static u8 *address_file_icon_pixels_by_texture_stride(FileWin *w, s32 y) {
    return w->pixels + w->stride * y;
}

/* Appends the packets that upload file icon row y and draw it, and marks the icon ready. */
void append_file_icon_sprite(s32 y) {
    FileWin *w = &D_00720AA0;

    if (D_00720B44[0] != 0 && D_003065D5[0] == 1) {
        u32 *p = w->cursor;

        w->cursor = build_file_icon_packet(w, p, (u32)address_file_icon_pixels_by_texture_stride(w, y), y);
        w->ready = 1;
    }
}
