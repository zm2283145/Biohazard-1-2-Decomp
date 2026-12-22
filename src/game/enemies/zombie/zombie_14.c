/* BOTH GAMES | game > enemies > zombie > zombie_14.c */
/* Zombie (type 1). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "zombie_home.h"

void Enemy_EnterState(Thing *t, s32 act, s32 step);
s32 Zombie_CanChaseTarget(Thing *t);

void Zombie_SetWait(Thing *t);
void Enemy_SetEventCode(Thing *t, s32 a);

f32 Math_SafeSqrt(f32 x);

s32 Thing_Notices(f32 range, Thing *t, Thing *target, s32 flags, u8 kind);

#ifdef VERSION_F2
/* File 2's own name for this. */
#define Zombie_CanChaseTarget Zombie_CanAttackTarget
#endif

/* Chooses lunge, return-to-home, or distance-based pursuit after a reset. File 2 always takes step 0x13 in the
   target case, however near the target is.
   Both games. */
// src: BEHAVIOUR (category 6 home-circle action choice)
void Zombie_ChooseHomeAction(Thing *t) {
    Thing *target = t->target;
    f32 dx;
    f32 dz;
    f32 r;
    f32 dist;
    f32 targetDist;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (Zombie_CanChaseTarget(t) != 0 &&
        Thing_Notices(150.0f, t, target, 0x10000, t->unkD55) != 0) {
        Enemy_EnterState(t, 2, 0xC);
        return;
    }
    dx = (f32)D_006E5380[t->unkBA7].x - t->pos[0];
    dz = (f32)D_006E5380[t->unkBA7].z - t->pos[2];
    r = (f32)D_006E5380[t->unkBA7].radius;
    dist = Math_SafeSqrt(dx * dx + dz * dz);
    targetDist = t->unkBD4;
    if (!(r < dist)) {
        if (target != NULL && t->unkBF8[(u8)t->unkC25][t->unkC26] >= 4000) {
#ifdef VERSION_F2
            /* File 2 always takes step 0x13 here, however near the target */
            t->act[0] = 1;
            t->act[1] = 0x13;
#else
            if (targetDist > 150.0f) {
                t->act[0] = 1;
                t->act[1] = 0x13;
            } else {
                t->act[0] = 1;
                t->act[1] = 6;
            }
#endif
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
    } else {
        t->act[0] = 1;
        t->act[1] = 0x14;
    }
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}
