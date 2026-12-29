/* FILE 2 ONLY | engine > not sorted yet > own1_f2.c */
/* File 2's own functions of the engine section (no File 1 twin). The symbol list marks the names that are
   guesses; a function whose role is unknown keeps its address name. */
#include "common.h"
#include "drawlist.h"
#include "options.h"
#include "game.h"
#include "world_state.h"
#include "pad.h"

s32 ADXF_OpenAfs(s32, s32);
s32 CnInetNetworkCleanup_online();
extern s32 D_0021C000[];
extern void *gRoomPartition;
extern void *gRoomArchive;
extern s32 D_0024AC1C;
extern s32 D_0024AD34;
void flCompact(void);
#ifdef VERSION_F2_PAL
void load_overlay(s32 id);
#endif
extern s32 D_0024AD48;
extern s32 D_0024ADC0;
extern struct { u8 pad0[0x60]; s32 swapRequest; } flPs2State;
extern s32 D_002F8894[];
extern s32 gSystemSave[];
extern s32 gSavedOptions[];
extern s32 D_00306654[];
extern s32 D_00308E30[];
extern s32 D_003130D8[];
extern s32 D_003130EC[];
extern s32 D_00313100[];
extern s32 gCurrentUpdatePatch[];
extern s32 gCurrentUpdatePatchWork[];
extern s32 gCurrentUpdatePatchInfo[];
extern s32 D_003160B0[];
extern s32 D_00318334[];
extern s32 D_00325930[];
extern s32 D_0048A810[];
extern s16 D_490C1E[];
extern s16 D_490C20[];
extern s16 D_490C22[];
extern s32 D_490C24[];
void f2_func_001B2B50(u8 group);
extern s32 flFMS[];
s32 flPS2ReleaseSystemMemory(s32);
void flSetRenderState(s32 cmd, u32 arg);
s32 fmsAllocMemory(s32 *, s32, s32);
s32 flReloadTexture(s32, s32 *);
void set_frame_wait(s32);
s32 is_overlay_loaded(s32, s32);
s32 find_archive_member_index_by_name(void *, s32);
s32 Sprite2D_DrawTexRectScreen();
s32 flSndAllStop();
s32 stop_three_stream_channels();
s32 clear_heap_checkpoints();
void begin_render_pass_once(void);
void set_blend_mode(s32 a, s32 b);
s32 set_bits_from_byte_list(s32 *, s32 *, s32);
s32 merge_save_flags_into_game_state(s32);
s32 release_cached_models();
s32 release_all_motion_cache_tokens();
s32 release_all_motion_resources();
s32 clear_text_queue_and_unregister();
s32 apply_saved_options();
void LevelFade_Stop(void);
void AreaFade_ResetAndClearPause(void);
s32 decode_ff_xor_message_string(s32, s32 *);
s32 reset_update_patch_pointers();
s32 load_update_patches_from_block(s32);
s32 Profile_DecodeInPlace();
s32 func_001CFC50();
s32 step_dnas_data_check(s32, s32, s32);
s32 func_344AD0();
void Movie_FreeGsMemory(void);
void update_movie();
s32 func_5BE900();
s32 func_5BF7B0(s32, s32);
s32 release_all_enemy_motion_slots();
s32 iSignalSema(s32);
s32 memcpy(s32 *, s32, s32);
void *memset(void *, int, u32);
s32 plmemRelease(s32 *, s32);
s32 release_list_channels_and_flush();
s32 rescache_lookup_current(s32);
extern s32 sysmemmgr[];
s32 tarPADFixedAnalogSelectSwitch(s32);

s32 D_0021C0B0[12] = {
    84148480, 218892552, 353636624, 555752218, 690497318, 757869354, 825241390, 892613426,
    959985462, 1027357498, 1094729534, 66,
};

s32 D_0021CC40[6] = {
    96, 25166240, -5197648, 0, 16777472, 0,
};

