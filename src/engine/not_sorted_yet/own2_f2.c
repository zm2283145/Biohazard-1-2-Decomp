/* FILE 2 ONLY | engine > not sorted yet > own2_f2.c */
/* File 2's own functions of the engine section (no File 1 twin). Names marked as guesses in the symbol list; the rest
   keep their address names until someone works out what they do. */
#include "common.h"
#include "model.h"
#include "vu0.h"
#include "options.h"

extern u8 D_491341[];     /* the voice member playing now */
extern u16 D_47C8F8[];
extern u16 D_490C1C[];

extern s32 *gCurrentUpdatePatch[];
extern s32 *gCurrentUpdatePatchWork[];
extern s32 *gCurrentUpdatePatchInfo[];
extern s32 gUpdatePatch[];
extern s32 gUpdatePatchWork[];
extern s32 gUpdatePatchInfo[];
s32 release_motion_store_pairs();
s32 release_scene_motion_resources();
s32 func_001B1A60();
s32 release_extra_motion_stores();
s32 restore_saved_options_from_block(s32);
s32 copy_game_state_from_block(s32);
s32 Profile_DecodeInPlace();

extern s32 sbuff_idx[];        /* bytes in the send buffer */
extern u8 sbuff[];         /* the sound driver's send buffer (ended by 0xFF) */
extern u8 D_003065CD[];         /* (Options) the language */
extern char ***D_0021EC60[];    /* per language: each text is a list of lines */

/* Releases the extra, paired and scene motion stores and the resources tied to them.
   File 2 only. */
void release_all_motion_resources(void) {
    func_001B1A60();
    release_extra_motion_stores();
    release_motion_store_pairs();
    release_scene_motion_resources();
}

/* Points the three update patch pointers at their default areas.
   File 2 only. */
void reset_update_patch_pointers(void) {
    gCurrentUpdatePatch[0] = gUpdatePatch;
    gCurrentUpdatePatchWork[0] = gUpdatePatchWork;
    gCurrentUpdatePatchInfo[0] = gUpdatePatchInfo;
}

/* Verifies a save block and, when it is valid, restores two sections of it; returns -1 when the check fails.
   File 2 only. */
s32 verify_and_restore_save_sections(void *arg0) {
    s32 base;

    base = *(s32 *)((u8 *)arg0 + 0xEC);
    if (Profile_DecodeInPlace(base, 0x2030, *(s32 *)((u8 *)arg0 + 0x20)) < 0) {
        return -1;
    }
    restore_saved_options_from_block(base + 0x10);
    copy_game_state_from_block(base + 0x30);
    return 0;
}

/* Sets bit n of a bit array.
   File 2 only. */
static void set_bit_in_array(u32 *bits, s32 n) {
    bits[n >> 5] |= 1 << (n & 0x1F);
}

/* Returns text n of the save screens, in the current language.
   File 2 only. */
char **get_save_screen_text(s32 n) {
    return D_0021EC60[D_003065CD[0]][n];
}

extern char *D_0021F0A0[];
void set_font_square_size(s32 a);
void set_active_font_packed_rgba(u32 color);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_text_no_shadow(s32 a);
void draw_text_at_cursor(char *s);

/* Where the list of text lines goes, and how tall a line is. */
#ifdef VERSION_F2_PAL
#define TEXT_LIST_LEFT 0x3C
#define TEXT_LIST_TOP 0x28
#define TEXT_LIST_LINE 0x12
#else
#define TEXT_LIST_LEFT 0x1E
#define TEXT_LIST_TOP 0xB4
#define TEXT_LIST_LINE 0x14
#endif

/* Draws the list D_0021F0A0 (ends at a NULL) as 20-pixel lines from y = 180 at x = 30.
   File 2 only. */
void draw_text_list_fixed_lines(void) {
    char **p;
    s32 y;

    set_font_square_size(TEXT_LIST_LINE);
    set_active_font_packed_rgba(0x80808080);
    set_text_no_shadow(1);
    p = D_0021F0A0;
    y = TEXT_LIST_TOP;
    while (*p != NULL) {
        set_active_font_cursor_xy(TEXT_LIST_LEFT, y);
        draw_text_at_cursor(*p);
        p++;
        y += TEXT_LIST_LINE;
    }
    set_text_no_shadow(0);
}

/* Where a player's save block keeps its two sets of bits. */
#ifdef VERSION_F2_PAL
#define SAVE_FLAGS_1 0x235C
#define SAVE_FLAGS_2 0x237C
#else
#define SAVE_FLAGS_1 0x4094
#define SAVE_FLAGS_2 0x40F4
#endif

/* File 2's small leaf functions (placeholders: what they are for is not shown yet). */
extern s32 flSystemRenderOperation;
void flPS2SendRenderState_ALPHA(s32 op, s32 value);
void merge_save_flags_into_game_state(s32 p);
extern char D_003164D0[];
extern s32 D_0024AE18;
extern s32 D_00249564;
extern u8 D_00325921[];
void mcsls_set_status(s32 status);
extern s8 D_0024AEF4;
extern s8 D_0024AEF0;
extern s8 D_0024AEEC;
extern s8 D_0024AEE8;
void load_overlay_4_or_6(s32 a);

