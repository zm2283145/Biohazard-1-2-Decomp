/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_saved_pose_f2.c */
/* The giant caterpillar (enemy type 10), File 2's own: the room-owner test, making the nearest route node its goal,
   and whether it can glide to the pose another machine sent. */
#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "object.h"
#include "savedtarget.h"
#include "gamedecl.h"
#include "vu0.h"
s32 Caterpillar_IsRoomOwner();
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(f32 *out, u8 node);
s32 test_cached_primary_state_is_one_or_five_candidate(void *o);

/* When node is positive and we have authority over the actor, looks up the group 2 route node nearest to it, keeps the
   node and its position as the actor's goal and sets its saved heading to -0x8000; returns 1 when it found one.
   File 2 only. */
s32 Caterpillar_SetGoalToNearestNode(ActorF2 *a, s32 node) {
    s32 id;

    if ((s8)node <= 0) {
        return 0;
    }
    if (!(Caterpillar_IsRoomOwner(a) & 0xFF)) {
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
   units and notes whether it is more than 200 away.
   File 2 only. */
s32 Caterpillar_MeasureSavedPoseDistance(SavedTargetThing *t) {
    f32 len;

    if (test_cached_primary_state_is_one_or_five_candidate(t) != 0) {
        Vec3_Sub(t->toTarget, t->savedPos, t->pos);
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
