/* FILE 2 ONLY | online > lobby > menus > netwk_textures_f2.c */
/* NETWK.BIN, File 2: loads the online screens' pictures from netwk.tex. start_net_screens (network_settings/
   network_screens_f2.c) calls it. Not matching yet. */
#include "common.h"
#include "options.h"

#define NETWK_TEXTURE_FIRST_ID 0x4000   /* the pictures are the rescache entries from here on */
#define NETWK_TEXTURE_COUNT 9           /* how many pictures the file holds */
#define NETWK_TEXTURES_FOR_A 7          /* the first 7 go to the caller's first list, the rest to its second */
#define NETWK_TEXTURE_OFFSET 1048576    /* a picture is unpacked 1 MiB into the work memory */
#define NETWK_TEXTURE_FLAGS 0x10001     /* what the image loader gets: the flags of a file read into the buffer */

/* 38 words differ, registers only: the original sets id before the parameters move and gives it s5, the entry s6. */
#ifdef NON_MATCHING
typedef struct {
    s32 offset;                     /* 0x0: from the file's start */
    s32 unk4;                       /* 0x4: probably the picture's size */
} F2PackEntry; /* 8 */

extern char D_005F6C50[];
char *strcpy(char *, const char *);
s32 gfx_decode_image_dispatch(char *, u8 *, s32, s32);
void lz_decompress_halfwords(u8 *, u8 *);
s32 rescache_lookup_current(s32);
void rescache_alloc_load_variantA(s32, u8 *);
void load_single_resource(void);

/* Loads netwk.tex (D_005F6C50) into the work memory, unpacks its nine pictures into the resource cache (ids from
   0x4000 on) and gives the first seven handles to a and the last two to b. A picture already in the cache is reused.
   While the file loads the scenario is set to 0xFFFF; it is put back if the file is missing. Ends by loading the
   single picture load_single_resource names.
   File 2 only. */
void NetScreens_LoadTextures(s32 *a, s32 *b) {
    char path[256];
    u8 *buf;
    s32 h;
    s32 i;
    u8 *out;
    s32 id;
    F2PackEntry *entry;

    buf = (u8 *)gOptions.workMemory;
    out = buf + NETWK_TEXTURE_OFFSET;
    i = gOptions.scenario;            /* the scenario, put back if the file is missing */
    gOptions.scenario = 0xFFFF;
    strcpy(path, D_005F6C50);
    entry = (F2PackEntry *)(buf + 8);
    if (gfx_decode_image_dispatch(path, buf, NETWK_TEXTURE_FLAGS, 0) == 0) {
        gOptions.scenario = i;
        return;
    }
    id = NETWK_TEXTURE_FIRST_ID;
    for (i = 0; i < NETWK_TEXTURES_FOR_A; i++, id++) {
        lz_decompress_halfwords(buf + (entry++)->offset, out);
        h = rescache_lookup_current(id);
        if (h != 0) {
            *a++ = h;
        } else {
            rescache_alloc_load_variantA(id, out);
            *a++ = rescache_lookup_current(id);
        }
    }
    for (; i < NETWK_TEXTURE_COUNT; id++, i++) {
        lz_decompress_halfwords(buf + (entry++)->offset, out);
        h = rescache_lookup_current(id);
        if (h != 0) {
            *b++ = h;
        } else {
            rescache_alloc_load_variantA(id, out);
            *b++ = rescache_lookup_current(id);
        }
    }
    load_single_resource();
}
#endif
