/* FILE 2 ONLY | game > enemies > giant spider > giant_spider_walk_and_die_f2.c */
/* Giant spider (type 7), File 2: walking about, chasing, flinching and dying. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "vu0.h"

/* The spider's own fields, which thing.h does not have yet or has in another place for File 2. */
typedef struct {
    u8 thing[0xC0];
    f32 vel[3];              /* 0xC0: how far it moved this frame */
    u8 padCC[0x16C - 0xCC];
    u8 unk16C;               /* 0x16C */
    u8 pad16D[0xBD4 - 0x16D];
    f32 stopRange;           /* 0xBD4: the distance at which it stops chasing (File 1's unkBBC) */
    u8 padBD8[0xC60 - 0xBD8];
    f32 route[3];            /* 0xC60: the route point it heads for: thing.h's unkC44 */
    u8 padC6C[0xD30 - 0xC6C];
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to the surface it holds on to */
} GiantSpider;

typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} SpeedRow;

extern u8 gFrameStep; /* frames per game frame */
extern s32 gNavNodeCount; /* how many route points the room has */
extern SpeedRow gEnemySpeeds[];
extern EnemySet gEnemySets[];

void activate_actor_animation_track_banks(Thing *t);
void GiantSpider_ChooseAction(Thing *t);
void GiantSpider_StartRandomIdle(Thing *t);
u16 random_number(s32 n);
void func_340310(s32 x, s32 y, s32 z, f32 *m);
s32 func_00346C50(const f32 *a, const f32 *b);
s32 get_first_room_owner(u16 room);
void Enemy_UpdateChaseGoal(Thing *t, s32 restart);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
s16 S16_ClampAbs(s16 v, s16 limit);
void GiantSpider_StartAction(Thing *t, s32 act, s32 step);
void GiantSpider_StartDownAfterHit(Thing *t);
void GiantSpider_PlayMotion(Thing *t, s32 motion, f32 start);
s32 GiantSpider_SteerOffSurface(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

/* match: the identity wrapper keeps the compiler's operand order of the vertical and depth position adds.
   File 2 only. */
static inline f32 IdF32(f32 v) {
    return v;
}

/* Action 1, step 1: walks about along the room's route points, steering clear of walls, until its wait is over (then it
   picks a new step) or it sees a target. Without route points it walks on, and a wall close by makes it turn (step
   2).
   File 2 only. */
void GiantSpider_WalkAboutStep(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        if (gNavNodeCount > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 1) {
                Enemy_UpdateRouteGoal(t, 0, t->unkB9D);
            } else {
                Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
            }
        } else {
            *(s16 *)t->unkC = 10 / gFrameStep;
        }
        break;
    case 1:
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left < 0) {
            GiantSpider_StartRandomIdle(t);
        } else if (t->timer3 == 0 && Thing_PickTarget(t, 250) != 0) {
            GiantSpider_ChooseAction(t);
        } else if (gNavNodeCount > 0) {
            if ((s8)GiantSpider_SteerOffSurface(t) == 0) {
                Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
                t->rot[1] += S16_ClampAbs((s16)func_00346C50(t->pos, ((GiantSpider *)t)->route) - t->rot[1], 0x16C);
            }
        } else if (t->posture == 0 && --*(s16 *)t->unkC < 0 && ((GiantSpider *)t)->unk16C != 0) {
            GiantSpider_StartAction(t, 1, 2);
        } else {
            GiantSpider_SteerOffSurface(t);
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
        break;
    }
}

/* Action 1, step 4: chases its target, along the room's route points when there are any, steering clear of walls. Picks
   its next action when its wait is over or the target is near enough.
   File 2 only. */
