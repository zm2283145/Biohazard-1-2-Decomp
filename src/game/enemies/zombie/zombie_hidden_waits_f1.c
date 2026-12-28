/* FILE 1 ONLY | game > enemies > zombie > zombie_hidden_waits_f1.c */
/* Zombie (type 1), File 1 only: action 5, where the zombie waits hidden (the hide-then functions, Zombie_WaitForRelease),
   reappears (Zombie_Reappear, Zombie_ShrinkAndRelocate), fades out (Zombie_FadeOutBody), or drops in
   (Zombie_DropOnFlag, Zombie_DropToFloor) once its enemy set releases it. */

#include "common.h"
#include "ver.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_ai.h"

Vec3 D_006E5680 = { 0.0f, 0.0f, 20.0f };

/* The enemy set's wait index selects the initial delay and the door delay. */
s16 D_006E5650[16] = {
    60, 55, 50, 45, 70, 70, 75, 80,
    60, 90, 90, 120, 120, 150, 150, 180,
};

/* Tells whether event flag id is set.
   File 1 only. */
static inline s32 EvFlag_IsSet(s32 id) {
    u8 flag = id;
    u32 word = gEventFlags[flag >> 5];

    return (word & (1U << (flag & 0x1F))) != 0;
}

s16 func_00346C50(const f32 *a, const f32 *b);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);

extern f32 gEnemySpeedsColumn1[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Enemy_UpdateChaseGoal(Thing *t, s32 restart);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 step);
s32 Zombie_CanChaseTarget(Thing *t);
s32 Zombie_ChooseActionByTargetHeight(Thing *t);
void Enemy_EnterState(Thing *t, s32 act, s32 step);
void Enemy_EndAction(Thing *t);

/* The wait at 0xC and the goal at 0xC44, which thing.h has as bytes. */
typedef struct {
    u8 pad0[0xC];
    s16 wait;
    u8 padE[VER(0xC44, 0xC44) - VER(0xE, 0xE)];
    f32 goal[3];
} ChaseView;
extern u8 gEnemySetTimer[];
typedef struct {
    s32 v;
    u8 pad[0x5C];
} Row60W;
extern Row60W D_0071A040[];
extern Row60W D_0071A044[];
extern Row60W D_0071A048[];
void Enemy_ForgetTargets(Thing *t);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
s32 Enemy_IsRunByThisMachine(Thing *t);
void Enemy_ResetColour(Thing *t);
extern u8 gFrameStep;
typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;
extern Row60 gEnemySetsReleased[];
extern Row60 gEnemySetsStartDelay[];
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;
extern Row60 D_0071A054[];
extern Row60 D_0071A073[];
extern Row60S D_0071A06E[];
void Enemy_SaveStateAndEndAction(Thing *t);

/* Moves the zombie five units toward a point on the ground plane, unless it is already close enough.
   File 1 only. */
void Zombie_StepTowardPoint(Thing *t, f32 *goal, f32 threshold) {
    f32 dx;
    f32 dz;
    s16 angle;

    dx = goal[0] - t->pos[0];
    dz = goal[2] - t->pos[2];
    if (!(Math_SafeSqrt(dx * dx + dz * dz) < threshold)) {
        angle = func_00346C50(t->pos, goal);
        t->pos[0] += 5.0f * func_003400C0(angle);
        t->pos[2] += 5.0f * func_00340100(angle);
    }
}

/* Chases its goal, turning toward it, then picks the next step of action 1 from whether it has a target and which
   way the slope runs; when its wait ends it picks what to do next.
   File 1 only. */