/* Sets the alpha render state to mode 2.
   File 2 only. */
void set_alpha_render_state_two(void) {
    flPS2SendRenderState_ALPHA(flSystemRenderOperation, 2);
}

/* Restores the flag sets from the save block's flag area.
   File 2 only. */
void restore_flag_sets_from_save(s32 base) {
    merge_save_flags_into_game_state(*(s32 *)(base + 0xEC) + 0x108);
}

/* Clears the 0x140-byte extra save block.
   File 2 only. */
void clear_extra_save_block(void) {
    memset(D_003164D0, 0, 0x140);
}

/* Starts the online session play status: copies a timer value, clears a flag and sets status 5.
   File 2 only. */
void func_001CCAF0(void) {
    D_0024AE18 = D_00249564;
    D_00325921[0] = 0;
    mcsls_set_status(5);
}

/* Clears four front-end counters and loads overlay 6.
   File 2 only. */
void reset_data_check_state(void) {
    D_0024AEF4 = 0;
    D_0024AEF0 = 0;
    D_0024AEEC = 0;
    D_0024AEE8 = 0;
    load_overlay_4_or_6(1);
}

extern char D_002F87F0[];       /* name of the patch set in use */
void apply_overlay_patch(s32 id);
s32 func_006AF1D0(s8 *step, s8 *count, u8 *data, s32 size, s32 limit);
s32 strncmp(const char *a, const char *b, u32 n);
void *memcpy(void *dst, const void *src, u32 n);

/* step_dnas_data_check: step online disc check (DNAS) data check.
   Runs one step of the DNAS data check on the block at src (copied into work) described by info, and applies the
   patches that pass it: returns 1 nothing to check, 2 passed, -1 failed, 0 still running.
   File 2 only. */
s32 step_dnas_data_check(u8 *src, u8 *work, s32 desc) {
    s32 r;
    u8 *info = (u8 *)desc;

    if (D_0024AEE8 != 0) {
        return (s8)(s32)D_0024AEE8;
    }
    switch (D_0024AEF4) {
    case 0:
        if (src == NULL || work == NULL || desc == 0) {
            D_0024AEE8 = 1;
            break;
        }
        if (*(s32 *)(info + 0x14) == 0) {
            D_0024AEE8 = 1;
            break;
        }
        D_0024AEF4++;
        D_0024AEF0 = 0;
        D_0024AEEC = 0;
        memcpy(work, src, 0x8000);
    case 1:
        D_0024AEF4++;
    case 2:
        D_0024AEF4++;
        break;
    case 3:
        r = func_006AF1D0(&D_0024AEF0, &D_0024AEEC, work, *(s32 *)(info + 0x14), 0x8000);
        if (r > 0) {
            if (strncmp(D_002F87F0, (char *)info, 8) < 0) {
                memcpy(gUpdatePatch, src, 0x8000);
                memcpy(gUpdatePatchWork, work, 0x8000);
                memcpy(gUpdatePatchInfo, info, 0x18);
                memcpy(D_002F87F0, info, 0xA);
                apply_overlay_patch(0);
            }
            D_0024AEF4 = 0;
            D_0024AEE8 = 2;
            D_0024AEF0 = 0;
            D_0024AEEC = 0;
        } else if (r < 0) {
            D_0024AEF4 = 0;
            D_0024AEE8 = -1;
            D_0024AEF0 = 0;
            D_0024AEEC = 0;
        }
        break;
    }
    return D_0024AEE8;
}

/* Tells whether bit n is set in a bit array.
   File 2 only. */
static s32 test_bit_in_array(u32 *bits, s32 n) {
    return (bits[n >> 5] & (1 << (n & 0x1F))) != 0;
}

/* Sets the bits whose numbers are the n bytes at src, in a bit set of 32-bit words.
   File 2 only. */
static void set_bits_from_byte_list(u8 *src, u32 *bits, s32 n) {
    s32 i;
    s32 c;

    for (i = 0; i < n; i++) {
        c = *src++;
        bits[c >> 5] |= 1 << (c & 0x1F);
    }
}

/* Tells whether the text at the extra block of a save block is not empty.
   File 2 only. */
s32 save_block_has_extra_text(char *base) {
    return strlen(base + 0x8390) != 0;
}

typedef struct OptionsTail {
    char pad0[0xE0];
    u8 unkE0[4];
    u16 unkE4[4];
} OptionsTail;

typedef struct Slot8C {
    s16 unk0;
    char pad2[9];
    u8 unkB;
    char padC[0x80];
} Slot8C;

extern Slot8C D_002F7450[32];
extern char gSuspendedGame[];
extern char D_002479B8[];
extern u16 gOptionsScenario[];
extern u8 D_003181D6[];
extern char app_send_que[];
extern char tcp_send_buff[];
extern u8 gLastNetOverlay[];
s32 load_overlay(s32 a);
s32 CCnNetMsg_CnGetReadSize(void *q);
void release_assets_by_key_range(s32 id, s32 n);
void flCompact(void);
void read_snd_file_and_install_bank(char *name, s32 n);

