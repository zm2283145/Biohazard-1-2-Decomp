/* FILE 2 ONLY | game > enemies > queen leech > queen_leech_6_f2.c */
/* Queen leech (type 19). */

#include "common.h"
#include "object.h"
#include "savedtarget.h"
#include "thing.h"
#include "vu0.h"

extern DrawObjFull D_00476DD0[];       /* the players */

s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void func_00340560(Vec3 *out, Vec3 *a, Vec3 *b);
s32 test_saved_primary_cc2_equals_one(Thing *t);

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

/* When the saved action is 1, works out the way and the turn to the saved place, and whether it is more than 200 away.
   Returns 1 when it is less than 500 away. */
s32 func_006A3750(Thing *t) {
    SavedTargetThing *v = (SavedTargetThing *)t;
    f32 d;

    if (test_saved_primary_cc2_equals_one(t) != 0) {
        func_00340560((Vec3 *)v->toTarget, (Vec3 *)v->savedPos, (Vec3 *)t->pos);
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