void GiantSpider_ChaseStep(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        if (gNavNodeCount > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 4) {
                Enemy_UpdateChaseGoal(t, 0);
            } else {
                Enemy_UpdateChaseGoal(t, 1);
            }
        }
        break;
    case 1:
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left < 0) {
            GiantSpider_ChooseAction(t);
        } else if (t->targetDist < ((GiantSpider *)t)->stopRange) {
            GiantSpider_ChooseAction(t);
        } else if ((s8)GiantSpider_SteerOffSurface(t) == 0) {
            if (gNavNodeCount > 0) {
                t->rot[1] += S16_ClampAbs((s16)func_00346C50(t->pos, ((GiantSpider *)t)->route) - t->rot[1], 0x16C);
                Enemy_UpdateChaseGoal(t, 1);
            } else {
                t->rot[1] += S16_ClampAbs(t->targetAngle, 0x16C);
            }
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
        break;
    }
}

/* Action 3, step 0: flinches from a hit (motion 0xD). Then without health it goes down; with it, it attacks (action 2,
   step 1) one time in 3 when it stands on the floor, the target is ahead, and our machine runs its room, or picks its
   next action.
   File 2 only. */
void GiantSpider_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 0xD, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                GiantSpider_StartDownAfterHit(t);
            } else if (gGame.playerNo == get_first_room_owner(t->scenario)
                       && t->posture == 0 && t->targetAngle < 0x2000 && t->targetAngle > -0x2000
                       && random_number(1) % 3 == 0) {
                GiantSpider_StartAction(t, 2, 1);
            } else {
                GiantSpider_ChooseAction(t);
            }
        }
        break;
    }
}

/* Action 4, step 2: dies: plays motion 0x13, then stays in motion 0x15. From act[2] 5 it lies there at once.
   File 2 only. */
void GiantSpider_DieStep(Thing *t) {
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x301;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        GiantSpider_PlayMotion(t, 0x13, 0.0f);
        gEnemySets[t->set].dead = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            GiantSpider_PlayMotion(t, 0x15, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        GiantSpider_PlayMotion(t, 0x15, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Action 4, step 5: dies: plays motion 0x12, then stays in motion 0x14. From act[2] 5 it lies there at once.
   File 2 only. */
void GiantSpider_DieOtherSideStep(Thing *t) {
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x301;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        GiantSpider_PlayMotion(t, 0x12, 0.0f);
        gEnemySets[t->set].dead = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            GiantSpider_PlayMotion(t, 0x14, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        GiantSpider_PlayMotion(t, 0x14, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Moves the spider by its motion's movement this frame, turned and scaled as the spider is, and tilted with the wall or
   ceiling it holds on to.
   File 2 only. */
void GiantSpider_ApplyMotionMovement(Thing *t) {
    GiantSpider *spider = (GiantSpider *)t;
    f32 rot[16];
    f32 quat[16];
    f32 scale[16];

    if (t->posture == 0) {
        flmatInit(rot);
        func_340310(t->rot[0], t->rot[1], t->rot[2], rot);
    } else if (t->act[0] == 1 && t->act[1] == 7) {
        flmatCopy(rot, t->mtx);
    } else if (t->posture == 1) {
        flmatInit(rot);
        func_340310(t->rot[0], t->rot[1], t->rot[2], rot);
        flQuatCnv(spider->tilt, quat);
        flmatMul33_2(rot, quat);
    } else if (t->posture == 2) {
        flmatInit(rot);
        func_340310(t->rot[0], t->rot[1], t->rot[2], rot);
        flQuatCnv(spider->tilt, quat);
        flmatMul33_2(rot, quat);
    }
    if (!(t->moveFlags & 8)) {
        flmatMakeScale(scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul33_2(rot, scale);
    }
    t->moveFlags &= ~8;
    flvecApplyMat33(spider->vel, t->rootMove, rot);
    spider->vel[0] *= t->moveScale;
    spider->vel[1] *= t->moveScale;
    spider->vel[2] *= t->moveScale;
    t->pos[0] += spider->vel[0];
    t->pos[1] = IdF32(t->pos[1] + spider->vel[1]);
    t->pos[2] = IdF32(t->pos[2] + spider->vel[2]);
}