/* Clears four pairs of option values.
   File 2 only. */
void clear_four_option_pairs(void) {
    OptionsTail *o = (OptionsTail *)&gOptions;
    s32 i;

    for (i = 0; i < 4; i++) {
        o->unkE0[i] = 0;
        o->unkE4[i] = 0;
    }
}

/* Clears every one of the 32 slots in use whose value at offset 0xB is above limit.
   File 2 only. */
void clear_slots_over_limit(s32 limit) {
    Slot8C *e = D_002F7450;
    s32 i;

    for (i = 0; i < 32; i++, e++) {
        if (e->unk0 != 0 && limit < e->unkB) {
            e->unk0 = 0;
        }
    }
}

/* Copies two sections of a save block (0x7800 and 0x140 bytes) into the work areas.
   File 2 only. */
void load_save_sections_from_block(char *base) {
    memcpy(gSuspendedGame, base + 0x10, 0x7800);
    memcpy(D_003164D0, base + 0x8390, 0x140);
}

/* Loads the current scenario's sound bank into slot 13.
   File 2 only. */
void load_scenario_sound_bank(void) {
    char name[0x80];

    sprintf(name, D_002479B8, gOptionsScenario[0]);
    read_snd_file_and_install_bank(name, 0xD);
}

/* Loads overlay 4 when a is 0 and overlay 6 otherwise, and records which is loaded.
   File 2 only. */
void load_overlay_4_or_6(s32 a) {
    if (a == 0) {
        load_overlay(4);
        gLastNetOverlay[0] = 4;
    } else {
        load_overlay(6);
        gLastNetOverlay[0] = 6;
    }
}

/* Releases the list screen's asset keys 1 to 4 and 10 and compacts memory.
   File 2 only. */
void release_list_channels_and_flush(void) {
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    release_assets_by_key_range(1, 7);
#else
    release_assets_by_key_range(1, 4);
#endif
    release_assets_by_key_range(10, 1);
    flCompact();
}

/* Releases the assets under the lobby's texture keys and compacts memory.
   File 2 only. */
void register_lobby_texture_slots(void) {
    release_assets_by_key_range(0x4000, 0x18);
    release_assets_by_key_range(0x4019, 4);
    release_assets_by_key_range(0x4018, 1);
    release_assets_by_key_range(0x4100, 1);
    flCompact();
}

/* Returns the unread bytes in the two send queues, or 0 when the session is in its final status (7).
   File 2 only. */
s32 count_pending_send_bytes(void) {
    s32 n;

    if (D_003181D6[0] == 7) {
        return 0;
    }
    n = 0;
    n += CCnNetMsg_CnGetReadSize(app_send_que);
    n += CCnNetMsg_CnGetReadSize(tcp_send_buff);
    return n;
}

extern s8 D_73DED1[];   /* (GAME.BIN) */
extern s8 D_73E000[];   /* (GAME.BIN) */

/* Returns a value from one of two tables, chosen by the object's variant and kind fields.
   File 2 only. */
s32 func_001B87B0(u8 *obj) {
    u16 k = *(u16 *)(obj + 0xBC8);
    s32 i;

    if (k) {
        i = (k - 1) * 2;
        return D_73DED1[i];
    }
    return D_73E000[obj[0xBB0] * 5 + obj[0xBD0]];
}

typedef struct {
    f32 x, y, z;
} SoundPos;

