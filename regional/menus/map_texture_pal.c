// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* PAL FILE 1 ONLY | regional > menus > map_texture_pal.c */
/* How SLES_515.89 loads the picture of the map.

   The PAL disc of File 1 was built from later code than the Japanese one. Its map takes its memory from the screen
   data loader (regional/menus/screen_data_pal.c), as File 2's does, so the function below is File 2's
   (src/menus/inventory_map_and_files/map_init_texture_f2.c) and not the Japanese File 1's
   (initialize_map_texture_three_palettes of src/menus/inventory_map_and_files/files_and_map.c). */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
#include "options.h"
#include "game.h"
#include "gamedecl.h"
#include "map_state.h"
#include "map_view.h"

extern MapState gMapScreen;
extern s32 gMapPictureMemory[];     /* where the map's palettes and lists go (the screen data loader sets it) */
extern u32 gMapColors[];            /* 16 colours */
u8 *append_palette_uploads();
u8 *append_map_psm4_texture_upload_reference();

/* Makes the two lists that send the map's picture and its three palettes to the screen's memory. Returns the first
   free byte.
   PAL File 1 only (File 2 has the same function). */
s32 Map_InitTexture(s32 a, u8 *p, u32 tbp, MapView *m) {
    u32 i;
    u8 *c;
    u8 *q;
    s32 j;
    u32 *src;
    s32 size;
    MapState *st = &gMapScreen;
    u8 *next;

    gMapScreen.nfloors = m->nfloors;
    gMapScreen.unk70 = m->unk34;
    gMapScreen.rooms = (MapRoom *)m->unk38;
    gMapScreen.floors = (MapFloor *)m->unk3C;
    gMapScreen.width = (u16)m->unk40 << 8;
    gMapScreen.height = (u16)m->unk42 << 8;

    switch (gMapScreen.width) {
    case 0x100:
        st->tw = 8;
        break;
    case 0x200:
        st->tw = 9;
        break;
    case 0x300:
        st->tw = 10;
        break;
    case 0x400:
        st->tw = 10;
        break;
    default:
        st->tw = 8;
        break;
    }
    switch (st->height) {
    case 0x100:
        st->th = 8;
        break;
    case 0x200:
        st->th = 9;
        break;
    case 0x300:
        st->th = 10;
        break;
    case 0x400:
        st->th = 10;
        break;
    default:
        st->th = 8;
        break;
    }
    st->pixels = m->unk44;
    st->nclut = 3;
    st->unk44 = 0x80;
    p = (u8 *)gMapPictureMemory[0];
    st->clut = p;
    c = st->clut;

    for (i = 0; i < st->nclut; i++) {
        src = gMapColors;
        for (j = 0; j < 16; j++, src++, c += 4) {
            if (j == 1 && i != 0) {
                if (i == 1) {
                    c[3] = 7;
                    c[0] = 0;
                    c[1] = 0x15;
                    c[2] = 0;
                } else {
                    c[3] = 7;
                    c[0] = 0x15;
                    c[1] = 0;
                    c[2] = 0;
                }
            } else {
                c[3] = (*src & 0xFF000000) >> 24;
                c[2] = (*src & 0xFF0000) >> 16;
                c[1] = (*src & 0xFF00) >> 8;
                c[0] = *src;
            }
        }
    }
    p += st->nclut * 64;
    size = ((st->nclut * 0x90 + 0x11F) + st->unk44 * 0x90) & ~0x3F;
    st->tbp = tbp;
    st->tbp2 = tbp + 0x600;

    for (j = 0; j < 2; j++) {
        next = p;
        st->pkt[j] = p;
        p += size;
        q = next;
        next += 0x40;
        ((u32 *)q)[0] = 0x10000003;
        ((u32 *)q)[1] = 0;
        ((u32 *)q)[2] = 0;
        ((u32 *)q)[3] = 0x51000003;
        ((u64 *)q)[2] = 0x1000000000000002;
        ((u64 *)q)[3] = 0xE;
        ((u64 *)q)[4] = 0x0000008000000068;
        ((u64 *)q)[5] = 0x42;
        ((u64 *)q)[6] = 5;
        ((u64 *)q)[7] = 8;
        st->pktEnd[j] = (u8 *)append_map_psm4_texture_upload_reference(st, (u8 *)append_palette_uploads(st, next));
    }

    st->side = 0;
    st->cursor = st->pktEnd[0];
    st->used = p - m->file;
    st->spriteX = 0;
    st->spriteY = 0;
    st->spriteZ = -2;
    st->palette = 0;
    st->rgba = 0x80808080;
    return ((s32)p + 0x3F) & ~0x3F;
}
