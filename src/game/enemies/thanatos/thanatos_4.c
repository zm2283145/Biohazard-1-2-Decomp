// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > thanatos > thanatos_4.c */
/* Thanatos Tyrant (type 43). Its actions are listed at the top of thanatos_5.c. */

#include "common.h"
#include "thing.h"

extern s16 gSharedLoopCounter;          /* (a shared loop counter) */
extern u8 D_00707B88[][5];      /* per variation: each layer's motion bank */

void activate_actor_animation_track_banks(Thing *t);
void adjust_actor_6f18a0_yaw_during_motion_65_frame_window_candidate(Thing *t, s32 motion, u8 set, f32 start,
                                                                     f32 blend);
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion,
                                                                                         u32 blend, f32 start);

#ifndef VERSION_F2
/* Animation bank for each of the five layers, by variation. */
u8 D_00707B88[3][5] = {
    {0, 0, 0, 0, 0},
    {1, 0, 0, 0, 0},
    {0, 1, 1, 1, 1},
};
#endif

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_22_f2.c. */
/* Starts motion from frame start, blending by blend, with each layer's motion bank as variation set has it.
   File 1 only. */
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    adjust_actor_6f18a0_yaw_during_motion_65_frame_window_candidate(t, motion, set, start, blend);
    for (gSharedLoopCounter = 0; gSharedLoopCounter < t->anims->per; gSharedLoopCounter++) {
        t->layers[gSharedLoopCounter].unk10[0xB] = D_00707B88[set][gSharedLoopCounter];
    }
    initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
    activate_actor_animation_track_banks(t);
}