/* File 2 only. */
static inline void set_sound_pos(SoundPos *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

u16 random_number(s32 n);
u16 func_005445D0(SoundPos *pos);   /* (GAME.BIN) */
void attenuate_spatial_sound_and_request(s32 bank, s32 id, s32 unused, SoundPos *pos, s32 k, s32 once, s32 flag);
extern f32 gViewMatrix[4][4];

/* Plays the actor's sound of one kind at the actor or at one of its bones, on a second channel too when the place
   asks for one. */
extern f32 gViewMatrix[4][4];
s32 func_001B87B0(u8 *obj);
void Actor_PlayKindSound(u8 *obj, s32 kind, s32 part) {
    f32 inverse[4][4];
    SoundPos from;
    SoundPos at;
    u16 sound;
    u16 id;
    u16 channels;
    u16 inverted;
    f32 *p;
    s32 style;

    if (part == 0) {
        p = (f32 *)(obj + 0x38);
    } else {
        p = ((f32 (**)[4])(*(u8 **)(obj + 0x34) + 0x820))[part][3];
    }
    at = *(SoundPos *)p;
    style = (s8)kind;
    switch (style) {
    case 0:
    case 1:
        sound = style * 2 + (random_number(1) & 1);
        break;
    case 2:
        sound = 4;
        break;
    case 3:
        sound = 5;
        break;
    case 4:
        sound = (random_number(1) & 1) + 6;
        break;
    }
    inverted = 0;
    if (obj[2] == 0) {
        id = sound + (s8)func_001B87B0(obj);
        if (obj[0x54B] == 0x2B && obj[9] == 0x6D) {
            inverted = 1;
        }
    } else {
        id = sound;
    }
    channels = func_005445D0(&at);
    if (inverted) {
        flmatInvert(inverse, gViewMatrix);
        from.x = inverse[3][0];
        from.y = inverse[3][1];
        from.z = inverse[3][2];
    } else {
        from = at;
    }
    attenuate_spatial_sound_and_request(3, id, obj[3], &from, 1, 0, channels & 0xFF);
    if ((u16)(channels >> 8)) {
        attenuate_spatial_sound_and_request(3, id, obj[3], &from, 1, 0, (u16)(channels >> 8));
    }
}

extern char gSuspendedGame[];
extern char gSystemSave[][20];
extern u8 D_002493F8[5];
extern s32 *D_0021E9F0[];
extern s32 D_0021EA20[];
#ifdef VERSION_F2_PAL
extern s32 *gTimedTextTimes[];   /* per language */
extern s32 **gTimedTexts[];      /* per language */
#endif
typedef struct F2Menu {
    s32 unk0;
    s32 unk4;
    s32 *unk8;
    s32 *unkC;
#ifdef VERSION_F2_PAL
    char pad10[0x314];
#else
    char pad10[0x210];
#endif
} F2Menu;
extern F2Menu D_003160B0;
void load_next_timed_text(F2Menu *m);
extern char D_0023DDB0[];
extern u8 D_48C001[];
s32 request_voice_archive_member(s32 id, s32 n);
s32 query_stream_channel(s32 a, s32 b);
void f2_func_001AD420(s32 a, s32 b, s32 c);
void request_voice_member(s32 id, s32 n);

/* Clears two sections of a save block and fills them from the work areas (0x7800 and 0x140 bytes).
   File 2 only. */
void store_save_sections_to_block(char *base) {
    memset(base + 0x10, 0, 0x7800);
    memcpy(base + 0x10, gSuspendedGame, 0x7800);
    memset(base + 0x8390, 0, 0x140);
    memcpy(base + 0x8390, D_003164D0, 0x140);
}

/* Copies the update patches (0x8000 and 0x40 bytes) into a save block, setting the default buffer pointers first
   when unset.
   File 2 only. */
void store_update_patches_to_block(char *base) {
    if (gCurrentUpdatePatch[0] == NULL || gCurrentUpdatePatchInfo[0] == NULL) {
        gCurrentUpdatePatch[0] = gUpdatePatch;
        gCurrentUpdatePatchWork[0] = gUpdatePatchWork;
        gCurrentUpdatePatchInfo[0] = gUpdatePatchInfo;
    }
    memcpy(base + 0x10, gCurrentUpdatePatch[0], 0x8000);
    memcpy(base + 0x10010, gCurrentUpdatePatchInfo[0], 0x40);
}

/* Sets up the menu list entry for item n and loads it.
   File 2 only. */
void start_timed_text(s32 n) {
#ifdef VERSION_F2_PAL
    memset(&D_003160B0, 0, sizeof(D_003160B0));
    D_003160B0.unk8 = gTimedTextTimes[gOptions.language];
    D_003160B0.unkC = gTimedTexts[gOptions.language][n];
#else
    memset(&D_003160B0, 0, 0x220);
    D_003160B0.unk8 = D_0021EA20;
    D_003160B0.unkC = D_0021E9F0[n];
#endif
    load_next_timed_text(&D_003160B0);
}

extern u8 D_0021BFE0[];
extern u8 D_0021C000[];
extern u8 D_0021C020[];
extern u8 D_0021C060[];
extern u8 D_0021C0A0[];
extern u32 D_0021C100[];
extern u8 D_002493E0[4];
extern u8 D_002493E8[8];

extern u8 D_0021C110[];         /* 16 groups of 5 item ids, 0xFF ending a short one */

/* One entry of the numbered item table; the list ends at id 999. */
typedef struct {
    u16 id;
    u16 unk2[5];
} NumberedItem;

extern NumberedItem D_35A080[];

/* Adds the flags of the save block at obj to the game state (the other way round from fill_save_flag_sets), and
   marks each group whose items the state now all has.
   File 2 only. */
void merge_save_flags_into_game_state(s32 block) {
    u8 *obj = (u8 *)block;
    u8 *g = (u8 *)gSystemSave;
    u8 v;
    s32 i;
    s32 k;
    s32 n;
    s32 all;
    u8 id;
    u8 index;
    NumberedItem *item;

    for (i = 0; i < 8; i++) {
        v = obj[4 + i];
        g[8 + i] |= v & D_002493E8[i];
    }
    for (i = 0; i < 4; i++) {
        *(u32 *)(g + 0x10 + i * 4) |= *(u32 *)(obj + 0xC + i * 4) & D_0021C100[i];
    }
    for (k = 0; k < 16; k++) {
        all = 1;
        for (n = 0; n < 5; n++) {
            id = D_0021C110[k * 5 + n];
            if (id == 0xFF) {
                break;
            }
            for (item = D_35A080, index = 0; item->id != 999; index++, item++) {
                if (item->id == (u16)id) {
                    break;
                }
            }
            if (item->id != 999) {
                if (!(*(u32 *)(g + 0x10 + (index >> 5) * 4) & (1 << (index % 32)))) {
                    all = 0;
                    break;
                }
            }
        }
        if (all) {
            set_bit_in_array((u32 *)(g + 0x13BC), k + 0x16);
            set_bit_in_array((u32 *)(g + 0x1420), k + 0x16);
        }
    }
    /* match: the cast keeps the loop test at the bottom, entered by a jump (as fill_save_flag_sets). */
    for (k = 0; (u8)((u32)k < 0x1F); k++) {
        if (test_bit_in_array((u32 *)(obj + SAVE_FLAGS_2), D_0021BFE0[k])) {
            set_bit_in_array((u32 *)(g + 0x13BC), D_0021C000[k]);
            set_bit_in_array((u32 *)(g + 0x1420), D_0021C000[k]);
        }
    }
    *(u32 *)(g + 0x13F8) |= 0x100;
}

/* Fills the flag sets of the save block at obj from the table at gSystemSave: the bit lists, the masked words at
   obj + 4 and obj + 0xC, and the bits at obj + SAVE_FLAGS_2 for the entries of D_0021BFE0 that are set in the table's
   bit set at +0x1420.
   File 2 only. */
void fill_save_flag_sets(u8 *obj) {
    u8 *g = (u8 *)gSystemSave;
    s32 i;
    u32 j;
    u8 v;

    set_bits_from_byte_list(D_0021BFE0, (u32 *)(obj + SAVE_FLAGS_1), 0x1F);
    set_bits_from_byte_list(D_0021C020, (u32 *)(obj + SAVE_FLAGS_1), 0x3E);
    set_bits_from_byte_list(D_0021C060, (u32 *)(obj + SAVE_FLAGS_1), 0x3B);
    set_bits_from_byte_list(D_0021C0A0, (u32 *)(obj + SAVE_FLAGS_1), 0x10);
    set_bits_from_byte_list(D_002493E0, (u32 *)(obj + SAVE_FLAGS_1), 4);
    for (i = 0; i < 8; i++) {
        v = g[8 + i];
        obj[4 + i] |= v & D_002493E8[i];
    }
    for (i = 0; i < 4; i++) {
        *(u32 *)(obj + 0xC + i * 4) |= *(u32 *)(g + 0x10 + i * 4) & D_0021C100[i];
    }
    /* match: the cast makes the loop test stay at the bottom, entered by a jump (as the original's). */
    for (j = 0; (u8)(j < 0x1F); j++) {
        if (test_bit_in_array((u32 *)(g + 0x1420), D_0021C000[j])) {
            set_bit_in_array((u32 *)(obj + SAVE_FLAGS_2), D_0021BFE0[j]);
        }
    }
}

/* Sets, in each of five flag sets, the first bits given by a table of counts.
   File 2 only. */
void set_default_flag_bits(void) {
    char (*q)[20] = gSystemSave;
    s32 i;
    s32 j;
    u32 *e;

    for (i = 0; i < 5; i++) {
#ifdef VERSION_F2_PAL
        e = (u32 *)q[i];
        for (j = 0; j < D_002493F8[i]; j++) {
            set_bit_in_array(e + 0x13A8 / 4, j);
        }
#else
        e = (u32 *)(q[i] + 0x13A8);
        for (j = 0; j < D_002493F8[i]; j++) {
            set_bit_in_array(e, j);
        }
#endif
    }
}

extern u8 D_002493F0[8];
extern u32 D_0021C0E0[4];
extern u32 D_0021C0F0[4];
extern u8 D_00311D53[];     /* unlock flags */

/* Gives a new game state its opening flags: the extra flag sets, the eight bytes at +8, the words at +0x10 and the
   fixed values.
   File 2 only. */
void set_new_game_flags(void) {
    char (*q)[20] = gSystemSave;
    u8 *g;
    s32 i;
    s32 j;
    u32 *e;

    set_default_flag_bits();
    for (i = 0; i < 5; i++) {
#ifdef VERSION_F2_PAL
        e = (u32 *)q[i];
        for (j = 0; j < D_002493F8[i]; j++) {
            set_bit_in_array(e + 0x140C / 4, j);
        }
#else
        e = (u32 *)(q[i] + 0x140C);
        for (j = 0; j < D_002493F8[i]; j++) {
            set_bit_in_array(e, j);
        }
#endif
    }
    g = (u8 *)q;
    for (i = 0; i < 8; i++) {
        g[8 + i] = D_002493F0[i];
    }
    for (i = 0; i < 4; i++) {
        *(u32 *)(g + 0x10 + i * 4) |= D_0021C0E0[i] | D_0021C0F0[i];
    }
    *(s32 *)(g + 0x138C) = 0xFFF;
    *(s32 *)(g + 0xA28) = 0xFFE;
    g[0x25] = 0xF;
    D_00311D53[0] |= 0xD;
}

/* Requests voice archive member n for voice slot id (0 to 4) and records n plus 1, or 0 when the request fails.
   File 2 only. */
void request_voice_member(s32 id, s32 n) {
    char buf[0x100];

    if (id < 5) {
        sprintf(buf, D_0023DDB0, 2, n);
        if (request_voice_archive_member(id, n) != 0) {
            D_48C001[id] = n + 1;
        } else {
            D_48C001[id] = 0;
        }
    }
}

/* Makes sure voice member 5 is loaded for slot 0 and starts stream channel 1 when it is not already running.
   File 2 only. */
void start_voice_member_5_stream(s32 a, s32 b) {
    s32 r;

    if (a == 0) {
        s32 v = D_491341[0];

        if (v == 0 || v != 5) {
            request_voice_member(0, 5);
        }
    }
    r = query_stream_channel(1, 0);
    if (r == 1 || r == 2) {
        return;
    }
    f2_func_001AD420(1, b, 5);
}

extern u8 *D_0031383C[];
s32 copy_saved_option_bytes();
void func_001C6AB0();
s32 encode_profile_container();
void fill_save_flag_sets();

/* Fills the save image of the object at base+0xE8 (three parts: 0x2030 bytes, 0x84D0 and 0x10050) and signs each.
   File 2 only. */
void fill_and_sign_save_image(char *obj) {
    char *p = *(char **)(obj + 0xE8);
    char *a = p + 0x2030;
    char *b = a + 0x84D0;

    copy_saved_option_bytes(p + 0x10);
    func_001C6AB0(p + 0x30, *(s32 *)(obj + 0x20));
    encode_profile_container(p, 0x2030, *(s32 *)(obj + 0x20));
    store_save_sections_to_block(a);
    encode_profile_container(a, 0x84D0, *(s32 *)(obj + 0x20));
    store_update_patches_to_block(b);
    encode_profile_container(b, 0x10050, *(s32 *)(obj + 0x20));
}

/* Allocates and clears the update patches and fills them from a save block.
   File 2 only. */
void load_update_patches_from_block(char *base) {
    u8 *p = D_0031383C[0];

    memset(p, 0, 0x10040);
    gCurrentUpdatePatch[0] = (s32 *)p;
    gCurrentUpdatePatchInfo[0] = (s32 *)((s32)gCurrentUpdatePatch[0] + 0x8000);
    gCurrentUpdatePatchWork[0] = (s32 *)((s32)gCurrentUpdatePatchInfo[0] + 0x100);
    memcpy(gCurrentUpdatePatch[0], base + 0x10, 0x8000);
    memcpy(gCurrentUpdatePatchInfo[0], base + 0x10010, 0x40);
}

/* Verifies a save block, copies it to the work buffer, restores the flag sets and re-encodes the profile; returns
   -1 when the check fails.
   File 2 only. */
s32 verify_and_restore_save_block(char *obj) {
    char *p;
#ifdef VERSION_F2_PAL
    char *image;

    if (Profile_DecodeInPlace(*(s32 *)(obj + 0xEC), 0x248A, *(s32 *)(obj + 0x20)) < 0) {
        return -1;
    }
    /* the records start at 0x4A: they are copied to an aligned place and back */
    image = *(char **)(obj + 0xEC);
    p = *(char **)(obj + 0xE8);
    memcpy(p, image + 0x4A, 0x2440);
    fill_save_flag_sets(p);
    memcpy(image + 0x4A, p, 0x2440);
    memcpy(p, image, 0x248A);
    encode_profile_container(p, 0x248A, *(s32 *)(obj + 0x20));
#else

    if (Profile_DecodeInPlace(*(s32 *)(obj + 0xEC), 0x3FCC8, *(s32 *)(obj + 0x20)) < 0) {
        return -1;
    }
    p = *(char **)(obj + 0xE8);
    memcpy(p, *(char **)(obj + 0xEC), 0x3FCC8);
    fill_save_flag_sets(p + 0x108);
    encode_profile_container(p, 0x3FCC8, *(s32 *)(obj + 0x20));
#endif
    return 0;
}

/* Writes one part of the save image (the one the object's mode at +0xF8 names) and signs it.
   File 2 only. */
void write_and_sign_save_part(char *obj) {
    char *p = *(char **)(obj + 0xE8);
    char *a = p + 0x2030;
    char *b = a + 0x84D0;

    switch (*(s32 *)(obj + 0xF8)) {
    case 0:
        copy_saved_option_bytes(p + 0x10);
        func_001C6AB0(p + 0x30, *(s32 *)(obj + 0x20));
        encode_profile_container(p, 0x2030, *(s32 *)(obj + 0x20));
        break;
    case 1:
        store_save_sections_to_block(a);
        encode_profile_container(a, 0x84D0, *(s32 *)(obj + 0x20));
        break;
    case 2:
        store_update_patches_to_block(b);
        encode_profile_container(b, 0x10050, *(s32 *)(obj + 0x20));
        break;
    }
}

extern s32 D_003130BC[];
extern s32 D_00312758[];
extern u8 D_00311D51[];
extern u8 D_00311D55[];
extern u8 D_00311D54[];
extern u8 D_0021BF00[];
void set_starting_flag_bits(void);

/* Clears the game state and sets the starting flags of a new game (File 2's version).
   File 2 only. */
void start_new_game_state(void) {
    s32 i;

    memset(gSystemSave, 0, 0x1474);
    D_003130BC[0] = 0x1F;
    D_00312758[0] = 0x1E;
    D_00311D51[0] = 1;
    D_00311D55[0] |= 3;
    set_starting_flag_bits();
    for (i = 0; D_0021BF00[i] != 0xFF; i++) {
    }
    D_00311D54[0] = i;
}

s32 is_overlay_loaded();
s32 func_34E4B0();
char *func_001C1EC0(s32 n);
char *get_default_character_name_unchecked(s32 n);
void copy_map_room_name(void *out);
s32 find_npc_model_name_index();
char *strcpy();
char *get_alternate_character_name(s32 n);
extern u16 gOptionsScenario[];
extern u8 gPlayers[];

/* Builds the summary text of a save (area and character names) in the extra save block.
   File 2 only. */
void build_save_summary_text(void) {
    char *p = D_003164D0;
    u8 *o;
    s32 r;

    if (is_overlay_loaded(2, 0) != 0) {
        strcpy(p, func_001C1EC0(func_34E4B0(gOptionsScenario[0])));
        copy_map_room_name(p + 0x80);
        o = gPlayers;
        if (D_47C8F8[0] == 0) {
            strcpy(p + 0x100, get_default_character_name_unchecked(o[0xBB0]));
        } else {
            r = find_npc_model_name_index(*(u16 *)(o + 0xBC8) - 1);
            if (r >= 0) {
                strcpy(p + 0x100, get_alternate_character_name(r));
            } else {
                p[0x100] = 0;
            }
        }
    }
}

extern u8 *gPadInputPorts;
s32 forward_analog_select_switch();
s32 is_known_pad_in_port0();

/* check_first_pad_ready: check first controller ready.
   Checks the first pad's state and returns a negative code for each reason it cannot continue.
   File 2 only. */
s32 check_first_pad_ready(void) {
    u8 i;
    u8 *t = gPadInputPorts;
    u8 *q;

    for (i = 0; i <= 0; i++) {
        if (t[(u8)i * 120] == 2) {
            return -1;
        }
    }
    forward_analog_select_switch(1);
    q = gPadInputPorts;
    if (*(u16 *)(q + 2) == 0) {
        return -2;
    }
    if (*(u16 *)(q + 2) != 1 || q[1] != 0x73) {
        return -2;
    }
    return (s8)is_known_pad_in_port0();
}

typedef struct FadeRect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u32 color;
} FadeRect;

