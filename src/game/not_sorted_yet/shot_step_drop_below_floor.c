/* BOTH GAMES | game > not sorted yet > shot_step_drop_below_floor.c */
/* GAME.BIN: actor turns and waits, effects and shots an actor makes, room points and the release of the NPC models. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "vu0.h"
#include "shot_pose.h"

void clear_pose_work_active_and_render_flags_then_return_pool_record(void *w);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void func_00548520(s32 owner, void *w, s32 a, s32 b, s32 c);

/* Launches a shot's pose effect by its owner's action, steps its velocity, and frees it once it drops below floor.
   Both games. */
void Shot_StepDropBelowFloor(LaunchPoseWork *e) {
    Enemy *o = e->owner;
    u8 floorKind;

    switch (e->step) {
    case 0:
        e->step++;
        if (o->act[0] == 2 && o->act[1] == 0) {
            Vec3 local = D_006D5628;
            flvecApplyMat33(e->vel, &local, &o->mtx);
        } else if (o->act[0] == 2 && o->act[1] == 2) {
            e->vel[2] = 0.0f;
            e->vel[1] = 0.0f;
            e->vel[0] = 0.0f;
        } else {
            e->step = 0xFF;
            e->flags115 |= 1;
            e->timer3 = 1;
            return;
        }
        e->acc[1] = gOptionsHalfRate[0] != 0 ? -1.0f : -0.5f;
        func_00548520((s32)o, e, 0, 0, 0);
        func_00548520((s32)o, e, 1, 0, 0);
    case 1:
        func_003404F0(e->pos, e->pos, e->vel);
        e->vel[1] += e->acc[1];
        e->floorY = Coll_GetFloorHeight(e->pos, &floorKind, 0xFF);
        if (e->pos[1] < e->floorY) {
            request_spatial_actor_sound_bank12(o, 9, 0);
            e->step++;
            e->flags115 |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(e);
        }
        break;
    }
}

#ifndef VERSION_F2
Vec3 D_006D5628 = { 0.0f, 2.0f, 15.0f };
#endif