/* Allocates memory of the given size from the file memory system.
   File 2 only. */
void flAllocMemoryS(s32 arg0) {
    fmsAllocMemory(flFMS, arg0, 1);
}

/* Frees a block of the system allocator.
   File 2 only. */
void release_system_block(s32 arg0) {
    plmemRelease(sysmemmgr, arg0);
}

/* Stores the setting that fixes the analog mode (calls tarPADFixedAnalogSelectSwitch).
   File 2 only. */
void forward_analog_select_switch(s32 on) {
    tarPADFixedAnalogSelectSwitch(on);
}

/* Signals a semaphore from an interrupt callback.
   File 2 only. */
void signal_semaphore_from_interrupt(s32 sema) {
    iSignalSema(sema);
}

/* Asks for the display swap, or, while the delay D_0024AC1C runs, counts that down instead.
   File 2 only. */
void tick_sync_counter(void) {
    if (D_0024AC1C == 0) {
        flPs2State.swapRequest = 1;
        return;
    }
    D_0024AC1C -= 1;
}

/* Opens an archive member by name in one of two archives and returns its handle, or 0 when it is not found.
   File 2 only. */
s32 open_archive_member_by_name(s32 arg0, s32 arg1) {
    s32 fid;
    void *part;

    if (arg1 == 0) {
        part = gRoomPartition;
    } else {
        part = gRoomArchive;
    }
    fid = find_archive_member_index_by_name(part, arg0);
    if (fid == -1) {
        return 0;
    }
    return ADXF_OpenAfs(*(s32 *)((u8 *)part + 0x20), fid);
}

/* Clears the options and session state (0x100 bytes from gOptions) and the heap checkpoints.
   File 2 only. */
void reset_session_state(void) {
#ifdef VERSION_F2_PAL
    memset(&gOptions, 0, 0x108);
#else
    memset(&gOptions, 0, 0x100);
#endif
    clear_heap_checkpoints();
}

/* Releases the room's models, motions and cached resources, including overlay 2's groups when it is loaded.
   File 2 only. */
void release_room_resources(void) {
    if (is_overlay_loaded(2, 0) != 0) {
        func_5BF7B0(2, -1);
        release_all_enemy_motion_slots();
    }
    func_001CFC50();
    release_cached_models();
    release_all_motion_resources();
    release_all_motion_cache_tokens();
    if (is_overlay_loaded(2, 0) != 0) {
        func_5BE900();
    }
    flSndAllStop();
    stop_three_stream_channels();
    func_344AD0();
    func_001CFC50();
    LevelFade_Stop();
    Movie_FreeGsMemory();
    clear_text_queue_and_unregister();
    AreaFade_ResetAndClearPause();
}

/* Sets how many vertical blanks each frame waits for, and keeps the number in the options.
   File 2 only. */
void func_001AEFE0(s32 frames) {
    set_frame_wait(frames);
    gOptions.halfRate = frames;
}

/* Sets the flag bits listed in three byte lists.
   File 2 only. */
void set_starting_flag_bits(void) {
    set_bits_from_byte_list(D_0021C000, D_003130EC, 0x1F);
    set_bits_from_byte_list(&D_0024AD34, D_00313100, 1);
    set_bits_from_byte_list(D_0021C0B0, D_003130D8, 0x2D);
}

/* pad0_is_dualshock2: controller 0 is dualshock 2.
   Whether pad 0 is a DualShock 2 (analog with pressure: flags 0x73).
   File 2 only. */
s32 pad0_is_dualshock2(void) {
    if ((gPadInputPorts->type == 1) && (gPadInputPorts->flags == 0x73)) {
        return 1;
    }
    return 0;
}

/* Clears five session values and fills a 0x600-byte table with 0xFF.
   File 2 only. */
