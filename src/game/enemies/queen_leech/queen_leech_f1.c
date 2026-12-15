/* FILE 1 ONLY | game > enemies > queen leech > queen_leech_f1.c */
/* Queen leech (type 19). */

#include "common.h"
#include "object.h"
#include "thing.h"

extern DrawObjFull D_00476DD0[];       /* the players */
extern s16 D_0023BF94;                 /* a shared loop counter */

void tick_primary_one_motion_two_three_and_retarget_tuple_five_candidate(Npc *n);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
f32 Thing_MeasurePlayerDistance(s32 who, s8 p);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
int is_session_submode_1_or_2(void);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 code);

/* Sets byte 0x32 to 0xFF, then runs its motion step. */
void clear_actor_selector32(Npc *n) {
    n->unk31[1] = 0xFF;
    tick_primary_one_motion_two_three_and_retarget_tuple_five_candidate(n);
}

/* Which of the four players is closest to who, of those in the game and not (as character 2) in motion 0x41; 0xFF when
   there is none. */
/* @bug: the status 8 test looks at the closest player so far, not at the one being tested; until one is found it reads
   player 0xFF, far past the four players. */
u8 func_0068E0F0(s32 who) {
    u8 best;
    f32 bestd;
    f32 d;

    best = 0xFF;
    bestd = (f32)999999;
    for (D_0023BF94 = 0; D_0023BF94 < 4; D_0023BF94++) {
        if (Char_IsOutOfGame(&D_00476DD0[D_0023BF94], 0) == 0 && !(D_00476DD0[best].unkBA0 & 8) &&
            test_actor_category_two_substate_forty_one_candidate(&D_00476DD0[D_0023BF94]) == 0) {
            d = Thing_MeasurePlayerDistance(who, (s8)D_0023BF94);
            if (d < bestd) {
                best = D_0023BF94;
                bestd = d;
            }
        }
    }
    return best;
}

/* The number (from 1) of the first player closer than limit, of those in the game, without status 8 and not (as
   character 2) in motion 0x41; 0 when there is none, 0xFF when another player's console runs this enemy. */
s32 func_0068E5C0(Thing *t, f32 limit) {
    s16 i;
    DrawObjFull *o;

    if (!(test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) & 0xFF)) {
        return 0xFF;
    }
    for (i = 0; i < 4; i++) {
        o = &D_00476DD0[i];
        if (Char_IsOutOfGame(o, 0) == 0 && !(o->unkBA0 & 8) &&
            test_actor_category_two_substate_forty_one_candidate(o) == 0 &&
            Thing_GetPlayerDistance(t, (s8)i) < limit) {
            return (i + 1) & 0xFF;
        }
    }
    return 0;
}

/* Online, tells the others about this frame's event (unkC36). */
void forward_actor_6f18a0_transition_code_one(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    }
}

#ifdef NON_MATCHING   /* 8 of 63 instructions differ: the last loop's registers */
/* How one joint sways. */
typedef struct {
    s8 unk0;
    s8 unk1;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[6];
    s16 unkE;
    u8 pad10[6];
    s16 unk16;
    u8 pad18[2];
    u8 unk1A;
    u8 pad1B;
} Joint1C;              /* 0x1C */

extern Joint1C D_00720130[16];
extern u8 D_006FB960[16];
extern u8 D_0023BF7C;

/* Sets the sixteen joints' sway to its start: the speeds by the frame rate, and one phase for each pair of joints. */
void init_joint_oscillators(void) {
    u8 count = D_0023BF7C;
    s8 step = 2;
    s16 i;
    s16 k;
    s16 scale = count;

    for (i = 0; i < 16; i++) {
        Joint1C *j = &D_00720130[i];

        j->unk0 = 0;
        j->unk1A = D_006FB960[i];
        j->unk2 = 0;
        j->unk4 = 0;
        j->unk6 = 0x666;
        j->unkE = 0x18A;
        j->unkE = j->unkE * scale;
        j->unk16 = 0;
        j->unk16 = j->unk16 * scale;
    }
    for (k = 0; k < 16; k += 2) {
        s32 q = step / count;

        step += 12;
        D_00720130[k].unk1 = q;
        D_00720130[k + 1].unk1 = q;
    }
}
#endif

/* Starts action 5, step 0. */
void enter_primary_five_saved_state(Thing *t) {
    t->act[0] = 5;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}