void Zombie_ChaseGoalThenChooseStep(Thing *t) {
    ChaseView *v = (ChaseView *)t;

    tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn1[t->speedRow * 3]);
    Enemy_UpdateChaseGoal(t, 1);
    Enemy_TurnTowardPoint(t, v->goal, t->turnSpeed / 4);
    if (v->wait <= 0) {
        if (Zombie_CanChaseTarget(t) != 0 &&
            Zombie_ChooseActionByTargetHeight(t) != 0) {
            return;
        }
    } else {
        if (--v->wait <= 0) {
            v->wait = 0;
        }
    }
    if (!(t->enemyFlags & 0x800)) {
        Enemy_EnterState(t, 1, 0);
    } else if (t->unkD45 == 1) {
        Enemy_EnterState(t, 1, 7);
    } else if (t->unkD45 == -1) {
        Enemy_EnterState(t, 1, 8);
    } else {
        if (--t->timer1 <= 0) {
            Enemy_EndAction(t);
        }
    }
}

s32 Enemy_FindNextRouteDoorPose(DrawObjFull *o, s8 *edge, s16 *frame, Vec3 *pos);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);
void Zombie_StartWander(Thing *t);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);

/* The route door pose at 0xD48 and the place it walks to at 0xD6C, which thing.h has as other fields. */
typedef struct {
    u8 pad0[ENM(0xD48)];
    Vec3 door;
    u8 padD54[0xD6C - 0xD54];
    Vec3 dest;
} RouteWalkView;

/* Walks to the next door of its route: finds the door's pose (none, back to walking), then every 60 frames heads
   straight for it when nothing blocks the way or else to the next route point, entering action 7 on arrival
   (step 0x12 of action 1 when a probe 120 units ahead finds the way blocked); with a target it wanders instead.
   File 1 only. */
void Zombie_WalkRouteToNextDoor(Thing *t) {
    RouteWalkView *v = (RouteWalkView *)t;
    Vec3 from;
    Vec3 to;
    s32 hit;
    f32 at[3];
    f32 normal[3];
    f32 off[3];
    f32 dx;
    f32 dz;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (!Enemy_FindNextRouteDoorPose((DrawObjFull *)t, &t->doorId, (s16 *)&t->standHeading, &v->door)) {
            Enemy_EnterState(t, 1, 0);
            break;
        }
        v->dest = v->door;
        Zombie_SetMotionBlend(t, 8, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->unkC37 = 1;
        break;
    case 1:
        t->act[2]++;
        t->timer1 = 60;
        from = *(Vec3 *)t->pos;
        to = v->dest;
        from.y += 20.0f;
        to.y += 20.0f;
        if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &hit) == 1) {
            t->nextNode = Nav_NextPoint(t->goalPos, &v->dest.x, t->pos);
            t->timer2 = 0;
        } else {
            t->goalPosVec = v->dest;
            t->timer2 = 1;
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        Enemy_TurnTowardPoint(t, t->goalPos, t->turnSpeed);
        dx = t->goalPos[0] - t->pos[0];
        dz = t->goalPos[2] - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            if (t->timer2 != 0) {
                Enemy_EnterState(t, 7, 0);
            } else {
                t->act[2] = 1;
            }
            break;
        }
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
            break;
        }
        if (--t->timer1 <= 0) {
            t->timer1 = 60;
            off[0] = 0.0f;
            off[1] = 110.0f;
            off[2] = 120.0f;
            if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, off, t->rot[1], at, normal) == 1) {
                Enemy_EnterState(t, 1, 0x12);
            }
        }
        break;
    case 3:
        return;
    }
}

/* The zombie shrinks out of sight, reappears at one of four places at full health and starts its first action.
   File 1 only. */