typedef struct F2Overlay {
    u8 enabled;     /* 0x00 */
    char pad1[0xB];
    u32 unkC;
    u8 unk10;
} F2Overlay;

extern F2Overlay gFullscreenFade;
s32 disabled_feature_query_zero(s32 id);
s32 Sprite2D_DrawRectScreen();

/* Draws the full-screen fade rectangle (640 by 448) when the fade overlay is enabled.
   File 2 only. */
void draw_fullscreen_fade_rect(void) {
    FadeRect r;
    F2Overlay *o = &gFullscreenFade;

    if (disabled_feature_query_zero(0x58) == 0 && o->enabled != 0) {
        r.x = 0;
        r.w = 0x280;
        r.y = 0;
        r.h = 0x1C0;
        r.color = (o->unkC & 0xFFFFFF) | (o->unk10 << 24);
        Sprite2D_DrawRectScreen(&r);
    }
}

typedef struct McFile {
    char pad0[0x54];
    s32 unk54;
} McFile;

extern McFile *mc_file_tbl[];
extern s32 D_00316094[];
extern s32 D_00308E18[];
extern s32 D_00308DA4[];
extern s32 MemcardWork[];
extern s32 D_00308D84[];
extern s32 D_00308D94[];
extern s32 D_00308E1C[];
extern char D_00308DC4[];
extern char gCardPathFmt[];
extern char D_00316010[];
extern s32 D_0031607C[];

