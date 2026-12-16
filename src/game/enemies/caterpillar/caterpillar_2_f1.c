/* FILE 1 ONLY | game > enemies > caterpillar > caterpillar_2_f1.c */
/* Giant caterpillar (type 10). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "effect.h"
#include "item.h"
#include "job.h"
#include "enemy.h"
#include "options.h"
#include "room.h"
#include "savedtarget.h"
#include "vu0.h"
#include "caterpillar.h"

s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */

s32 test_cached_primary_state_is_one_or_five_candidate(void *o);
void func_00340560(f32 *out, const f32 *a, const f32 *b);

/* Ticks the actor's animation; returns whether it ended, or for motion 3 whether the actor's wait ran out. */
s32 tick_animation_and_report_timer_expiry(DrawObjFull *o) {
    s16 n;

    if (o->unk1F2 == 3) {
        tick_actor_animation_tracks_candidate(o, 1.0f);
        n = o->unkE - 1;
        o->unkE = n;
        return n <= 0;
    }
    return (u8)tick_actor_animation_tracks_candidate(o, 1.0f);
}

/* Works out how far the actor is from the place its target was last seen and how far its heading is off the saved
   one; returns 0 when hasSaved is not 1 or 5 or the place is 500 or more units away, else 1. */
s32 prepare_pose_interpolation_delta(DrawObjFull *o) {
    SavedTargetThing *v = (SavedTargetThing *)o;
    f32 dist;

    if (test_cached_primary_state_is_one_or_five_candidate(o) != 0) {
        func_00340560(v->toTarget, v->savedPos, o->unk38);
        dist = flvecCalcLength(v->toTarget);
        v->turnError = v->savedYaw - o->unk92;
        if (dist >= 500.0f) {
            return 0;
        }
        if (dist <= 200.0f) {
            v->farBand = 0;
        } else {
            v->farBand = 1;
        }
        return 1;
    }
    return 0;
}

/* match: one more (unused) integer parameter than the callee's definition, so the call leaves a2 = 0 */
void func_005A3160(Thing *t, s32 motion, s32 unused, f32 start, f32 blend);

/* Action 1, step 2: picks the next route node and crawls toward it with motion 4 until within 30 units of its
   target. */
void Caterpillar_CrawlAlongRoute(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, t->routeGroup, t->rot[1]);
        if (t->nextNode == -1) {
            func_005A3200(t);
            return;
        }
        t->timer1 = D_0023A8D0[random_number(1) & 3];
        t->timer1 /= D_0023BF7C;
        t->tellOthers = 0x3B;
        /* fall through */
    case 0:
        t->act[2] = 1;
        if (D_006D644C[0] != t->motionTracks[0].motion) {
            func_005A3160(t, 4, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        D_0023BE6C = tick_actor_animation_tracks_candidate(t, 1.0f);
        if (t->targetDist <= 30.0f) {
            if (D_0023BE6C != 0) {
                func_005A3200(t);
                return;
            }
            t->act[2]++;
        }
        if (t->targetHidden != 0) {
            t->rot[1] = t->rot[1] + periodically_recompute_target_heading_and_return_limited_turn_step_candidate(
                                        t, (SeePos *)t->goalPos, t->turnSpeed, 0xE38, 0);
        } else {
            t->rot[1] = t->rot[1] + periodically_recompute_target_heading_and_return_limited_turn_step_candidate(
                                        t, (SeePos *)t->goalPos, t->turnSpeed, 0x6AA4, t->unkC84);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_005A3200(t);
        }
        break;
    }
}