void Zombie_ShrinkAndRelocate(Thing *t) {
    f32 scale;
    CrowdPlace *place;

    gEnemySets[t->set].dead &= 0xF7;
    t->enemyFlags |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 5;
        Zombie_SetMotionBlend(t, 0x32, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        Enemy_ForgetTargets(t);
        break;
    case 1:
        t->act[2] = 5;
        Zombie_SetMotionBlend(t, 0x33, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        Enemy_ForgetTargets(t);
        break;
    case 5:
        t->scale[1] -= D_00239E78;
        if (t->scale[1] <= D_00239CCC) {
            t->act[2]++;
            t->visible = 0;
            t->hp = t->maxHp;
            scale = read_category_resource_float_at_bba_index(t);
            t->scale[2] = scale;
            t->scale[1] = scale;
            t->scale[0] = scale;
            place = D_006E3F30[0] + (random_number(1) & 3);
            *(Vec3 *)t->pos = *(Vec3 *)place->pos;
            t->timer0 = 2;
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 6:
        if (--t->timer0 < 0) {
            t->visible = 1;
            t->posture = 0;
            Enemy_EnterState(t, 1, 0);
        }
        break;
    }
}

/* Action 5, reappearing: waits at the stored place of its enemy set; when the room's owner allows it and its slot
   is free, it refills its health, shows itself and goes back to walking (action 1, step 0x18).
   File 1 only. */
void Zombie_Reappear(Thing *t) {
    t->enemyFlags |= 0x201;
    t->noHitTimer = 0xFF;
    gEnemySetsDead[t->set * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 0;
        t->visible = 0;
        Enemy_ForgetTargets(t);
        Zombie_SetMotionBlend(t, 0, 0);
        t->pos[0] = D_0071A040[t->set].v;
        t->pos[1] = D_0071A044[t->set].v;
        t->pos[2] = D_0071A048[t->set].v;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (Enemy_IsRunByThisMachine(t)) {
            if (gEnemySetTimer[t->set] == 0xFF) {
                gEnemySetsDead[t->set * 0x60] = 0;
                t->hp = t->maxHp;
                t->visible = 1;
                t->knockDown = 0;
                Enemy_EnterState(t, 1, 0x18);
            }
        }
        break;
    case 5:
        t->act[2] = 1;
        t->visible = 0;
        break;
    }
}

/* Action 5, fading out: starts its lying motion, counts 20 frames, then lowers its colour by 8 a frame until it is
   gone and hides it.
   File 1 only. */
void Zombie_FadeOutBody(Thing *t) {
    u8 c;

    t->moveFlags = 4;
    t->enemyFlags |= 0x201;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 8;
    gEnemySetsDead[t->set * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = 0x14;
        Enemy_ForgetTargets(t);
        Zombie_SetMotionBlend(t, 0x33, 0);
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++;
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        if (t->color[0] < 8) {
            t->color[0] = 0;
            t->act[2]++;
            t->visible = 0;
            Enemy_ResetColour(t);
        } else {
            t->color[0] -= 8;
        }
        c = t->color[0];
        t->color[2] = c;
        t->color[1] = c;
        t->color[3] = c;
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 3:
        t->visible = 0;
        break;
    case 5:
        t->act[2] = 3;
        t->visible = 0;
        Zombie_SetMotionBlend(t, 0x33, 0);
        break;
    }
}

/* Action 5, hidden wait: copies the values of its enemy set, stays hidden until the set is ready, waits the set's
   seconds, then saves its state and starts action 7, step 6 (the door).
   File 1 only. */
void Zombie_WaitThenEnterByDoor(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 0;
        t->visible = 0;
        D_0071A054[t->set].v = D_0071A073[t->set].v;
        D_0071A06E[t->set].v = gEnemySetsStartDelay[t->set].v % 8;
        Zombie_SetMotionBlend(t, 0, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        t->visible = 0;
        if (gEnemySetsReleased[t->set].v != 0) {
            t->act[2]++;
            secs = gEnemySetsStartDelay[t->set].v;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy_EnterState(t, 7, 6);
        }
        break;
    }
}

/* The zombie waits hidden at its set's place until the set releases it, then plays the motion of the door it stands
   at, or starts its first action.
   File 1 only. */
void Zombie_WaitForRelease(Thing *t) {
    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 0;
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(
            1, gEnemySets[t->set].unk43a, (struct DrawObjFull *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        Zombie_SetMotionBlend(t, 0x57, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 > 0) {
            return;
        }
        t->act[2]++;
        t->doorPending = 0;
        t->doorAction = 0;
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(
            1, gEnemySets[t->set].unk43a, (struct DrawObjFull *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        if (t->doorPending == 0) {
            return;
        }
        switch (t->doorAction) {
        case 1:
        case 3:
        case 5:
            Zombie_SetMotionBlend(t, 0x5B, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            return;
        case 2:
        case 4:
        case 6:
            Zombie_SetMotionBlend(t, 0x5C, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            return;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->noHitTimer = 0;
            Enemy_SaveStateAndEndAction(t);
        }
        return;
    }
}


/* The zombie holds the first frame of its motion until its enemy set is released, then plays it out and turns round.
   File 1 only. */
void Zombie_HoldUntilReleased(Thing *t) {
    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    /* File 1 sets them up again before looking at the step. */
    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 4;
        Zombie_SetMotionBlend(t, 0x3B, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->rot[1] += -0x8000;
            Zombie_SetMotion(t, 0, 0);
            Enemy_SaveStateAndEndAction(t);
        }
        break;
    }
}

/* Action 5, hidden wait: waits for its enemy set and the set's seconds, then plays two motions in view of the
   players and goes to action 4, step 0xC.
   File 1 only. */
void Zombie_WaitThenFallIn(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (gEnemySetsReleased[t->set].v != 0) {
            t->act[2]++;
            secs = gEnemySetsStartDelay[t->set].v;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        t->enemyFlags &= ~8;
        if (--t->timer1 <= 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x56, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 3:
        t->enemyFlags &= ~8;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x24, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 4:
        t->enemyFlags &= ~8;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            Enemy_EnterState(t, 4, 0xC);
        }
        break;
    }
}

/* The zombie plays its two leaving motions, waits for its set to release it, sets the event flag its parameters
   name and goes on to its next action.
   File 1 only. */
void Zombie_SetFlagAndLeave(Thing *t) {
    s32 id;
    u8 flag;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        Zombie_SetMotionBlend(t, 0x57, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x58, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, (u32)t->params[7] / 10.0f);
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 3:
        t->enemyFlags &= ~8;
        tick_actor_animation_tracks_candidate(t, (u32)t->params[7] / 10.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            id = t->params[5];
            if (id != 0) {
                flag = id;
                if (!EvFlag_IsSet(flag)) {
                    EvFlag_PutAsOurs(flag, 1);
                }
            }
            Zombie_SetMotionBlend(t, 0x68, 0);
        }
        break;
    case 4:
        t->act[2]++;
        /* fall through */
    case 5:
        t->enemyFlags &= ~8;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy_EnterState(
                t, 4, 0xC);
        }
        break;
    case 6:
        t->enemyFlags &= ~8;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy_EnterState(
                t, 4, 0xC);
        }
        break;
    }
}


/* Action 5, hidden wait: stays hidden until its enemy set is ready and the set's seconds pass, then shows itself
   and picks its next step for its kind.
   File 1 only. */
void Zombie_HideThenChooseStep(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 1;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        Zombie_SetMotionBlend(t, 1, 0);
        break;
    case 1:
        if (gEnemySetsReleased[t->set].v != 0) {
            t->act[2]++;
            t->visible = 1;
            secs = gEnemySetsStartDelay[t->set].v;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->timer1 = t->params[5] * 0xA;
            Zombie_SetMotionBlend(t, 8, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy_EndAction(t);
        }
        break;
    }
}

extern s16 D_006E5650[];

/* The byte at 0xD7A, which thing.h has as bytes: set when the zombie came through a door. */
typedef struct {
    u8 pad0[ENM(0xD7A)];
    u8 cameThrough;     /* 0xD7A */
} DoorEntryView;

void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 frame);

/* Comes out of a door: shows itself, sends its door (mode 1, the set's door) and stands at the door's place and
   heading; then by the door's action it climbs out (0x57, then 0x58 and 0x59 and walks for the set's D_006E5650
   wait), goes through it (0x1A and 0x29: runs the door's program for 30 frames, then walks 60), walks for the set's
   wait (7), or plays motion 5 until its wait runs out, then ends the action.
   File 1 only. */
void replay_roster_interaction_class_into_motion_wait_or_three_clip_chain(Thing *t) {
    DoorEntryView *z = (DoorEntryView *)t;

    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->moveFlags = 0x1F;
        t->noHitTimer = 0xFF;
        t->act[2]++;
        t->visible = 1;
        t->doorPending = 0;
        t->doorAction = 0;
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, D_0071A054[t->set].v, (DrawObjFull *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        if (t->doorPending == 0) {
            break;
        }
        switch (t->doorAction) {
        case 0:
            return;
        case 7:
            t->act[2] = 2;
            z->cameThrough = 1;
            t->timer1 = D_006E5650[D_0071A06E[t->set].v];
            Zombie_SetMotionBlend(t, 8, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            break;
        case 0x1A:
        case 0x29:
            t->act[2] = 3;
            z->cameThrough = 1;
            t->timer1 = 0x1E;
            Actor_StartDoorModelProgram(t, t->doorModel);
            Zombie_SetMotionBlend(t, 0, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            break;
        case 1:
        case 3:
        case 2:
        case 4:
        case 5:
        case 6:
        case 0x27:
        case 0x28:
            t->act[2] = 5;
            Zombie_SetMotionBlend(t, 0x57, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            break;
        }
        /* fall through: any other action plays motion 5 */
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (--t->timer1 <= 0) {
                Enemy_SaveStateAndEndAction(t);
                return;
            }
            Zombie_SetMotionFromFrame(t, 5, 0, 0.0f);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy_SaveStateAndEndAction(t);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->timer1 = 0x3C;
            Zombie_SetMotionBlend(t, 8, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy_SaveStateAndEndAction(t);
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x58, 0);
        }
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x59, 0);
        }
        break;
    case 7:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 2;
            t->timer1 = D_006E5650[D_0071A06E[t->set].v];
            Zombie_SetMotionBlend(t, 8, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    }
}
/* The slope step at 0xD7C, which thing.h has as bytes. */
typedef struct {
    u8 pad0[ENM(0xD7C)];
    u8 slopeStep;       /* 0xD7C: 0 flat, 1 uphill, 2 downhill */
} HiddenInclineView;

/* Waits 300 frames, then hides, sends its door (mode 2, the set's door less 0x10) and moves to its standing place and
   heading; shows itself there and walks (flat, uphill or downhill by the slope under it) for the set's D_006E5650
   wait, then ends the action.
   File 1 only. */
void Zombie_HideThenReturnToStandSpot(Thing *t) {
    HiddenInclineView *z = (HiddenInclineView *)t;

    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        if (++t->timer1 >= 300) {
            t->act[2]++;
            t->visible = 0;
            dispatch_interaction_update_mode_zero_through_five_adapter_candidate(2, (u8)(D_0071A054[t->set].v - 0x10), (DrawObjFull *)t);
            t->rot[1] = t->standHeading;
            *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        }
        break;
    case 1:
        t->act[2]++;
        t->visible = 1;
        t->noHitTimer = 0xFF;
        if (t->unkD45 == 1) {
            z->slopeStep = 1;
            Zombie_SetMotionBlend(t, 0xC, 0);
        } else if (t->unkD45 == -1) {
            z->slopeStep = 2;
            Zombie_SetMotionBlend(t, 0xE, 0);
        } else {
            z->slopeStep = 0;
            Zombie_SetMotionBlend(t, 8, 0);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->timer1 = D_006E5650[D_0071A06E[t->set].v];
        break;
    case 2:
        t->moveFlags = 0xC;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            t->noHitTimer = 0;
            Enemy_SaveStateAndEndAction(t);
            break;
        }
        switch (z->slopeStep) {
        case 0:
            if (t->unkD45 == 1) {
                z->slopeStep = 1;
                Zombie_SetMotionBlend(t, 0xC, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else if (t->unkD45 == -1) {
                z->slopeStep = 2;
                Zombie_SetMotionBlend(t, 0xE, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            }
            break;
        case 1:
            if (t->unkD45 == 0) {
                z->slopeStep = 0;
                Zombie_SetMotionBlend(t, 8, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else if (t->unkD45 == -1) {
                z->slopeStep = 2;
                Zombie_SetMotionBlend(t, 0xE, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            }
            break;
        case 2:
            if (t->unkD45 == 0) {
                z->slopeStep = 0;
                Zombie_SetMotionBlend(t, 8, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else if (t->unkD45 == 1) {
                z->slopeStep = 1;
                Zombie_SetMotionBlend(t, 0xC, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            }
            break;
        }
        break;
    }
}

/* Action 5, hidden wait: stays hidden until its enemy set is ready and the set's seconds pass, then plays its
   walking motion four cycles and goes to action 4, step 0xC.
   File 1 only. */
void Zombie_HideThenWalkIn(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (gEnemySetsReleased[t->set].v != 0) {
            t->act[2]++;
            secs = gEnemySetsStartDelay[t->set].v;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->timer1 = 4;
            t->visible = 1;
            Zombie_SetMotionBlend(t, 0xA, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (--t->timer1 <= 0) {
                Enemy_EnterState(t, 4, 0xC);
            }
        }
        break;
    }
}

/* Action 5, hidden wait: keeps it hidden until its enemy set is ready and the set's seconds pass, then shows it and
   picks its first step for its kind.
   File 1 only. */
void Zombie_HideThenShowAndChoose(Thing *t) {
    s16 secs;

    t->visible = 0;
    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        if (gEnemySetsReleased[t->set].v != 0) {
            t->act[2]++;
            secs = gEnemySetsStartDelay[t->set].v;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->visible = 1;
            Enemy_SaveStateAndEndAction(t);
        }
        break;
    }
}

/* Action 5, hidden wait: stays hidden until its enemy set is ready and the set's seconds pass, then plays its get-
   up motion and the one after it and goes to action 4, step 0xC.
   File 1 only. */
void Zombie_HideThenGetUp(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (gEnemySetsReleased[t->set].v != 0) {
            t->act[2]++;
            secs = gEnemySetsStartDelay[t->set].v;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->visible = 1;
            Zombie_SetMotionBlend(t, 0x36, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x68, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            Enemy_EnterState(t, 4, 0xC);
        }
        break;
    }
}

/* The zombie waits hidden for its set's delay, plays four motions in turn, sets the event flag its parameters name
   and goes on to its next action.
   File 1 only. */
void Zombie_RunMotionChain(Thing *t) {
    u8 flag;
    u32 word;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        t->unkC37 = 0;
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
        }
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->visible = 1;
            Zombie_SetMotionBlend(t, 0x36, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 8, 0);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x57, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            t->timer1 = t->params[6] * 60 / gFrameStep;
            Zombie_SetMotionBlend(t, 0x58, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 5:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            flag = t->params[5];
            word = gEventFlags[flag >> 5];
            if (!(word & (1U << (flag & 0x1F)))) {
                EvFlag_PutAsOurs(flag, 1);
            }
            Zombie_SetMotionBlend(t, 0x68, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 6:
        t->enemyFlags &= ~8;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            Enemy_ClearAndSendEvent(t, 0);
            Enemy_EnterState(
                t, 4, 0xC);
        }
        break;
    }
}


/* Action 5, hidden wait: stays hidden until its enemy set is ready, waits the set's seconds, shows it walking for a
   number of tenths of a second its parameters name, then saves its state and picks its first step for its kind.
   File 1 only. */
void Zombie_HideThenWalkForAWhile(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 1;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->posture = 0;
        Zombie_SetMotionBlend(t, 0, 0);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (gEnemySetsReleased[t->set].v != 0) {
            t->act[2]++;
            secs = gEnemySetsStartDelay[t->set].v;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->visible = 1;
            t->timer1 = t->params[5] * 0xA;
            Zombie_SetMotionBlend(t, 8, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy_SaveStateAndEndAction(t);
        }
        break;
    }
}

/* The zombie waits hidden until its set releases it, then walks to the route point its parameters name with one of
   four motions and hides again; a flag already set skips the walk.
   File 1 only. */
void Zombie_WalkToRoutePoint(Thing *t) {
    f32 dx;
    f32 dz;
    RouteMotions motions = D_0023AE18;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 1;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (t->params[5] != 0 && EvFlag_IsSet(t->params[5])) {
            t->act[2] = 2;
            break;
        }
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->visible = 1;
            Nav_GetNodePos((f32 *)t->goalPos, t->params[6]);
            Zombie_SetMotionBlend(t, motions.id[t->params[7] & 3], 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 1:
        Enemy_TurnTowardPoint(t, (f32 *)t->goalPos, t->turnSpeed);
        tick_actor_animation_tracks_candidate(t, 1.0f);
        dx = ((f32 *)t->goalPos)[0] - t->pos[0];
        dz = ((f32 *)t->goalPos)[2] - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            t->act[2]++;
        }
        break;
    case 2:
        t->visible = 0;
        break;
    }
}


/* The zombie waits hidden until its set releases it, then appears and waits for an event flag, which starts its
   fall; a flag already set skips all of it.
   File 1 only. */
void Zombie_DropOnFlag(Thing *t) {
    Vec3 step = D_006E5680;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 1;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2] = 4;
            break;
        }
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->visible = 1;
            Zombie_SetMotionBlend(t, 0x58, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x68, 0);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 2.5f);
        if (!(t->motionTracks[0].frame < 54.0f)) {
            t->act[2]++;
            t->timer1 = t->params[6] * 60 / gFrameStep;
            t->accel[1] = -8.0f;
        }
        break;
    case 3:
        t->pos[1] += t->accel[1];
        if (t->pos[1] <= (f32)-10000) {
            t->pos[1] = (f32)-10000;
        }
        t->accel[1] -= D_00239E70;
        if (t->accel[1] <= -300.0f) {
            t->accel[1] = -300.0f;
        }
        flvecRotY(&step.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += step.x;
        t->pos[2] += step.z;
        if (t->motionTracks[0].frame < 90.0f) {
            tick_actor_animation_tracks_candidate(t, D_00239E74);
        }
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->visible = 0;
        }
        break;
    case 4:
        t->visible = 0;
        break;
    }
}


/* The zombie waits hidden for an event flag and a delay, then drops to the floor and plays its landing motions; a
   flag already set skips all of it.
   File 1 only. */
void Zombie_DropToFloor(Thing *t) {
    f32 floor;
    u8 kind;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2] = 7;
            break;
        }
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->visible = 1;
            Zombie_SetMotionBlend(t, 0, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2]++;
            t->timer1 = t->params[6] * 60 / gFrameStep;
            Zombie_SetMotionBlend(t, 8, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x24, 0);
        }
        break;
    case 3:
        t->noFloor = 1;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->motionTracks[0].frame < 40.0f)) {
            t->act[2]++;
            t->accel[1] = -12.0f;
        }
        break;
    case 4:
        t->noFloor = 1;
        if (t->motionTracks[0].frame < 50.0f) {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        floor = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        t->pos[1] += t->accel[1];
        if (t->pos[1] <= floor) {
            t->act[2]++;
            t->pos[1] = floor;
        }
        t->accel[1] -= 4.5f;
        if (t->accel[1] <= -300.0f) {
            t->accel[1] = -300.0f;
        }
        break;
    case 5:
        t->noFloor = 0;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x33, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 6:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 7:
        t->visible = 0;
        break;
    }
}


/* Action 5, hidden wait: stays hidden until its enemy set is ready, waits the set's seconds, then starts its swipe
   (action 2, step 0xB).
   File 1 only. */
void Zombie_WaitThenAttackIn(Thing *t) {
    s16 secs;

    t->moveFlags = 0xD;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++;
    case 1:
        t->visible = 0;
        if (gEnemySetsReleased[t->set].v != 0) {
            t->act[2]++;
            secs = gEnemySetsStartDelay[t->set].v;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        if (--t->timer1 <= 0) {
            t->visible = 1;
            t->act[0] = 2;
            t->act[1] = 0xB;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}