void func_001B2A80(void) {
    D_490C1E[0] = 0;
    D_490C20[0] = 0;
    D_490C22[0] = 0;
    memset(D_490C24, 0, 4);
    memset(D_0048A810, 0xFF, 0x600);
}

typedef struct {
    u8 index;           /* 0x00: its row */
    u8 obj;             /* 0x01: its enemy now (0xFF: none) */
    u8 type;            /* 0x02: the enemy type */
    u8 variant;         /* 0x03: which of the type's variants (ThingKind.defs) */
    u8 flag;            /* 0x04: the scene flag it needs */
    u8 unk5;
    u8 unk6;
    union { u8 target; u8 unk7; };  /* 0x07: who it goes for: & 0xF the number, 0x80 an NPC */
    s32 rot[2];         /* 0x08 */
    s32 pos[3];         /* 0x10 */
    s16 hp;             /* 0x1C: -1 dead */
    s16 maxHp;          /* 0x1E */
    union { u8 posture; u8 unk20; };  /* 0x20: Enemy.posture */
    s8 unk21;
    u8 room;            /* 0x22 */
    union {
        struct {
            u8 unk23a;
            s8 place;   /* 0x24: which of the room's places it comes in at */
            u8 unk25;
        };
        u8 unk23[3];
    };
    u8 always;          /* 0x26: placed whatever the scenario */
    u8 unk27[2];
    u8 unk29;
    u8 hiddenStep;           /* 0x2A: (hidden enemies) the step of action 5 + 1; 0 not hidden. Told to the other
                                players */
    union { u8 scripted; u8 unk2B; };  /* 0x2B: Enemy.scripted */
    u8 unk2C;
    union { u8 groupNumber; u8 unk2D; };  /* 0x2D: its number among the rows that share flag */
    union { u8 released; u8 unk2E; };  /* 0x2E: a waiting enemy may start */
    union { u8 params[10]; u8 unk2F[10]; };  /* 0x2F: Enemy.params */
    u8 unk39;
    union { s8 routeGroup; u8 unk3A; };  /* 0x3A: Enemy.routeGroup */
    union {
        struct {
            u8 unk3Ba[5];    /* (0x3C and 0x3E: two s16 a message carries) */
            u8 routeNode; /* 0x40: the route node it was at (0xFF: off its route) */
        };
        u8 unk3B[0x41 - 0x3B];
    };
    union { u8 startDelay; u8 unk41; };  /* 0x41: seconds it waits once released */
    u8 unk42;           /* 0x42: D_006FB4E0 row */
    union {
        struct {
            u8 unk43a;
            u8 staysDead; /* 0x44: 1: once dead it stays dead */
        };
        u8 unk43[2];
    };
    union { u8 dead; u8 unk45; };  /* 0x45: 1 dead, so not placed again (& 0x10 while its timer runs) */
    u8 unk46;           /* 0x46: Enemy.unk4 */
    u8 unk47;           /* 0x47: Enemy.unk5 */
    u8 unk48;
    u8 unk49;
    union { u8 sightRangeRow; u8 unk4A; };  /* 0x4A: rows of gEnemySightRanges (distances) */
    u8 unk4B;           /* 0x4B: (the same) Enemy.unkBD0 */
    union { u8 sightAngleRow; u8 unk4C; };  /* 0x4C: row of gEnemySightAngles (angles) */
    u8 unk4D;           /* 0x4D: row of gEnemySecondaryAngles (angles): Enemy.unkC90 */
    u8 unk4E;
    u8 unk4F;
    union { u8 waitRow; u8 unk50; };  /* 0x50: Enemy.waitRow */
    u8 unk51;
    u8 unk52;
    union { u8 speedRow; u8 unk53; };  /* 0x53: Enemy.speedRow */
    union { u8 turnRow; u8 unk54; };  /* 0x54: row of gEnemyTurnSpeeds and gEnemyRouteTurnSpeeds */
    u8 unk55;
    u8 unk56;
    u8 scale[3];        /* 0x57: % (0: the type's) */
    union { u8 targetChoice; u8 unk5A; };  /* 0x5A: Enemy.targetChoice */
    u8 unk5B[0x60 - 0x5B];
} EnemySetView;

