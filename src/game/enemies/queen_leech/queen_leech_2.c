// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > queen leech > queen_leech_2.c */
/* Queen leech (type 19). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"

typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;

extern u8 D_00476DD0[][0x10E0];     /* the players */
extern s16 D_0023BF94;          /* (a shared loop counter) */
extern void *D_0023BF8C;
extern void *D_0023AFF8[];
extern void *D_0023B000[];
extern Vec4f **D_006F4CCC[];
extern ThingSpeed D_006F4DC0[];
extern u8 D_0023BF90;           /* the row of D_006FB920 last picked */
extern u8 D_006FB920[][4];      /* action and step pairs to pick from */

void activate_actor_animation_track_banks(Thing *t);
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion,
                                                                                         u32 blend, f32 start);
u8 func_0068E0F0(Thing *t);
void func_0068E200(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 enter_idle_action_with_random_timer_when_global_640640_disallows_candidate(Thing *t);

/* Starts motion from frame start, blending by blend. */
/* NOT USED BY FILE 2: its own is in game/enemies/queen_leech/queen_leech_f2.c. */
/* match: the empty loop is the original's. */
void func_0068DF20(Thing *t, s32 motion, u32 blend, f32 start) {
    for (D_0023BF94 = 0; D_0023BF94 < t->anims->per; D_0023BF94++) {
    }
    initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
    activate_actor_animation_track_banks(t);
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Sets the queen leech up: player unkC26 becomes its target (set to 0 when the closest player is player 0 or there is
   none, left as it was for players 1 to 3), func_0068E200 runs, and it takes its shadow and collision sphere. Mode 1
   also advances its motion by a frame. */
void func_0068DF90(Thing *t, s32 mode) {
    u8 r;

    FIELD(t, u8, 0xCF5) = 0;
    r = func_0068E0F0(t);
    switch (r) {
    case 0:
        t->unkC26 = r;
        break;
    case 0xFF:
        t->unkC26 = 0;
        break;
    }
    t->target = D_00476DD0[t->unkC26];
    D_0023BF8C = t->target;
    func_0068E200(t);
    t->parts[33] |= 1;
    t->unk1A8 = D_0023AFF8[0];
    t->unk1D8 = D_0023B000[0];
    t->unkC70 = **D_006F4CCC[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    if ((u8)mode == 1) {
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
    }
}

/* Starts one of D_006FB920's 16 actions at random (sub-step 0xFF, byte 0xCF5 set), unless it has just been made to wait
   because it is not ours to run. With unk4 at 1 it is always action 2, step 0. */
void func_0068E6C0(Thing *t) {
    if (enter_idle_action_with_random_timer_when_global_640640_disallows_candidate(t) == 0) {
        D_0023BF90 = random_number(1) & 0xF;
        t->act[0] = D_006FB920[D_0023BF90][0];
        t->act[1] = D_006FB920[D_0023BF90][1];
        t->act[2] = 0xFF;
        t->act[3] = 0;
        FIELD(t, u8, VER(0xCF5, 0xD0D)) = 1;
        if (t->unk4 == 1) {
            t->act[0] = 2;
            t->act[1] = 0;
        }
    }
}
