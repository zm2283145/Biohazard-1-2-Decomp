// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > enemies > g mutant > g_mutant_7_f2.c */
/* GAME.BIN, File 2: motion starts of two kinds of actor with their own tables. */
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

extern s16 D_00720774[][3];
extern u8 D_007213E0[][5];
extern s16 D_24B188;
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion,
    s32 blend, f32 start);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Starts the motion on the actor with the given blend, or only advances it if it already plays that motion. */
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    if (((DrawObjFull *)t)->unk1F2 != D_00720774[motion][0]) {
        for (D_24B188 = 0; D_24B188 < t->anims->per; D_24B188++) {
            t->layers[D_24B188].unk10[0xB] = D_007213E0[set][D_24B188];
        }
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
        activate_actor_animation_track_banks(t);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}