/* Starts memory card job 2 for the current layout with two parameters.
   File 2 only. */
void start_card_job_two(s32 a, s32 b) {
    McFile *mc = mc_file_tbl[D_00316094[0]];

    D_00308E18[0] = 2;
    D_00308DA4[0] = -1;
    MemcardWork[0] = 0;
    D_00308D84[0] = 0;
    D_00308D94[0] = a;
    D_00308E1C[0] = b;
    sprintf(D_00308DC4, gCardPathFmt, D_00316010, D_00316010);
    D_0031607C[0] = mc->unk54;
}

extern char D_00247948[];
s32 func_5895C0(u8 a);
void func_6905D0();
s32 enqueue_sound_bank_load(char *name, s32 slot);

/* Builds the sound bank name of the object's costume and queues it for loading into slot obj[3] plus 8.
   File 2 only. */
void func_001DABC0(u8 *obj) {
    char buf[0x80];
    s32 v;
    s32 c = obj[0xC8C];

    if (c != 0xFF) {
        v = (s8)func_5895C0(c);
        if (v != -1) {
            func_6905D0(obj[3], v);
            sprintf(buf, D_00247948, v);
            enqueue_sound_bank_load(buf, obj[3] + 8);
        }
    }
}

extern u16 gOptionsRoom[];
extern u16 D_490910[];  /* (GAME.BIN) */
extern u16 D_490A10[];  /* (GAME.BIN) */
extern u16 D_490B10[];  /* (GAME.BIN) */

