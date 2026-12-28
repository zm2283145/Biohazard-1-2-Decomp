/* BOTH GAMES | game > enemies > zombie > zombie_chase_in_home_circle.c */
/* Zombie (type 1): the chase that keeps it inside its home circle (Zombie_ChaseInHomeCircle). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "zombie_home.h"

/* The script argument the chase tests. */
typedef struct {
    u8 pad0[VER(0xD62, 0xD7A)];
    s16 arg0;           /* 0xD62 / 0xD7A */
} ChaseArgView;

extern f32 gEnemySpeeds[][3];
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void Enemy_EndAction(Thing *t);
void Enemy_EnterState(Thing *t, s32 act, s32 step);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 step);

/* Zombie_ReturnHomeStart takes the first three fields as its goal.
   The last field is the radius used for the distance check in the horizontal plane. */
ZombieHomeCircle D_006E5380[8] = {
    { 14523, 300, 3434, 300 },
    { 14350, 300, 3639, 200 },
    { 13581, 300, 3420, 200 },
    { 14048, 300, 3412, 200 },
    { 13803, 300, 3506, 300 },
    { 13601, 300, 3736, 200 },
    { 13769, 300, 3906, 300 },
    { 14602, 300, 3761, 300 },
};

/* Chases the target while enforcing the variant's D_006E5380 home-circle radius. The script argument it
   tests sits at 0xD7A in File 2, which tests it against 2, not 5.
   Both games. */
// src: BEHAVIOUR (action 1, step 0x13 home-limited chase)
void Zombie_ChaseInHomeCircle(Thing *t) {
    ChaseArgView *v = (ChaseArgView *)t;
    s8 anim;
    f32 dx;
    f32 dz;
    f32 r;
    f32 dist;
    s16 halfSight;

    anim = tick_actor_animation_tracks_candidate((DrawObjFull *)t, t->unkC40 * gEnemySpeeds[t->speedRow][1]);
    Enemy_UpdateChaseGoal(t, 1);
    Enemy_TurnTowardPoint(t, t->goalPos, t->turnSpeed);
    dx = (f32)D_006E5380[t->unkBA7].x - t->pos[0];
    dz = (f32)D_006E5380[t->unkBA7].z - t->pos[2];
    r = (f32)D_006E5380[t->unkBA7].radius;
    dist = Math_SafeSqrt(dx * dx + dz * dz);
    halfSight = (u32)t->sightAngle >> 1;
    if (t->targetAngle >= -halfSight && t->targetAngle <= halfSight && t->targetDist < 100.0f) {
        Enemy_EndAction(t);
        return;
    }
    if (!(t->enemyFlags & 0x800)) {
        if (v->arg0 != VER(5, 2)) {
            Enemy_EnterState(t, 1, 5);
        } else {
            Enemy_EndAction(t);
        }
    } else if (dist > r) {
        if (v->arg0 != VER(5, 2)) {
            Enemy_EnterState(t, 1, 5);
        } else {
            Enemy_EndAction(t);
        }
    } else if (anim == 1 && --t->timer1 <= 0) {
        Enemy_EndAction(t);
    }
}

typedef struct {
    u8 pad0[ENM_VER(0xBA0, 0xBB8)];
    u8 nextStep;
} ZombieHomeStepView;

void Zombie_SetWait(Thing *t);
void Enemy_SetEventCode(Thing *t, s32 a);

/* Picks its next step by how far it is from home (D_006E5380): idling (step 0) inside its home circle, or returning
   home (step 0x14) outside it.
   Both games. */
void Zombie_ChooseStateByHomeDistance(Thing *t) {
    ZombieHomeStepView *v = (ZombieHomeStepView *)t;
    u8 k = t->unkBA7;
    f32 dx = D_006E5380[k].x;
    f32 dz = D_006E5380[k].z;
    f32 radius = D_006E5380[k].radius;

    dx -= t->pos[0];
    dz -= t->pos[2];
    if (!(radius < Math_SafeSqrt(dx * dx + dz * dz))) {
        v->nextStep = 0;
    } else {
        v->nextStep = 0x14;
    }
    t->act[0] = 1;
    t->act[1] = v->nextStep;
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}
