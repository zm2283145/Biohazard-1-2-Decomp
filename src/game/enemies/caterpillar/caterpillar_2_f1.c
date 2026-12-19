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

s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */

s32 test_cached_primary_state_is_one_or_five_candidate(void *o);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);

/* Ticks the actor's animation; returns whether it ended, or for motion 3 whether the actor's wait ran out.
   File 1 only. */
s32 tick_animation_and_report_timer_expiry(DrawObjFull *o) {
    s16 n;

    if (o->unk1F2 == 3) {
        tick_actor_animation_tracks_candidate(o, 1.0f);
        n = o->timer1 - 1;
        o->timer1 = n;
        return n <= 0;
    }
    return (u8)tick_actor_animation_tracks_candidate(o, 1.0f);
}

/* Works out how far the actor is from the place its target was last seen and how far its heading is off the saved
   one; returns 0 when hasSaved is not 1 or 5 or the place is 500 or more units away, else 1.
   File 1 only. */
s32 prepare_pose_interpolation_delta(DrawObjFull *o) {
    SavedTargetThing *v = (SavedTargetThing *)o;
    f32 dist;

    if (test_cached_primary_state_is_one_or_five_candidate(o) != 0) {
        Vec3_Sub(v->toTarget, v->savedPos, o->pos);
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
