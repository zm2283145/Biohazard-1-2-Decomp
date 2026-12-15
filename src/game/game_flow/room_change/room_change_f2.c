/* FILE 2 ONLY | game > game flow > room change > room_change_f2.c */
/* Changing rooms, and the results screen. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "message.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "talkcond.h"
#include "ver.h"
#include "actord.h"
#include "gamecond.h"
#include "job.h"
#include "sce.h"
#include "task.h"
#include "tim2.h"

extern u8 D_00306659[];
void func_005BA2B0(void);
void clear_two_scene_state_blocks(void);
void initialize_model_part_record_arena(s32 n);
void clear_float_overlay_state_and_status(void);
void route_session_op_8101D0_or_811BB0(s32 a);
void set_callback_slot_cleanup(s32 slot, void *fn);
void func_005CE9A0(void);
void func_1AC0D0(void);

s32 get_session_mode_byte(void);
s32 pad0_is_dualshock2(void);
s32 func_1D6FA0(s32 at);
void func_1D6FE0(s32 at);
void func_1AEDF0(void);
void release_room_resources(void);
void func_1B7A10(void);
void flPS2VramFullClear(void);
void cancel_profile_fade_clear_fullscreen(void);
void start_letterbox_alpha_ramp(s32 a, s32 b);
void func_005CE8C0(void);
void clr_shell_work(void);
void clr_item_work(void);

extern u32 D_003064D0[];            /* buttons pressed this frame */
extern s16 D_0024ADA8;
s32 func_005CDB10(s32 unused);
void func_005CED20(void);
void func_006AE930(void);

void func_005D3690(void);

/* Sets up the scenario's state: clears scene blocks, sets up the model arena and registers its cleanup callback. */
void initialize_scenario_service_state_model_arena_and_cleanup_callback_candidate(void) {
    func_005BA2B0();
    clear_two_scene_state_blocks();
    D_00306590.unk0 = 1;
    D_0023BB94 = 0;
    D_00306590.unkB = 0;
    set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0);
    initialize_model_part_record_arena(0x12C0);
    clear_float_overlay_state_and_status();
    D_00306590.unk10[2] = 0;
    route_session_op_8101D0_or_811BB0(0);
    set_callback_slot_cleanup(4, func_005CE9A0);
    D_00306659[0] = 1;
    func_1AC0D0();
}

/* Passes func_1D6FE0 the first address after the speech data's block that is a multiple of 64. */
void func_005CE8C0(void) {
    s32 at = (s32)D_00306590.speech;

    func_1D6FE0((at + func_1D6FA0(at) + 0x3F) & ~0x3F);
}

/* Scene start: clears the fade, overlay and letterbox state, then the online shell and item work areas or the offline
   ones, and the video memory. */
void f2_func_005CE900(void) {
    func_1AEDF0();
    clear_float_overlay_state_and_status();
    cancel_profile_fade_clear_fullscreen();
    init_cutscene_fullscreen_color(0);
    start_letterbox_alpha_ramp(1, 1);
    func_005CE9A0();
    D_00306590.unkB = 0;
    if (D_00306590.online == 1) {
        func_005CE8C0();
        release_room_resources();
        func_1B7A10();
    } else {
        clr_shell_work();
        clr_item_work();
    }
    flPS2VramFullClear();
}

/* Empty function. */
void func_005CE9A0(void) {
}

/* Offline, pauses the game when the pad in port 0 is not a DualShock 2. */
void func_005CED20(void) {
    if (get_session_mode_byte() != 1 && D_0048BF60.unkC4 == 0 && pad0_is_dualshock2() == 0) {
        D_0048BF60.unkC4 ^= 1;
    }
}

/* Offline, pauses and resumes the game: it stays paused while byte 0xC7 of the game state is 1 and runs while
   func_005CDB10 says so; otherwise the button 0x4000 switches it, or a missing DualShock 2 pauses it. */
void func_005CED80(void) {
    if (get_session_mode_byte() != 1 && D_0024ADA8 == 0) {
        if (D_0048BF60.unkC7[0] == 1) {
            D_0048BF60.unkC4 = 1;
        } else if (func_005CDB10(1) == 0) {
            if (D_003064D0[0] & 0x4000) {
                if (D_0048BF60.unkC4 != 0) {
                    func_006AE930();
                }
                D_0048BF60.unkC4 ^= 1;
            } else {
                func_005CED20();
            }
        } else {
            if (D_0048BF60.unkC4 != 0) {
                func_006AE930();
            }
            D_0048BF60.unkC4 = 0;
        }
    }
}

/* Returns the game state's byte 0xA6. */
s8 func_005CF300(void) {
    return D_0048BF60.unkA6;
}

/* The logos' textures. */
void func_005CFF10(void) {
    release_assets_by_key_range(16384, 1);
    flCompact();
}

/* The logos' textures. */
void func_005D3690(void) {
    release_assets_by_key_range(9728, 1);
    flCompact();
}