extern u16 D_490C10[];  /* the three stage kinds that group rooms (GAME.BIN) */

/* 1 when the actor's kind (byte 2) groups rooms and its room (byte 0x22) is in the same group as the room in view.
   File 2 only. */
s32 func_001B2E80(u8 *actor) {
    if (actor[2] == D_490C10[0] && D_490910[gOptionsRoom[0]] == D_490910[actor[0x22]]) {
        return 1;
    }
    if (actor[2] == D_490C10[1] && D_490A10[gOptionsRoom[0]] == D_490A10[actor[0x22]]) {
        return 1;
    }
    if (actor[2] == D_490C10[2] && D_490B10[gOptionsRoom[0]] == D_490B10[actor[0x22]]) {
        return 1;
    }
    return 0;
}

void func_001C6AB0(p)
char *p;
{
    memset(p, 0, 4);
    memcpy(p, gSystemSave, 0x1474);
}

/* Loads the sound bank of the object's costume straight into slot obj[3] plus 8.
   File 2 only. */
void load_weapon_sound_bank(u8 *obj) {
    char buf[0x80];
    s32 v;
    s32 c = obj[0xC8C];

    if (c != 0xFF) {
        v = (s8)func_5895C0(c);
        if (v != -1) {
            func_6905D0(obj[3], v);
            sprintf(buf, D_00247948, v);
            read_snd_file_and_install_bank(buf, obj[3] + 8);
        }
    }
}

