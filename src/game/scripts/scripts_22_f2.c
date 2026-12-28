// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > scripts > scripts_22_f2.c */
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
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion,
    s32 blend, f32 start);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

extern s16 D_0074CC14[][3];
extern u8 D_0074C908[][5];
extern s16 gSharedLoopCounter;
void func_006D47F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);

/* Animation bank for each of the five layers, by variation. */
u8 D_00707B88[3][5] = {
    { 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0 },
    { 0, 1, 1, 1, 1 },
};

/* Same as GMutant_SetMotion with the tables D_0074CC14 and D_0074C908, after passing the motion to func_006D47F0.
   File 2 only. */
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    func_006D47F0(t, motion, set, start, blend);
    if (((DrawObjFull *)t)->unk1F2 != D_0074CC14[motion][0]) {
        for (gSharedLoopCounter = 0; gSharedLoopCounter < t->anims->per; gSharedLoopCounter++) {
            t->layers[gSharedLoopCounter].unk10[0xB] = D_0074C908[set][gSharedLoopCounter];
        }
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
        activate_actor_animation_track_banks(t);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}
