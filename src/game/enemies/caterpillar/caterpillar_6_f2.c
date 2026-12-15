/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_6_f2.c */
/* GAME.BIN, File 2: the file reader's page, route goals, saved places and two network messages. */
#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "object.h"
#include "savedtarget.h"
#include "gamedecl.h"
#include "vu0.h"
s32 func_0069F620(ActorF2 *a);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(f32 *out, u8 node);
s32 test_cached_primary_state_is_one_or_five_candidate(void *o);

/* When node is positive and we have authority over the actor, looks up the group 2 route node nearest to it, keeps the
   node and its position as the actor's goal and sets 0xD78 to -0x8000; returns 1 when it found one. */
s32 func_0069F630(ActorF2 *a, s32 node) {
    s32 id;

    if ((s8)node <= 0) {
        return 0;
    }
    if (!(func_0069F620(a) & 0xFF)) {
        return 0;
    }
    id = (s8)flGetHierarchySI(a->pos, 2);
    if (id == -1) {
        return 0;
    }
    a->unkCB7 = id;
    a->unkD86 = id;
    Nav_GetNodePos(((ActorAltF2 *)a)->unkD30, a->unkCB7);
    a->unkD78 = -0x8000;
    return 1;
}

/* When the saved action is 1 or 5, measures how far the actor is from its saved place and heading; returns 1 within 500
   units and notes whether it is more than 200 away. */
s32 func_0069E210(SavedTargetThing *t) {
    f32 len;

    if (test_cached_primary_state_is_one_or_five_candidate(t) != 0) {
        func_00340560(t->toTarget, t->savedPos, t->pos);
        len = flvecCalcLength(t->toTarget);
        t->turnError = t->savedYaw - t->yaw;
        if (!(len < 500.0f)) {
            return 0;
        }
        if (len <= 200.0f) {
            t->farBand = 0;
        } else {
            t->farBand = 1;
        }
        return 1;
    }
    return 0;
}