extern char D_00247988[];
extern char D_00247998[];
extern char D_002479A8[];

/* Loads the sound bank named for the object's variant into its slot.
   File 2 only. */
void load_character_voice_bank(u8 *obj) {
    char buf[0x80];
    s32 k = *(u16 *)(obj + 0xBC8);

    if (k == 0) {
        sprintf(buf, D_00247988, obj[0xBB0]);
    } else if ((u16)k == 0x5B) {
        sprintf(buf, D_00247998);
    } else {
        sprintf(buf, D_002479A8, obj[0xBB0]);
    }
    read_snd_file_and_install_bank(buf, obj[3] + 4);
}

void *flFindGroupRoot(void *g);
s32 func_00193270(FlBone *n, f32 t, f32 inv, s32 id);

/* Blends one layer's motion with weight t and 1 minus t.
   File 2 only. */
s32 blend_layer_motion(void *g, s32 a, f32 t) {
    void *root = flFindGroupRoot(g);

    if (root != NULL) {
        func_00193270(root, t, 1.0f - t, a);
    }
    return 1;
}

/* Clears a 16-bit session value.
   File 2 only. */
void f2_func_001B29F0(void) {
    D_490C1C[0] = 0;
}

/* Clears a 0x820-byte block and sets its halfword at offset 0x810 to 0xFFFF.
   File 2 only. */
void f2_func_001B1E30(char *p) {
    memset(p, 0, 0x820);
    *(u16 *)(p + 0x810) = 0xFFFF;
}

s32 func_00193270(FlBone *n, f32 t, f32 inv, s32 id) {
    f32 y[3];
    f32 x[3];

    if (n->layer == (u16)id) {
        n->cur[0][0] = n->cur[0][0] * t + n->savedScale[0] * inv;
        n->cur[0][1] = n->cur[0][1] * t + n->savedScale[1] * inv;
        n->cur[0][2] = n->cur[0][2] * t + n->savedScale[2] * inv;
        x[0] = n->local[0][0] * t + n->savedAxisX[0] * inv;
        x[1] = n->local[0][1] * t + n->savedAxisX[1] * inv;
        x[2] = n->local[0][2] * t + n->savedAxisX[2] * inv;
        y[0] = n->local[1][0] * t + n->savedAxisY[0] * inv;
        y[1] = n->local[1][1] * t + n->savedAxisY[1] * inv;
        y[2] = n->local[1][2] * t + n->savedAxisY[2] * inv;
        Mat_MakeBasisXAxisXY(n->local, x, y);
        n->local[3][0] = n->local[3][0] * t + n->savedPos[0] * inv;
        n->local[3][1] = n->local[3][1] * t + n->savedPos[1] * inv;
        n->local[3][2] = n->local[3][2] * t + n->savedPos[2] * inv;
        if (n->child != NULL) {
            func_00193270(n->child, t, inv, id);
        }
    }
    if (n->next != NULL) {
        func_00193270(n->next, t, inv, id);
    }
    return 1;
}
