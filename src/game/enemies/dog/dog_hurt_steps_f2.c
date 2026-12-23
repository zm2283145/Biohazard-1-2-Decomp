/* FILE 2 ONLY | game > enemies > dog > dog_hurt_steps_f2.c */
/* Cerberus, the zombie dog (enemy type 2), File 2: going down after a hit (Dog_LieDownStepF2) and choosing what
   follows a hit (Dog_ChooseAfterHitF2). */

#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_update.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);
void Dog_StartDown(Thing *t);

void Dog_StartAction(Thing *t, s32 a, s32 b);

/* File 2: plays motion 0x23 with its flags set, then takes the exit that its health decides. The name is a guess.
   File 2 only. */
void Dog_LieDownStepF2(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->motion = -1;
        Dog_ChangeMotion(t, 0x23, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Dog_StartDown(t);
        }
        break;
    }
}

/* File 2's version of Dog_ChooseAfterHit. When its health has run out or its knock-down counter reaches 1000, it goes
   to action 3, step 3 (from step 2) or to action 4, step 3, and health below 0 becomes 0. Otherwise, with its target
   more than 300 units away it goes to action 1, step 4, and else it makes its usual choice.
   File 2 only. */
void Dog_ChooseAfterHitF2(Thing *t) {
    s16 hp = t->hp;

    if (hp <= 0 || t->knockDown >= 1000) {
        if (hp < 0) {
            t->hp = 0;
        }
        if (t->act[1] == 2) {
            Dog_StartAction(t, 3, 3);
        } else {
            Dog_StartAction(t, 4, 3);
        }
    } else {
        if (t->targetDist > 300.0f) {
            Dog_StartAction(t, 1, 4);
        } else {
            choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
        }
    }
}

void PointToPoint(f32 *out, f32 *a, f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
void Dog_StartJumpTimer(Thing *t, f32 height, f32 speed);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 player);
extern f32 D_00239E14;

/* File 2's copy of Dog_StepBallisticRecoil: knocked away from the one who hit it (0x1D, then 0x1E in the air) at 10 a
   frame, the speed kept at 0xD24, and down on landing.
   File 2 only. */
void Dog_StepBallisticRecoilF2(Thing *t) {
    Thing *hit = t->partner;
    f32 dir[3];
    f32 len;
    f32 dy;

    if (hit == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->noFloor = 1;
        t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)hit->kind);
        t->pos[1] = (*(Mat44 **)((u8 *)t->model + 0x828))->m[3][1];
        Dog_ChangeMotion(t, 0x1D, 0.0f);
        PointToPoint(dir, t->pos, hit->pos);
        dir[1] = 0.0f;
        len = flvecCalcLength(dir);
        if (len != 0.0f) {
            Vec3_Scale(dir, dir, 10.0f / len);
        } else {
            dir[0] = dir[2] = 0.0f;
        }
        *(Vec3 *)&FIELD(t, f32, 0xD24) = *(Vec3 *)dir;
        dy = t->pos[1] - t->floorY;
        if (dy == 0.0f) {
            dy = D_00239E14;
        }
        Dog_StartJumpTimer(t, dy, 0.0f);
        if (t->timer1 <= 0) {
            t->act[2]++;
            Dog_ChangeMotion(t, 0x1E, 0.0f);
        }
        break;
    case 1:
        t->noFloor = 1;
        FIELD(t, f32, 0xD28) -= t->accel[1];
        func_003404F0(t->pos, t->pos, &FIELD(t, f32, 0xD24));
        if (tick_actor_animation_tracks_candidate(t, 18.0f / (f32)t->timer1) > 0) {
            t->act[2]++;
            Dog_ChangeMotion(t, 0x1E, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->pos[1] = t->floorY;
            Dog_StartDown(t);
        }
        break;
    }
}

void Enemy_ForgetTargets(Thing *t);
s32 get_first_room_owner(u16 room);
extern u8 gEnemySetTimer[];
extern u8 D_0071A074[];
extern u8 gFrameStep;

/* File 2's copy of Dog_LieDownAndTwitch: lies down (motion 0x24, turned by the motion it fell with), twitching now
   and then (0x20) until its timer runs out, when it gets up (action 4, step 2). Dead (no time left) it stays down
   until its set's timer ends, and only the room's owner ends it, unless the set is of kind 2.
   File 2 only. */
void Dog_LieDownAndTwitchF2(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->motion == 0x1A) {
            t->rot[1] -= 0x4000;
        } else if (t->motion == 0x1E) {
            t->rot[1] += 0x16C1;
        } else if (t->motion == 0x15 || t->motion == 0x16) {
            t->rot[0] = -t->rot[0];
            t->rot[1] += -0x8000;
        }
        Dog_ChangeMotion(t, 0x24, 102.0f);
        Enemy_ForgetTargets(t);
        if (t->timer1 < 0) {
            t->act[2] = 2;
            t->hp = 0;
        }
        t->timer3 = ((random_number(1) % 30) + 30) / gFrameStep;
        break;
    case 1:
        if (--t->timer1 < 0) {
            Dog_StartAction(t, 4, 2);
        } else if (--t->timer3 < 0) {
            t->act[2] = 3;
            Dog_ChangeMotion(t, 0x20, 0.0f);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        if (--t->timer3 < 0) {
            t->act[2] = 4;
            Dog_ChangeMotion(t, 0x20, 0.0f);
        }
        if (D_0071A074[t->set * 0x60] != 2) {
            if (*(u8 *)0x4912BD == get_first_room_owner(FIELD(t, u16, 0x1E2))
                && gEnemySetTimer[t->set] == 0xFF) {
                Dog_StartAction(t, 4, 2);
            }
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 3:
    case 4:
        t->timer1--;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] -= 2;
            t->timer3 = ((random_number(1) % 120) + 60) / gFrameStep;
            Dog_ChangeMotion(t, 0x24, 102.0f);
        }
        break;
    case 5:
        t->act[2] = 2;
        Dog_ChangeMotion(t, 0x24, 102.0f);
        t->timer3 = ((random_number(1) % 120) + 60) / gFrameStep;
        break;
    }
}
