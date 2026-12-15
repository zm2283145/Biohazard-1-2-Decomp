/* FILE 2 ONLY | game > game flow > room change > room_change_5_f2.c */
/* GAME.BIN, File 2: actor handlers between 0x5C0000 and 0x640000, part 9. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "rwork.h"
#include "sce.h"

/* The work area that the scene's script buffer is reused for while the scene's images are loaded. */
typedef struct SceneWork {
    u8 mode; /* 0x00: 1 runs the step handlers, 2 the other update */
    u8 step; /* 0x01 */
    u8 unk2[0xA];
    s32 unkC[16];
    u8 *unk4C;
    u8 unk50[0x90 - 0x50];
    s32 unk90;
    u8 unk94[0xB4 - 0x94];
    u8 *unkB4;
    u8 unkB8[0x214 - 0xB8];
    s32 unk214;
} SceneWork;
extern u8 D_0071B8A8[];
extern u8 D_0071C280[];
extern u8 D_0071C28C[];
extern u8 D_0071C390[];
extern char D_00752520[];
extern char D_00752550[];
extern char D_00752580[];
extern SceneWork *D_24B0F0;
void emit_textured_sprite_from_desc(void *q);
void func_001DAC80(void);
void func_0034F0B0(s32 x);
void load_scene_image_archive(void);
void func_005D1B20(void *s, s32 n, u32 color, s32 opaque);
void func_005D1D60(void);
void func_005D2710(void);
void func_005D2B60(void);
void draw_scene_message(void);
char *decode_scene_message_text(s32 n);
s32 func_006BA8B0(void);
void func_006BA8C0(void);
void func_006C8F70(void);
void initialize_render_state_if_flag_clear(void);
void lz_decompress_halfwords(void *src, void *dst);
void rescache_alloc_load_variantA(s32 id, void *buf);
void set_current_asset_registry_key(s32 base);
void set_palette_entry_opaque(s32 i);

/* Sets up the scene work area in the script buffer, decodes the scene's two images one after the other into it and runs
   the scene's start-up calls. */
void init_scene_work(void) {
    s32 size;

    D_24B0F0 = (SceneWork *)D_00306590.script;
    memset(D_24B0F0, 0, 0x540);
    D_24B0F0->unk4C = D_00306590.unk6C;
    size = gfx_decode_image_dispatch(D_00752550, D_24B0F0->unk4C, 1, 0);
    D_24B0F0->unkB4 = D_24B0F0->unk4C + size;
    gfx_decode_image_dispatch(D_00752580, D_24B0F0->unkB4, 1, 0);
    func_001DAC80();
    load_scene_image_archive();
    D_24B0F0->unk90 = func_006BA8B0();
    func_0034F0B0(0);
}

/* Reads the scene's image archive into the work buffer and, for each entry, decompresses it and registers it in the
   resource cache, saving the cache slots in the scene work. */
void load_scene_image_archive(void) {
    char name[0x100];
    s32 *slot;
    s32 i;
    u8 *piece;
    u8 *src;
    u8 *work;
    s32 *entry;
    s32 count;

    set_current_asset_registry_key(0x2600);
    src = (u8 *)D_00306590.unk4C;
    work = (u8 *)(D_00306590.unk4C + 0x100000);
    strcpy(name, D_00752520);
    if (gfx_decode_image_dispatch(name, src, 1, 0) != 0) {
        entry = (s32 *)(src + 8);
        count = *(s32 *)(src + 4);
        slot = &D_24B0F0->unkC[0];
        for (i = 0; i < count; i++) {
            piece = src + *entry;
            entry += 2;
            lz_decompress_halfwords(piece, work);
            rescache_alloc_load_variantA(i + 0x2600, work);
            *slot = rescache_lookup_current(i + 0x2600);
            slot++;
        }
        func_006BA8C0();
        func_006AB4E0(-1);
    }
}

/* Runs the scene's per-frame update: mode 1 calls the handler of the current step (0 to 2), mode 2 runs the other
   update; nothing happens without a scene work. */
void update_scene_work(void) {
    SceneWork *w = D_24B0F0;

    if (w != NULL) {
        if (w->mode == 1) {
            switch (w->step) {
            case 0:
                func_005D1D60();
                return;
            case 1:
                func_005D2710();
                return;
            case 2:
                func_005D2B60();
                return;
            default:
                return;
            }
        }
        if (w->mode == 2) {
            draw_scene_message();
        }
    }
}

/* Draws the scene's message text line by line, each line centred on a 640 pixel wide screen starting at y = 0x90, with
   a dim backdrop behind it. */
void draw_scene_message(void) {
    char line[0x100];
    s32 len;
    s32 y;
    s32 n;
    s32 x;
    char *text;
    s32 c;

    flSetRenderState(0x6C, 0);
    func_005D1B20(D_0071B8A8, 1, 0x30000060, 0);
    func_005D1B20(D_0071C280, 1, -1, 0);
    func_006C8F70();
    flSetRenderState(0x6C, 0);
    func_005D1B20(D_0071B8A8, 1, 0, 0);
    func_005D1B20(D_0071C28C, 0x15, -1, 0);
    set_active_font_draw_order_word78(-2);
    set_active_font_packed_rgba(0x80808080);
    set_font_line_and_advance_size(0x14);
    set_active_font_palette_index_word(0);
    y = 0x90;
    text = decode_scene_message_text(D_24B0F0->unk214);
    len = 0;
    while ((c = *text) != 0) {
        if (c == 0xA) {
            line[len] = 0;
            n = strlen(line);
            x = 0x280 - n * 10;
            set_active_font_cursor_xy(x / 2, y);
            draw_text_at_cursor(line);
            y += 0x18;
            len = 0;
        } else {
            line[len] = c;
            len++;
        }
        text++;
    }
}

/* Draws the scene's backdrop sprite with the cached texture 0x2600 and its render states. */
void draw_scene_backdrop(void) {
    s32 tex = rescache_lookup_current(0x2600);

    if (tex != 0) {
        set_palette_entry_opaque(0);
        initialize_render_state_if_flag_clear();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        admit_texture_palette_residency(1, (u32 *)&tex);
        flSetRenderState(4, tex);
        publish_combined_render_mode(4, 5);
        emit_textured_sprite_from_desc(D_0071C390);
        if (get_session_mode_byte() == 1 && (*(s8 *)0x491346 == 0 || *(s8 *)0x491347 == 0)) {
            (void)*(volatile s8 *)0x86BD53; /* match: the original reads this byte and drops it */
        }
    }
}
