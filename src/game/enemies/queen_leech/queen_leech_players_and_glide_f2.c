/* FILE 2 ONLY | game > enemies > queen leech > queen_leech_players_and_glide_f2.c */
/* Queen leech (type 19), File 2: finding a player within a distance and telling whether it can glide back to its
   saved place. */

#include "common.h"
#include "object.h"
#include "savedtarget.h"
#include "thing.h"
#include "vu0.h"

extern DrawObjFull gPlayers[];       /* the players */

s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
s32 Enemy_IsRunByThisMachine(Thing *t);
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void Vec3_Sub();
s32 QueenLeech_HasSavedPlace(Thing *t);

/* The number (from 1) of the first player closer than limit, of those in the game, without status 8 and not (as
   character 2) in motion 0x41; 0 when there is none, 0xFF when another player's console runs this enemy.
   File 2 only. */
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

/* When the saved action is 1, works out the way and the turn to the saved place, and whether it is more than 200 away.
   Returns 1 when it is less than 500 away.
   File 2 only. */
s32 QueenLeech_CanGlideToSavedPlace(Thing *t) {
    SavedTargetThing *v = (SavedTargetThing *)t;
    f32 d;

    if (QueenLeech_HasSavedPlace(t) != 0) {
        Vec3_Sub((Vec3 *)v->toTarget, (Vec3 *)v->savedPos, (Vec3 *)t->pos);
        d = flvecCalcLength((Vec3 *)v->toTarget);
        v->turnError = v->savedYaw - t->rot[1];
        if (d >= 500.0f) {
            return 0;
        }
        if (d <= 200.0f) {
            v->farBand = 0;
        } else {
            v->farBand = 1;
        }
        return 1;
    }
    return 0;
}
