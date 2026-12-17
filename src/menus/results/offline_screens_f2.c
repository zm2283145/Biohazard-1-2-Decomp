/* FILE 2 ONLY | menus > results > offline_screens_f2.c */
/* SINGLE.BIN, File 2 only: loading the pictures of the offline mode's screens and running the screen asked for. */
#include "partner_ai_file2.h"

extern u8 *D_0024B518;
void draw_single_stats_page_f2(void);
void draw_single_results_screen_f2(void);
void draw_results_note(void);

typedef struct {
    s32 off;
    s32 size;
} PackPair;

extern s32 D_003137FC[];
char D_007F2650[] = "data\\rom\\scene\\pit_tex\\result.tex";
char *strcpy(char *d, const char *s);
s32 gfx_decode_image_dispatch(char *name, void *buf, s32 flags, s32 unused);
void lz_decompress_halfwords(void *src, void *dst);
void rescache_alloc_load_variantA(s32 id, void *data);
s32 rescache_lookup_current(s32 id);
void set_current_asset_registry_key(s32 id);
void func_006BA8C0(void);
void func_006AB4E0(s32 a);
extern s32 D_00313814[];
extern s32 D_0031381C[];
char D_007F2680[] = "data\\rom\\scene\\item_msg\\evelist.dat";
char D_007F26B0[] = "data\\rom\\scene\\item_msg\\newfact.dat";
void func_001DAC80(void);
s32 func_006BA8B0(void);
void func_0034F0B0(s32 a);

/* The offline mode's work at D_0024B518, as far as init_single_work_and_textures sets it up. */
typedef struct {
    u8 unk0[0x4C];
    s32 unk4C;              /* 0x4C: a buffer */
    u8 unk50[0x90 - 0x50];
    s32 unk90;
    u8 unk94[0xB4 - 0x94];
    s32 unkB4;              /* 0xB4: the next free byte of that buffer */
} SingleWork;

#define SW ((SingleWork *)D_0024B518)

/* Loads the offline mode's textures (rescache 0x2600 on, kept at D_0024B518 + 0xC) from D_007F2650. */
void load_single_textures(void) {
    s32 *tex;
    s32 i;
    u8 *file;
    u8 *out;
    char path[0x100];
    PackPair *entry;
    s32 n;

    set_current_asset_registry_key(0x2600);
    file = (u8 *)D_003137FC[0];
    out = (u8 *)(D_003137FC[0] + 0x100000);
    strcpy(path, D_007F2650);
    if (gfx_decode_image_dispatch(path, file, 1, 0) != 0) {
        n = ((s32 *)file)[1];
        entry = (PackPair *)(file + 8);
        for (tex = (s32 *)(D_0024B518 + 0xC), i = 0; i < n; i++, tex++) {
            lz_decompress_halfwords(file + (entry++)->off, out);
            rescache_alloc_load_variantA(i + 0x2600, out);
            *tex = rescache_lookup_current(i + 0x2600);
        }
        func_006BA8C0();
        func_006AB4E0(-1);
    }
}

/* Clears the offline mode's work and loads its images and textures. */
void init_single_work_and_textures(void) {
    s32 n;

    D_0024B518 = (u8 *)D_00313814[0];
    memset(D_0024B518, 0, 0x320);
    SW->unk4C = D_0031381C[0];
    n = gfx_decode_image_dispatch(D_007F2680, (void *)SW->unk4C, 1, 0);
    SW->unkB4 = SW->unk4C + n;
    gfx_decode_image_dispatch(D_007F26B0, (void *)SW->unkB4, 1, 0);
    func_001DAC80();
    load_single_textures();
    SW->unk90 = func_006BA8B0();
    func_0034F0B0(1);
}

/* Runs the step D_0024B518 asks for: 1 draw_single_stats_page_f2 or draw_single_results_screen_f2, 2 draw_results_note. */
void run_single_screen_step(void) {
    if (D_0024B518 != NULL) {
        if (D_0024B518[0] == 1) {
            if (D_0024B518[1] == 0) {
                draw_single_stats_page_f2();
            } else {
                draw_single_results_screen_f2();
            }
            return;
        }
        if (D_0024B518[0] == 2) {
            draw_results_note();
        }
    }
}

/* Whether the offline script is loaded (its first word is not 0). */
s32 has_single_script(void) {
    return D_008534C0[0] != 0;
}
