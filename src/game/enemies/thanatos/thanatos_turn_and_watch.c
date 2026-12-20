/* BOTH GAMES | game > enemies > thanatos > thanatos_turn_and_watch.c */
/* Thanatos Tyrant (type 43): turning to face its target and watching it. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "savedtarget.h"
#include "vu0.h"
#include "thanatos.h"

extern Thing *D_0023BFF4;

s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);

/* Plays motion 0x14 and watches the target: once it is far enough away and out of view, turns toward it until it is
   in view again.
   Both games. */
void Thanatos_TurnAndWatchTarget(Thing *t) {
    ThanatosHitView *v = (ThanatosHitView *)t;

    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        func_006C4300(t, 0x14, 0, 0.0f, 10.0f);
        v->waitTimer = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        func_006C4300(t, 0x14, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            func_006C4410(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (!(v->targetDist < (f32)D_0023B2A8[t->act[1]])) {
            if (Thing_IsInView(t, D_0023BFF4->pos, 0x1554) == 0) {
                t->act[3] = 1;
                Thanatos_SetTurnToPoint(t, (Vec3 *)D_0023BFF4->pos, D_0023B2B8[t->act[1]]);
            } else {
                t->act[3] = 99;
            }
        }
        break;
    case 1:
        if (Thing_IsInView(t, D_0023BFF4->pos, D_0023B2B0[t->act[1]]) != 0) {
            t->act[3]++;
        } else if (Thanatos_IsInStrikeFrames(t) != 0) {
            t->rot[1] += t->unk9A;
        }
        break;
    }
}
