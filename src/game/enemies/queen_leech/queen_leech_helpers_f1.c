/* FILE 1 ONLY | game > enemies > queen leech > queen_leech_helpers_f1.c */
/* Queen leech (type 19), File 1: finding players, sending its action online, starting its tail swing and its glide. */

#include "common.h"
#include "object.h"
#include "thing.h"

extern DrawObjFull gPlayers[];       /* the players */
extern s16 D_0023BF94;                 /* a shared loop counter */

void QueenLeech_WatchPlayersStep(Thing *t);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
f32 Thing_MeasurePlayerDistance(s32 who, s8 p);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
s32 Enemy_IsRunByThisMachine(Thing *t);
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
int is_session_submode_1_or_2(void);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 code);

/* Action 1, step 6. Becomes unhittable, then runs the watching step.
   File 1 only. */
void QueenLeech_WatchPlayersInvulnerable(Npc *n) {
    n->unk31[1] = 0xFF;
    QueenLeech_WatchPlayersStep((Thing *)n);
}

/* Which of the four players is closest to who, of those in the game and not (as character 2) in motion 0x41; 0xFF when
   there is none.
   File 1 only. */
/* @bug: the status 8 test looks at the closest player so far, not at the one being tested; until one is found it reads
   player 0xFF, far past the four players.
   File 1 only. */
u8 QueenLeech_FindNearestPlayer(s32 who) {
    u8 best;
    f32 bestd;
    f32 d;

    best = 0xFF;
    bestd = (f32)999999;
    for (D_0023BF94 = 0; D_0023BF94 < 4; D_0023BF94++) {
        if (Char_IsOutOfGame(&gPlayers[D_0023BF94], 0) == 0 && !(gPlayers[best].status & 8) &&
            test_actor_category_two_substate_forty_one_candidate(&gPlayers[D_0023BF94]) == 0) {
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
   character 2) in motion 0x41; 0 when there is none, 0xFF when another player's console runs this enemy.
   File 1 only. */
s32 QueenLeech_FindPlayerWithin(Thing *t, f32 limit) {
    s16 i;
    DrawObjFull *o;

    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        return 0xFF;
    }
    for (i = 0; i < 4; i++) {
        o = &gPlayers[i];
        if (Char_IsOutOfGame(o, 0) == 0 && !(o->status & 8) &&
            test_actor_category_two_substate_forty_one_candidate(o) == 0 &&
            Thing_GetPlayerDistance(t, (s8)i) < limit) {
            return (i + 1) & 0xFF;
        }
    }
    return 0;
}

/* In an online session, tells the other players about the queen leech's new action.
   File 1 only. */
void QueenLeech_SendActionOnline(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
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
extern u8 gFrameStep;


#endif

/* Starts action 5 (gliding back to its saved place) at step 0.
   File 1 only. */
void QueenLeech_StartGlide(Thing *t) {
    t->act[0] = 5;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}
