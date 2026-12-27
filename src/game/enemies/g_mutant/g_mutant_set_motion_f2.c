// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > enemies > g mutant > g_mutant_set_motion_f2.c */
/* The G-Mutant, File 2 only: its own version of starting a motion. */
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "g_mutant.h"

extern s16 D_00720774[][3];
extern s16 gLoopIndex;
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion,
    s32 blend, f32 start);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Motion bank of each layer, by variation. */
u8 D_007213E0[3][5] = {
    { 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0 },
    { 0, 1, 1, 1, 1 },
};

/* Starts a motion with the motion banks of one variation on its layers, or only plays it on if it is playing already.
   File 2 only. */
void GMutant_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    if (((DrawObjFull *)t)->unk1F2 != D_00720774[motion][0]) {
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = D_007213E0[set][gLoopIndex];
        }
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
        activate_actor_animation_track_banks(t);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}
