/* FILE 2 ONLY | online > lobby > menus > title_wait_f2.c */
/* NETWK.BIN, File 2: the wait after the title's choice, then the online side's start; and a text field's length. */
#include "common.h"
#include "capcom/types_4.h"
#include "options.h"

typedef struct {
    u8 unk0[8];
    u8 unk8;                        /* 0x8: the screen's step */
    u8 unk9;                        /* 0x9: this routine's step */
    u8 unkA;                        /* 0xA: frames to wait */
} F2StartTask;

extern s32 D_0023C270;
extern u8 D_0068BA70[], D_0035E270[], D_00672AB0[], D_00313879[];
void Effect_ClearWork(void);
void set_session_byte_3243CD(void);
void set_callback_slot_cleanup(s32, void (*)(void));
void load_font_and_start_text_list(s32);
void reset_default_font_state(void);
void load_named_assets_pair(void);
void configure_network_backend_mode_1_11(void);
void func_00553450(void);
void func_00540080(void);
s32 load_lobby_dictionary_into_workspace(void);
void *memset(void *, s32, u32);
void func_005749A0(u8 *);

/* Waits 30 frames, then starts the online side: task, screens, assets, NETAQ (once), buffers and the memory
   area at D_00306590.unk4C + 0x2FF000. */
void func_005940A0(F2StartTask *t) {
    switch (t->unk9) {
    case 0:
        t->unkA = 0x1E;
        t->unk9++;
        break;
    case 1:
        if (--t->unkA == 0) {
            t->unk9 = 0;
            t->unkA = 0;
            set_session_byte_3243CD();
            t->unk8++;
            set_callback_slot_cleanup(4, Effect_ClearWork);
            load_font_and_start_text_list(7);
            reset_default_font_state();
            load_named_assets_pair();
            if (D_0023C270 == 0) {
                configure_network_backend_mode_1_11();
                D_0023C270 = 1;
            }
            func_00553450();
            func_00540080();
            load_lobby_dictionary_into_workspace();
            memset(D_0068BA70, 0, 0xA28);
            memset(D_0035E270, 0, 0x1BEC);
            func_005749A0((u8 *)(D_00306590.unk4C + 0x2FF000));
            D_00313879[0] = 1;
            memset(D_00672AB0, 0, 0x8000);
        }
        break;
    }
}

#ifdef NON_MATCHING   /* REG-ONLY, 38 words: the original sets id before the parameters move and gives it s5, the entry s6 */
typedef struct {
    s32 offset;                     /* 0x0: from the file's start */
    s32 unk4;
} F2PackEntry; /* 8 */

extern char D_005F6C50[];
char *strcpy(char *, const char *);
s32 gfx_decode_image_dispatch(char *, u8 *, s32, s32);
void lz_decompress_halfwords(u8 *, u8 *);
s32 rescache_lookup_current(s32);
void rescache_alloc_load_variantA(s32, u8 *);
void load_single_resource(void);

/* Loads D_005F6C50 into the work memory, unpacks its nine pictures into the resource cache (ids 0x4000 up) and
   gives the first seven handles to a and the last two to b. */
void load_resource_set(s32 *a, s32 *b) {
    char path[0x100];
    u8 *buf;
    s32 h;
    s32 i;
    u8 *out;
    s32 id;
    F2PackEntry *entry;

    buf = (u8 *)D_00306590.unk4C;
    out = buf + 0x100000;
    i = D_00306590.scenario;            /* the scenario, put back if the file is missing */
    D_00306590.scenario = 0xFFFF;
    strcpy(path, D_005F6C50);
    entry = (F2PackEntry *)(buf + 8);
    if (gfx_decode_image_dispatch(path, buf, 0x10001, 0) == 0) {
        D_00306590.scenario = i;
        return;
    }
    id = 0x4000;
    for (i = 0; i < 7; i++, id++) {
        lz_decompress_halfwords(buf + (entry++)->offset, out);
        h = rescache_lookup_current(id);
        if (h != 0) {
            *a++ = h;
        } else {
            rescache_alloc_load_variantA(id, out);
            *a++ = rescache_lookup_current(id);
        }
    }
    for (; i < 9; id++, i++) {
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
