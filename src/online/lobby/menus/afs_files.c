/* BOTH GAMES | online > lobby > menus > afs_files.c */
/* NETWK.BIN: the effect-work clearing callback of the connect task and the loading of one texture.
   The code of clear_effect_work_callback is the same as Monster Hunter 2's function of that name (mh2-decomp, CC0):
   src/main/afs_files.c; here the function only clears the effect work, so it is named for that. */
#include "common.h"

extern u8 *gOptionsWorkMemory[];

char *strcpy(char *, const char *);
void clear_frame_callbacks(void);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber);
s32 rescache_lookup_current(s32 id);
void rescache_alloc_load_variantA(s32 id, u8 *work);

char D_005F80F0[32] = {"\144\141\164\141\134\162\157\155\134\156\145\164\167\153\134\163\157\146\164\153"
                       "\145\171\056\164\155\062"};

/* Clears the effect work area; the connect task registers it as its cleanup callback.
   File 1 only. */
// src: MH2 0x00194820 (clear_effect_work_callback)
void clear_effect_work_callback(void) {
    clear_frame_callbacks();
}

/* Loads the picture named at D_005F80F0 as texture 0x4100, unless that one is already there.
   Both games. */
void load_single_resource(void) {
    char path[0x100];
    u8 *buf;

    strcpy(path, D_005F80F0);
    buf = gOptionsWorkMemory[0];
    if (gfx_decode_image_dispatch(path, buf, 0x10001, 0) != 0 && rescache_lookup_current(0x4100) == 0) {
        rescache_alloc_load_variantA(0x4100, buf);
    }
}
