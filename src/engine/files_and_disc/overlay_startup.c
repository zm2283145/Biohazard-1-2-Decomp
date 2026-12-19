// cc: mwcps2-3.0b52-030722 -O4,p -str readonly
/* BOTH GAMES | engine > files and disc > overlay_startup.c */
/* The Metrowerks overlay runtime's start-up of a loaded overlay image. */
#include "common.h"

/* The header of an overlay image (MWo3). */
typedef struct {
    u8 unk0[0x14];
    u32 bssSize;        /* 0x14 */
    void *ctorStart;    /* 0x18: the static initialisers */
    void *ctorEnd;      /* 0x1C */
} MWo3Header;

void FlushCache(s32 mode);
void *memset(void *p, s32 c, u32 n);
void __initialize_cpp_rts(void *start, void *end, s32 unused0, s32 unused1);

/* Clears the bss after the `size` bytes of an overlay image and runs its static initialisers.
   Both games. */
void MWo3_Init(void *image, s32 size) {
    u8 *p;
    MWo3Header *h;
    u32 bss;

    h = image;
    p = image;
    bss = h->bssSize;
    FlushCache(2);
    if (bss != 0) {
        p += size;
        memset(p, 0, bss);
    }
    __initialize_cpp_rts(h->ctorStart, h->ctorEnd, 0, 0);
}
