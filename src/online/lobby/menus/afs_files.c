/* BOTH GAMES | online > lobby > menus > afs_files.c */
/* NETWK.BIN: a call of clr_eft_work and the loading of one texture.
   Stream_Server is from Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/afs_files.c. */
#include "common.h"

extern char D_005F80F0[];
extern u8 *D_003065DC[];

char *strcpy(char *, const char *);
void clr_eft_work(void);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber);
s32 rescache_lookup_current(s32 id);
void rescache_alloc_load_variantA(s32 id, u8 *work);

/* Runs clr_eft_work. The name is Monster Hunter 2's, whose Stream_Server has the same code for its sound streams. */
// src: MH2 0x00194820
void Stream_Server(void) {
    clr_eft_work();
}

/* Loads the picture named at D_005F80F0 as texture 0x4100, unless that one is already there. */
void load_single_resource(void) {
    char path[0x100];
    u8 *buf;

    strcpy(path, D_005F80F0);
    buf = D_003065DC[0];
    if (gfx_decode_image_dispatch(path, buf, 0x10001, 0) != 0 && rescache_lookup_current(0x4100) == 0) {
        rescache_alloc_load_variantA(0x4100, buf);
    }
}
