// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > queen leech > queen_leech_choose.c */
/* Queen leech (type 19): starting a motion (QueenLeech_StartMotion) and choosing its next step (QueenLeech_ChooseNext,
   QueenLeech_PickRandomAction). */
/* Queen leech (type 19). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"

typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;

extern u8 gPlayers[][CHARACTER_SIZE]; /* the players */
extern s16 D_0023BF94;          /* (a shared loop counter) */
extern void *D_0023BF8C;
extern void *D_0023AFF8[];
extern void *D_0023B000[];
extern Vec4f **D_006F4CCC[];
extern ThingSpeed gEnemySpeeds[];
extern u8 D_0023BF90;           /* the row of D_006FB920 last picked */
extern u8 D_006FB920[][4];      /* action and step pairs to pick from */

void activate_actor_animation_track_banks(Thing *t);
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion,
                                                                                         u32 blend, f32 start);
u8 QueenLeech_FindNearestPlayer();
void QueenLeech_ChooseStep(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 QueenLeech_YieldToRoomOwner(Thing *t);

/* QueenLeech_PickRandomAction uses the first two bytes as action and step.
   Repeated entries give the three attack steps their relative chances. */
u8 D_006FB920[16][4] = {
    {2, 0}, {2, 0}, {2, 0}, {2, 0}, {2, 0}, {2, 0}, {2, 0}, {2, 1},
    {2, 1}, {2, 1}, {2, 1}, {2, 1}, {2, 1}, {2, 2}, {2, 2}, {1, 0, 0, 1},
};

/* NOT USED BY FILE 2: its own is in game/enemies/queen_leech/queen_leech_helpers_f2.c. */
/* Starts a motion with a blend of the given length from a frame (a motion that is playing already plays on) and
   turns its tracks on.
   File 1 only. */
/* match: the empty loop is the original's. */
void QueenLeech_StartMotion(Thing *t, s32 motion, u32 blend, f32 start) {
    for (D_0023BF94 = 0; D_0023BF94 < t->anims->per; D_0023BF94++) {
    }
    initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
    activate_actor_animation_track_banks(t);
}

/* Picks the nearest player as its target and its next step (QueenLeech_ChooseStep), and sets its shadow and
   collision sphere. Mode 1 also moves its motion on by one frame.
   Both games. */
void QueenLeech_ChooseNext(Thing *t, s32 mode) {
    u8 r;

    FIELD(t, u8, VER(0xCF5, 0xD0D)) = 0;
    r = QueenLeech_FindNearestPlayer(t);
    switch (r) {
    case 0:
        t->targetIndex = r;
        break;
    case 0xFF:
        t->targetIndex = 0;
        break;
    }
    t->target = gPlayers[t->targetIndex];
    D_0023BF8C = t->target;
    QueenLeech_ChooseStep(t);
    t->parts[33] |= 1;
    t->shadowDef = D_0023AFF8[0];
    t->hitShape = D_0023B000[0];
    t->unkC70 = **D_006F4CCC[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    if ((u8)mode == 1) {
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
    }
}

/* Starts one of 16 actions at random from the table, unless it is not ours to run. For the second kind it is always
   action 2, step 0.
   Both games. */
void QueenLeech_PickRandomAction(Thing *t) {
    if (QueenLeech_YieldToRoomOwner(t) == 0) {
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
