/* FILE 2 ONLY | engine > not sorted yet > own1_f2.c */
/* File 2's own functions of the engine section (no File 1 twin). The symbol list marks the names that are
   guesses; a function whose role is unknown keeps its address name. */
#include "common.h"
#include "drawlist.h"
#include "options.h"
#include "pad.h"

s32 ADXF_OpenAfs(s32, s32);
s32 CnInetNetworkCleanup_online();
extern s32 D_0021C000[];
extern s32 D_0021C0B0[];
extern s32 D_0021CC40[];
extern void *gRoomPartition;
extern void *gRoomArchive;
extern s32 D_0024AC1C;
extern s32 D_0024AD34;
extern s32 D_0024AD48;
extern s32 D_0024ADC0;
extern s32 D_00281E10[];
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
extern s32 D_490C24[];
s32 f2_func_001B2B50(s32);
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

/* Asks for the display swap (D_00281E10), or, while the delay D_0024AC1C runs, counts that down instead.
   File 2 only. */
void tick_sync_counter(void) {
    if (D_0024AC1C == 0) {
        D_00281E10[0] = 1;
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
    memset(&gOptions, 0, 0x100);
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
    *(s16 *)0x490C1E = 0;
    *(s16 *)0x490C20 = 0;
    *(s16 *)0x490C22 = 0;
    memset(D_490C24, 0, 4);
    memset(D_0048A810, 0xFF, 0x600);
}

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
    if (D_0024AD48 != 0) {
        flPS2ReleaseSystemMemory(D_0024AD48);
        D_0024AD48 = 0;
        gOptions.fontLoaded = 0;
    }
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

/* Returns the first message string of entry n of the message table, decoded, or NULL when there is no table.
   File 2 only. */
s32 *get_message_table_entry_text(s32 arg0) {
    if (D_00306654[0] == 0) {
        return NULL;
    }
    decode_ff_xor_message_string(D_00306654[0] + (arg0 * 0x108) + 4, D_00308E30);
    return D_00308E30;
}

/* Returns the second message string of entry n of the message table, decoded, or NULL when there is no table.
   File 2 only. */
s32 *get_message_string_second(s32 arg0) {
    if (D_00306654[0] == 0) {
        return NULL;
    }
    decode_ff_xor_message_string(D_00306654[0] + (arg0 * 0x108) + 0x18, D_00308E30);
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

    base = *(s32 *)((u8 *)work + 0xEC);
    if (Profile_DecodeInPlace(base, 0x3FCC8, *(s32 *)((u8 *)work + 0x20)) < 0) {
        return -1;
    }
    merge_save_flags_into_game_state(base + 0x108);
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
