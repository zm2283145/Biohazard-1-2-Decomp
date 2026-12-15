/* BOTH GAMES | game > scripts > scripts_7.c */
/* GAME.BIN: changing an enemy's motion, with the blend time that suits the change. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

extern u8 D_0023BF7C;           /* frames per game frame (1, or 2 at 30 fps) */
extern Vec4f **D_006F4D2C[];
extern void *D_00707D74[];
extern void *D_0023B31C[];
extern s16 D_0023B3D0[4];       /* waits to pick from, in 60ths */
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void func_006D3A80(Thing *t);
u8 Thing_IsPlayerHidden(Thing *t, s8 p);
/* Starts motion from frame start: blend -5 (action 1 step 11) or 5 (action 1) per game frame,
   none otherwise. */
#ifdef NON_MATCHING   /* 7 words: the original also loads 5 for a last act[0] test that does nothing */
#pragma opt_propagation off
#pragma opt_propagation reset
#endif

/* Starts motion, blending 10 per game frame except from the idle action; the same motion just
   runs on. */

/* NOT USED BY FILE 2: its own is not finished yet. */
/* func_006C4410 for another kind (start point D_006F4D2C's second); a kind that has lost 1000 hp
   since unkD4E staggers (action 2-4) instead of func_006D3A80. */
void func_006D3980(Thing *t) {
    t->unkD65 = 0;
    t->unkD48 = 0;
    t->unkC2E = 0;
    t->unk1A8 = D_00707D74[0];
    t->unk1D8 = D_0023B31C[0];
    t->unkC70 = *D_006F4D2C[0][1];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    if (t->unk4 != 0 && t->unkD4E >= t->hp) {
        t->unkD4E = t->hp - 1000;
        t->act[0] = 2;
        t->act[1] = 4;
        t->act[2] = 0xFF;
        t->act[3] = 0;
    } else {
        func_006D3A80(t);
    }
}

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_12_f2.c. */
/* Unless test_actor_room_owner_authority_when_session_submode_requires_it_candidate says so, starts action 5 with a random one of D_0023B3D0's waits. */
s32 func_006D4380(Thing *t) {
    if ((u8)test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) == 0) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->unkE = D_0023B3D0[random_number(1) & 3];
        t->unkE = t->unkE / D_0023BF7C;
        return 1;
    }
    return 0;
}

/* Whether player p is hidden from t (Thing_IsPlayerHidden). */
s8 func_006D4040(Thing *t, s32 p) {
    return Thing_IsPlayerHidden(t, (s8)p);
}