typedef struct {
    s32 kinds[3][32];
    s32 models[3][32];
    s32 prevKinds[3][32];
    s32 prevModels[3][32];
} RoomEnemyKindsF2View;

extern u16 D_00490810[4][0x80];
extern u8 D_0024AF3C[3];
extern EnemySetView gEnemySets[];
s8 Enemy_IsTypeAllowed(s32 id);

/* Collects the enemy kinds and models one enemy group of the room's enemy sets has now.
   File 2 only. */
#pragma push
/* match: Japan's compiler keeps the addresses of the wanted type and of this room's area; PAL File 2's does not. */
#ifdef VERSION_F2_PAL
#define TYPE_WANTED D_0048AC10.type[g]
#define AREA_HERE D_0048AC10.area[group][gOptions.room]
#else
#define TYPE_WANTED (*type)
#define AREA_HERE (*area)
#endif

/* match: level 4 (level 3 keeps group's row address out of a saved register: 46 words differ) */
#pragma optimization_level 4
void f2_func_001B2B50(u8 group) {
    u8 g = group - 1;
    s32 nk;
    s32 nm;
    EnemySetView *e;
    s32 i;
    s32 j;
    s32 found;
#ifndef VERSION_F2_PAL
    u16 *area;
#endif
    u16 cur;
#ifndef VERSION_F2_PAL
    u16 *type;
#endif

    cur = D_00490810[group][gOptions.room];
    if (cur != D_0048AC10.prevArea[group - 1]) {
        D_0024AF3C[g] = 1;
    }
    for (i = 0; i < 32; i++) {
        ((RoomEnemyKindsF2View *)D_0048A810)->prevKinds[g][i] = ((RoomEnemyKindsF2View *)D_0048A810)->kinds[g][i];
        ((RoomEnemyKindsF2View *)D_0048A810)->prevModels[g][i] = ((RoomEnemyKindsF2View *)D_0048A810)->models[g][i];
        ((RoomEnemyKindsF2View *)D_0048A810)->kinds[g][i] = -1;
        ((RoomEnemyKindsF2View *)D_0048A810)->models[g][i] = -1;
    }
    nk = 0;
    nm = 0;
#ifdef VERSION_F2_PAL
    for (e = gEnemySets, i = 0; i < gGame.enemySetCount; i++, e++) {
#else
    for (e = gEnemySets, i = 0, type = &D_0048AC10.type[g]; i < gGame.enemySetCount; i++, e++) {
#endif
        if (Enemy_IsTypeAllowed(e->type) == 0 || e->type != TYPE_WANTED) {
            continue;
        }
        if (D_0048AC10.area[group][e->room] != D_0048AC10.area[group][gOptions.room]) {
            continue;
        }
        if (e->always == 0 && e->room != gOptions.room) {
            continue;
        }
        if (!(D_0048AC10.setFlags[(u32)e->flag >> 5] & (1 << (e->flag & 0x1F)))) {
            continue;
        }
        if (nk == 0) {
            ((RoomEnemyKindsF2View *)D_0048A810)->kinds[g][nk++] = e->variant;
        } else {
            found = 0;
            for (j = 0; j < nk; j++) {
                if (((RoomEnemyKindsF2View *)D_0048A810)->kinds[g][j] == e->variant) {
                    found = 1;
                }
            }
            if (found == 0) {
                ((RoomEnemyKindsF2View *)D_0048A810)->kinds[g][nk++] = e->variant;
            }
        }
        if (nm == 0) {
            ((RoomEnemyKindsF2View *)D_0048A810)->models[g][nm++] = D_0048AC10.model[g][D_0048AC10.area[group][gOptions.room]];
        } else {
#ifndef VERSION_F2_PAL
            area = &D_0048AC10.area[group][gOptions.room];
#endif
            found = 0;
            for (j = 0; j < nm; j++) {
                if (((RoomEnemyKindsF2View *)D_0048A810)->models[g][j] == D_0048AC10.model[g][AREA_HERE]) {
                    found = 1;
                }
            }
            if (found == 0) {
                ((RoomEnemyKindsF2View *)D_0048A810)->models[g][nm++] = D_0048AC10.model[g][AREA_HERE];
            }
        }
    }
    D_0048AC10.prevArea[group - 1] = D_00490810[group][gOptions.room];
}
#pragma pop

/* Runs a setup step for each of the three groups 1, 2 and 3.
   File 2 only. */
void func_001B2B20(void) {
    f2_func_001B2B50(1);
    f2_func_001B2B50(2);
    f2_func_001B2B50(3);
}

/* Frees the image buffer, if there is one.
   File 2 only. */
void free_image_buffer(void) {
#ifdef VERSION_F2_PAL
    if (gOptions.fontBlock != 0) {
        flPS2ReleaseSystemMemory(gOptions.fontBlock);
#else
    if (D_0024AD48 != 0) {
        flPS2ReleaseSystemMemory(D_0024AD48);
#endif
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        flCompact();
#endif
#ifndef VERSION_F2_PAL
        D_0024AD48 = 0;
        gOptions.fontLoaded = 0;
#endif
    }
#ifdef VERSION_F2_PAL
    gOptions.fontBlock = 0;
    gOptions.unkF4 = 0;
#endif
}

/* Turns the shadow of the current draw list's text off (nonzero) or on.
   File 2 only. */
void set_text_no_shadow(s32 noShadow) {
    gTextDrawList->noShadow = noShadow;
}

/* Whether the full-screen fade with a float level (LevelFade in fade.c) has reached its end (0x63).
   File 2 only. */
s32 func_001BB080(void) {
    return D_002F8894[0] == 0x63;
}

/* Once, builds the snapshot buffers and records their addresses.
   File 2 only. */
void build_update_patch_buffers_once(void) {
    if (D_0024ADC0 == 0) {
        D_0024ADC0 = step_dnas_data_check(gCurrentUpdatePatch[0], gCurrentUpdatePatchWork[0], gCurrentUpdatePatchInfo[0]);
        if (D_0024ADC0 != 0) {
            reset_update_patch_pointers();
        }
    }
}

/* Draws the transition panel texture for cache slot 10.
   File 2 only. */
void draw_transition_panel_10(void) {
    s32 tex;

    tex = rescache_lookup_current(0xA);
    if (tex != 0) {
        begin_render_pass_once();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(D_0021CC40);
    }
}

/* Releases the list screen's assets (calls release_list_channels_and_flush).
   File 2 only. */
void release_list_screen_assets(void) {
    release_list_channels_and_flush();
}

/* The size of one entry of the message table, and where its second string is. */
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#define MESSAGE_SIZE 0x100
#define MESSAGE_SECOND 0x2E
#else
#define MESSAGE_SIZE 0x108
#define MESSAGE_SECOND 0x18
#endif

/* Returns the first message string of entry n of the message table, decoded, or NULL when there is no table.
   File 2 only. */
s32 *get_message_table_entry_text(s32 arg0) {
    if (D_00306654[0] == 0) {
        return NULL;
    }
    decode_ff_xor_message_string(D_00306654[0] + (arg0 * MESSAGE_SIZE) + 4, D_00308E30);
    return D_00308E30;
}

/* Returns the second message string of entry n of the message table, decoded, or NULL when there is no table.
   File 2 only. */
s32 *get_message_string_second(s32 arg0) {
    if (D_00306654[0] == 0) {
        return NULL;
    }
    decode_ff_xor_message_string(D_00306654[0] + (arg0 * MESSAGE_SIZE) + MESSAGE_SECOND, D_00308E30);
    return D_00308E30;
}

/* Sets the first word of the menu list entry to 1.
   File 2 only. */
void func_001C2920(void) {
    D_003160B0[0] = 1;
}

/* Returns the address of the save screen work's first 0x40000-byte buffer (SaveScreenWork.buf1 in save_screens.c).
   File 2 only. */
s32 get_card_job_save_block(void *work) {
    return *(s32 *)((u8 *)work + 0xE8);
}

/* Restores the saved option settings from a block.
   File 2 only. */
void restore_saved_options_from_block(s32 arg0) {
    memcpy(gSavedOptions, arg0, 0x10);
    apply_saved_options();
#ifdef VERSION_F2_PAL
    load_overlay(gOptions.language + 9);   /* the language's overlay */
#endif
}

/* Copies the 0x1474-byte game state from a block.
   File 2 only. */
void copy_game_state_from_block(s32 arg0) {
    memcpy(gSystemSave, arg0, 0x1474);
}

/* Verifies the 0x84D0-byte save in the save screen work's second buffer (SaveScreenWork.buf2 and its mode);
   returns -1 when the check fails and 0 when it passes.
   File 2 only. */
s32 verify_save_block_84d0(void *work) {
    return -(Profile_DecodeInPlace(*(s32 *)((u8 *)work + 0xEC), 0x84D0, *(s32 *)((u8 *)work + 0x20)) < 0);
}

/* Verifies a 0x10050-byte save block and, when valid, restores the snapshot buffers from it; returns -1 on
   failure.
   File 2 only. */
s32 verify_and_restore_update_patch_block(void *work) {
    s32 base;

    base = *(s32 *)((u8 *)work + 0xEC);
    if (Profile_DecodeInPlace(base, 0x10050, *(s32 *)((u8 *)work + 0x20)) < 0) {
        return -1;
    }
    load_update_patches_from_block(base);
    return 0;
}

/* Verifies a 0x3FCC8-byte save block and, when valid, restores the flag sets from it; returns -1 on failure.
   File 2 only. */
s32 verify_and_restore_flag_block(void *work) {
    s32 base;
#ifdef VERSION_F2_PAL
    s32 records;
#endif

    base = *(s32 *)((u8 *)work + 0xEC);
#ifdef VERSION_F2_PAL
    /* the records start at 0x4A: they are copied to an aligned place and back */
    if (Profile_DecodeInPlace(base, 0x248A, *(s32 *)((u8 *)work + 0x20)) < 0) {
        return -1;
    }
    records = *(s32 *)((u8 *)work + 0xE8);
    memcpy((s32 *)records, base + 0x4A, 0x2440);
    merge_save_flags_into_game_state(records);
    memcpy((s32 *)(base + 0x4A), records, 0x2440);
#else
    if (Profile_DecodeInPlace(base, 0x3FCC8, *(s32 *)((u8 *)work + 0x20)) < 0) {
        return -1;
    }
    merge_save_flags_into_game_state(base + 0x108);
#endif
    return 0;
}

/* Returns the session's error or status code, offset by 0x64 when the second code is set, or 0 when neither is
   set.
   File 2 only. */
s32 get_session_status_code(void) {
    if (D_00318334[0] != 0 || D_00325930[0] != 0) {
        if (D_00318334[0] != 0) {
            return D_00318334[0] + 0x64;
        }
        return D_00325930[0];
    }
    return 0;
}

/* CngExitSession_online: in-game network library, exit session online.
   Shuts the online network library down.
   File 2 only. */
void CngExitSession_online(void) {
    CnInetNetworkCleanup_online();
}

/* Runs a movie step when the movie mode is 1.
   File 2 only. */
void run_movie_step_if_mode_one(void) {
    if (gOptions.unk15 == 1) {
        update_movie(gOptions.unk15);
    }
}
