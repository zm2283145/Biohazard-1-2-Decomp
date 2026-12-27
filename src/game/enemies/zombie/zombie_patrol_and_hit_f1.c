/* FILE 1 ONLY | game > enemies > zombie > zombie_patrol_and_hit_f1.c */
/* Zombie (type 1), File 1 only: the patrol and route-walk loops (Zombie_PatrolLoop, Zombie_WalkRouteTurnTimer), the
   first sub-steps of the grabs (Zombie_GrabAStart), the recovery from a hit (Zombie_RecoverFromHit,
   Zombie_ReactByHitSide), the lying waits, the choice of its next step of action 1 (Zombie_ChooseWalkStepBySlope and
   others) and the door waits. */

#include "common.h"
#include "zombie_zone_f1.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "object.h"
#include "item.h"
#include "options.h"
#include "game.h"

typedef struct {
    f32 speed;
    u8 pad[8];
} ThingSpeed;

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[0x3];
    s16 timer;
    s16 mark;
} WalkView;

extern ThingSpeed gEnemySpeeds[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Enemy_SaveStateAndEndAction(Thing *t);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void Enemy_EnterState(Thing *t, s32 act, s32 step);
s32 Zombie_PickRandomMotion(Thing *t);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);

extern u8 D_0071A054[];
extern u8 D_0071A06E[];
extern s16 D_006E56E0[];

s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
void activate_actor_animation_track_banks(Thing *t);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(Thing *t, s32 first);

extern u8 D_0071A069[];

void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Enemy_ResetColour(Thing *t);

extern u8 gFrameStep;

void Zombie_StartWander(Thing *t);
void Enemy_EndAction(Thing *t);
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);
s32 Zombie_CanChaseTarget(Thing *t);
s32 Zombie_ChooseActionByTargetHeight(Thing *t);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
s16 func_00346C50(const f32 *a, const f32 *b);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);

typedef struct {
    u8 pad0[VER(0xC44, 0xC44)];
    f32 goal[3];
} GoalView;

/* The actor's walk to a destination: its position, the next point on the way and the destination. */
typedef struct {
    u8 pad0[0x38];
    Vec3 pos;
    u8 pad1[VER(0xC44, 0xC44) - VER(0x44, 0x44)];
    Vec3 next;
    u8 pad2[0xC9B - 0xC50];
    s8 node;
    u8 pad3[0xD6C - 0xC9C];
    Vec3 goal;
} DestView;

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);

typedef struct {
    u8 pad0[VER(0xC44, 0xC44)];
    Vec3 goal;
    u8 padC50[0xD6C - 0xC50];
    Vec3 home;
} HomeView;

extern u8 gEnemySetsReleased[];
extern u8 gEnemySetsStartDelay[];
s32 Thing_TakeCandidateTarget(Thing *t);
void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 a);
s32 Enemy_TurnYawLimited(Thing *t, s16 turn, s16 step);
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 frame);
s32 Enemy_HasNoHealthAndSetFlagged(Thing *t);
void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);

/* The part of an actor that selects its rectangle: a list number (negative for none) and the index in that list. */
typedef struct {
    u8 pad0[VER(0xBA7, 0xBA7)];
    u8 rectIndex; /* 0xBA7 */
    u8 padBA8[0xD79 - 0xBA8];
    s8 rectList;  /* 0xD79 */
} ActorRectRef;

typedef struct {
    u8 pad[VER(0xB98, 0xB98)];
    u8 route;
} RouteView;
extern u8 gEnemySets[];
void *lookup_record_route_sequence_for_type_bank_and_selector_candidate(void *rec);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(void *rec, void *seq);
void Enemy_PickRoutePoint(Vec3 *out, s32 node, s32 scen);
s32 Enemy_SetScenarioEventFlag(s32 a, s32 b);
void EnemySet_MoveThroughLinkAndTell(Thing *t, void *b, s32 c, s16 d);

XzRect D_006E4E90[5] = {
    { 7797, 12776, 8267, 13646 },
    { 7797, 12776, 8267, 13646 },
    { 7803, 12960, 8463, 13650 },
    { 7803, 12960, 8463, 13650 },
    { 7803, 12960, 8463, 13650 },
};

XzRect D_006E4EC0[5] = {
    { 9383, 13233, 9953, 13643 },
    { 9383, 13233, 9953, 13643 },
    { 9383, 13233, 9953, 13643 },
    { 9383, 13233, 9953, 13643 },
    { 9383, 13233, 9953, 13643 },
};

XzRect D_006E4EF0[5] = {
    { 7606, 12706, 8666, 13586 },
    { 7606, 12706, 8666, 13586 },
    { 7606, 12706, 8666, 13586 },
    { 7606, 12706, 8666, 13586 },
    { 7606, 12706, 8666, 13586 },
};

XzRect D_006E4F20[5] = {
    { 9422, 12329, 9852, 12749 },
    { 9422, 12329, 9852, 12749 },
    { 9422, 12329, 9852, 12749 },
    { 9422, 12329, 9852, 12749 },
    { 9422, 12329, 9852, 12749 },
};

XzRect D_006E4F50[5] = {
    { 7609, 12551, 8899, 13641 },
    { 7609, 12551, 8899, 13641 },
    { 7609, 12551, 8899, 13641 },
    { 7609, 12551, 8899, 13641 },
    { 7609, 12551, 8899, 13641 },
};

XzRect D_006E4F80[5] = {
    { 9050, 12913, 9500, 13253 },
    { 9050, 12913, 9500, 13253 },
    { 9050, 12913, 9500, 13253 },
    { 9050, 12913, 9500, 13253 },
    { 9050, 12913, 9500, 13253 },
};

XzRect D_006E4FB0[5] = {
    { 9280, 12397, 9960, 12887 },
    { 9280, 12397, 9960, 12887 },
    { 9280, 12397, 9960, 12887 },
    { 9280, 12397, 9960, 12887 },
    { 9280, 12397, 9960, 12887 },
};

XzRect D_006E4FE0[5] = {
    { 7558, 12396, 8748, 13456 },
    { 7558, 12396, 8748, 13456 },
    { 7558, 12396, 8748, 13456 },
    { 7558, 12396, 8748, 13456 },
    { 7558, 12396, 8748, 13456 },
};

XzRect D_006E5010[5] = {
    { 8153, 12303, 9053, 12943 },
    { 8153, 12303, 9053, 12943 },
    { 8736, 12501, 9296, 13641 },
    { 8736, 12501, 9296, 13641 },
    { 8736, 12501, 9296, 13641 },
};

XzRect *D_006E5040[] = {
    D_006E4E90, D_006E4EC0, D_006E4EF0, D_006E4F20, D_006E4F50,
    D_006E4F80, D_006E4FB0, D_006E4FE0, D_006E5010,
};

/* Action 1, step 0xA (patrol): turns toward its route goal while it walks and picks what to do next when its wait
   ends or it comes to a slope.
   File 1 only. */
void Zombie_PatrolLoop(Thing *t) {
    Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
    Enemy_TurnTowardPoint(t, (f32 *)t->unkC44, t->turnSpeed);
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->timer1 <= 0) {
        Enemy_SaveStateAndEndAction(t);
        return;
    }
    if (t->enemyFlags & 0x800) {
        t->act[2]++;
        return;
    }
    if (t->unkD45 == 1) {
        Enemy_EnterState(t, 1, 2);
    } else if (t->unkD45 == -1) {
        Enemy_EnterState(t, 1, 3);
    }
}

/* Action 1, step 0xA (patrol): turns toward its route goal while its patrol motion plays, then picks what to do
   next when it ends.
   File 1 only. */
void Zombie_PatrolRecheck(Thing *t) {
    Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
    Enemy_TurnTowardPoint(t, (f32 *)t->unkC44, t->turnSpeed);
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
            return;
        }
        t->act[2] = 2;
        return;
    }
    if (t->unkD45 == 1) {
        Enemy_EnterState(t, 1, 2);
    } else if (t->unkD45 == -1) {
        Enemy_EnterState(t, 1, 3);
    }
}

/* Action 1, step 0xE: when its motion ends, picks what to do next.
   File 1 only. */
void Zombie_GoToPointFinish(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        Enemy_EndAction(t);
    }
}

/* Action 1, step 0xF, sub-step 0: checks whether the way to its goal is blocked, picks its next point and starts
   one of two walking motions.
   File 1 only. */
void Zombie_GoSlopePlusStart(Thing *t) {
    DestView *v = (DestView *)t;
    s32 hit;
    Vec3 a;
    Vec3 b;

    t->act[2]++;
    a = v->pos;
    b = v->goal;
    a.y += 20.0f;
    b.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&a.x, &b.x, 0x20FFFF, 0, &hit) == 1) {
        v->node = Nav_NextPoint(&v->next, &v->goal, &v->pos);
    } else {
        v->next = v->goal;
    }
    if (t->unkC37 != 0) {
        Zombie_SetMotionBlend(t, 0xC, 0);
    } else {
        Zombie_SetMotionBlend(t, 0xB, 0);
    }
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0x10, sub-step 0: checks whether the way to its goal is blocked, picks its next point and starts
   one of two other walking motions.
   File 1 only. */
void Zombie_GoSlopeMinusStart(Thing *t) {
    DestView *v = (DestView *)t;
    s32 hit;
    Vec3 a;
    Vec3 b;

    t->act[2]++;
    a = v->pos;
    b = v->goal;
    a.y += 20.0f;
    b.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&a.x, &b.x, 0x20FFFF, 0, &hit) == 1) {
        v->node = Nav_NextPoint(&v->next, &v->goal, &v->pos);
    } else {
        v->next = v->goal;
    }
    if (t->unkC37 != 0) {
        Zombie_SetMotionBlend(t, 0xE, 0);
    } else {
        Zombie_SetMotionBlend(t, 0xD, 0);
    }
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0x12: plays its approach motion and probes ahead: with nothing there it starts the next motion,
   with something there it walks five units a frame toward the stored goal until it is within 40 units of it.
   File 1 only. */
void Zombie_ApproachObstacleProbe(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    f32 off[3];
    f32 dx;
    f32 dz;
    s16 yaw;

    if (tick_actor_animation_tracks_candidate(t, 1.0f) != 2 ||
        Zombie_CanChaseTarget(t) == 0 ||
        Zombie_ChooseActionByTargetHeight(t) == 0) {
        off[0] = 0.0f;
        off[1] = 110.0f;
        off[2] = 150.0f;
        if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, off, t->rot[1], hit, normal) != 1) {
            t->act[2]++;
            t->parts[33] |= 1;
            Zombie_SetMotionBlend(t, 0x59, 0);
            activate_actor_animation_track_banks(t);
        } else {
            dx = ((GoalView *)t)->goal[0] - t->pos[0];
            dz = ((GoalView *)t)->goal[2] - t->pos[2];
            if (!(Math_SafeSqrt(dx * dx + dz * dz) < 40.0f)) {
                yaw = func_00346C50(t->pos, ((GoalView *)t)->goal);
                t->pos[0] += 5.0f * func_003400C0(yaw);
                t->pos[2] += 5.0f * func_00340100(yaw);
            }
        }
    }
}

/* Action 1, step 0x12: when its motion ends, picks what to do next.
   File 1 only. */
void Zombie_ApproachObstacleFinish(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        Enemy_EndAction(t);
    }
}

/* Action 1, step 0x14: sets its home as its goal, steps its motion and turns toward it, and ends when it is there.
   File 1 only. */
void Zombie_ReturnHomeLoop(Thing *t) {
    HomeView *v = (HomeView *)t;
    f32 dx;
    f32 dz;

    v->goal = v->home;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    Enemy_TurnTowardPoint(t, &v->goal.x, t->turnSpeed);
    if (Zombie_CanChaseTarget(t) == 0 || Zombie_ChooseActionByTargetHeight(t) == 0) {
        dx = v->goal.x - t->pos[0];
        dz = v->goal.z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            Enemy_SaveStateAndEndAction(t);
        }
    }
}

/* Action 1, step 0x16: when its get-up motion ends, picks what to do next.
   File 1 only. */
void Zombie_ActAtMarkDone(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        Enemy_EndAction(t);
    }
}

/* Plays its lying motion and waits for a target to come near; then, after a wait, it gets up (action 4).
   File 1 only. */
void Zombie_LieUntilTargetNear(Thing *t) {
    f32 reach;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x33, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (t->enemyFlags & 0x800) {
            reach = 100.0f * (f32)(u32)t->params[5];
            if (reach < 100.0f) {
                reach = 100.0f;
            }
            if (t->targetDist <= reach) {
                t->act[2]++;
                t->timer1 = (t->params[6] * 0x3C) / gFrameStep;
                Enemy_ClearAndSendEvent(t, 0);
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->timer1 <= 0) {
            Enemy_EnterState(t, 4, 3);
        }
        break;
    }
}

/* Plays its other lying motion and waits for a target to come near; then, after a wait, it gets up (action 4).
   File 1 only. */
void Zombie_LieUntilTargetNearOtherPose(Thing *t) {
    f32 reach;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x32, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (t->enemyFlags & 0x800) {
            reach = 100.0f * (f32)(u32)t->params[5];
            if (reach < 100.0f) {
                reach = 100.0f;
            }
            if (t->targetDist <= reach) {
                t->act[2]++;
                t->timer1 = (t->params[6] * 0x3C) / gFrameStep;
                Enemy_ClearAndSendEvent(t, 0);
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->timer1 <= 0) {
            Enemy_EnterState(t, 4, 1);
        }
        break;
    }
}

/* Action 2, step 0, sub-step 0: sets a wait of one second and goes on to sub-step 1.
   File 1 only. */
void Zombie_GrabAStart(Thing *t) {
    t->act[2]++;
    t->timer2 = 60 / gFrameStep;
}

/* Action 2, step 6, sub-step 3: turns to its heading; when it touches a target it grabs it with its grab sound and
   starts the first or second kind of hold, and when its motion ends it goes on to action 1, step 6.
   File 1 only. */
void Zombie_HalfTurnGrabFace(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        Enemy_EnterState(t, 1, 6);
        return;
    }
    if (t->grabAnswer == 1) {
        if (Thing_TakeCandidateTarget(t) != 0) {
            request_spatial_actor_sound_bank12(t, 0xE, 0);
            if (FIELD(t, u8, VER(0xB1F, 0xB1F)) == 0) {
                Enemy_EnterState(t, 2, 0);
                return;
            }
            Enemy_EnterState(t, 2, 1);
        }
    } else if (Enemy_TurnYawLimited(t, t->timer2 - t->rot[1], 0x800) != 0) {
        t->act[2]++;
    }
}

/* Action 2, step 9, sub-step 4: when its motion ends, sets one of its part flags and picks what to do next for the
   kind of game being played.
   File 1 only. */
void Zombie_TurnAttackFinish(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->parts[33] |= 1;
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

/* Action 2, step 0xC, sub-step 4: when its motion ends (it plays at 1.5 times speed), sets one of its part flags
   and goes back to its start state.
   File 1 only. */
void Zombie_TurnSwipeEnd(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.5f) > 0) {
        t->parts[33] |= 1;
        Enemy_SaveStateAndEndAction(t);
    }
}

/* Action 2, step 0xB, sub-step 1: when its motion ends, sets one of its part flags and picks what to do next for
   the kind of game being played.
   File 1 only. */
void Zombie_SwipeFinish(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.5f) > 0) {
        t->parts[33] |= 1;
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

/* Action 3 (hit reaction): plays its recovery motion, then sends it to action 4 (down) by its health when the
   motion ends.
   File 1 only. */
void Zombie_RecoverFromHit(Thing *t) {

    t->enemyFlags |= 0x201;
    gEnemySetsDead[t->set * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Zombie_SetMotionFromFrame(t, 0x29, 0, 16.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (Enemy_HasNoHealthAndSetFlagged(t) != 0) {
                Enemy_EnterState(t, 4, 0xB);
                break;
            }
            Enemy_EnterState(t, 4, 2);
            break;
        }
        if (t->unkD45 != 0 && !(t->layers[0].frame <= 100.0f)) {
            Zombie_AlignPoseToSlope(t, 1);
        }
        break;
    }
}

/* Action 3 (hit reaction): plays the stagger motion for the side it was hit on, then the recovery motion, and sends
   it to action 4 (down) by its health.
   File 1 only. */
void Zombie_ReactByHitSide(Thing *t) {

    t->enemyFlags |= 0x201;
    gEnemySetsDead[t->set * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (FIELD(t, u8, VER(0xB1F, 0xB1F)) == 0) {
            Zombie_SetMotionBlend(t, 0x21, 0);
            break;
        }
        Zombie_SetMotionBlend(t, 0x22, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x29, 0);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (Enemy_HasNoHealthAndSetFlagged(t) != 0) {
                Enemy_EnterState(t, 4, 0xB);
                break;
            }
            Enemy_EnterState(t, 4, 2);
            break;
        }
        if (t->unkD45 != 0 && !(t->layers[0].frame <= 100.0f)) {
            Zombie_AlignPoseToSlope(t, 1);
        }
        break;
    }
}

/* A step that only ends the current action (see the end-action function in zombie_state.c).
   File 1 only. */
void Zombie_EndActionStep(Thing *t) {
    Enemy_EndAction(t);
}

/* Plays its lying motion, waits for its enemy set to become active and then for its timer, then starts walking
   (action 1, step 0x22).
   File 1 only. */
void Zombie_LieThenStart(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        Zombie_SetMotion(t, 0x33, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (gEnemySetsReleased[t->set * 0x60] != 0) {
            t->act[2]++;
            delay = gEnemySetsStartDelay[t->set * 0x60];
            t->timer1 = (delay * 0x3C) / gFrameStep;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->timer1 <= 0) {
            t->act[0] = 1;
            t->act[1] = 0x22;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Plays its other lying motion, waits for its enemy set to become active and then for its timer, then starts
   walking (action 1, step 0x23).
   File 1 only. */
void Zombie_LieThenStartOtherPose(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        Zombie_SetMotion(t, 0x32, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (gEnemySetsReleased[t->set * 0x60] != 0) {
            t->act[2]++;
            delay = gEnemySetsStartDelay[t->set * 0x60];
            t->timer1 = (delay * 0x3C) / gFrameStep;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->timer1 <= 0) {
            t->act[0] = 1;
            t->act[1] = 0x23;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Action 7 (door): steps its motion and, by the state of its door, starts waiting or the motion for what happened.
   File 1 only. */
void Zombie_WaitAtDoorByStatus(Thing *t) {
    t->moveFlags = 5;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u8)t->doorId)) {
    case 0:
    case 5:
        break;
    case 1:
    case 6:
        t->act[2] = 3;
        FIELD(t, s8, VER(0xD7A, 0xD7A)) = 1;
        t->timer1 = 0x78 / gFrameStep;
        t->noHitTimer = 0xFF;
        Zombie_SetMotionBlend(t, 8, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 2:
    case 3:
    case 4:
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x57, 0);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Action 7 (door): moves to a waiting step or a result step by the state of its door.
   File 1 only. */
void Zombie_EnterDoorStepByStatus(Thing *t) {

    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(D_0071A054[t->set * 0x60])) {
    case 1:
    case 6:
        t->act[2] = 1;
        t->shadow = 1;
        FIELD(t, s8, VER(0xD7A, 0xD7A)) = 1;
        t->timer1 = D_006E56E0[*(s16 *)(D_0071A06E + t->set * 0x60)];
        Zombie_SetMotionBlend(t, 8, 0);
        activate_actor_animation_track_banks(t);
        choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, D_0071A054[t->set * 0x60]);
        break;
    case 4:
        t->act[2] = 3;
        FIELD(t, s8, VER(0xD7A, 0xD7A)) = 1;
        t->timer1 = 0x1E;
        Actor_StartDoorModelProgram(t, (u8)t->doorModel);
        break;
    case 5:
        break;
    }
}

/* Action 7: steps its motion and counts a wait down; when it ends, goes to step 1 and starts its walking motion.
   File 1 only. */
void Zombie_WaitThenWalkOn(Thing *t) {

    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->timer1 <= 0) {
        t->act[2] = 1;
        t->shadow = 1;
        t->timer1 = D_006E56E0[*(s16 *)(D_0071A06E + t->set * 0x60)];
        Zombie_SetMotionBlend(t, 8, 0);
        activate_actor_animation_track_banks(t);
        choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, D_0071A054[t->set * 0x60]);
    }
}

/* Action 7: when its motion ends, goes on to the next sub-step and starts its idle motion.
   File 1 only. */
void Zombie_NextPhaseWhenDone(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0, 0);
    }
}

/* Plays its walking motion four times in view of the players, then gets up (action 4, step 0xC).
   File 1 only. */
void Zombie_ComeInFourCycles(Thing *t) {

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        Enemy_ClearAndSendEvent(t, 1);
        t->timer1 = 4;
        Zombie_SetMotion(t, 0xA, 0);
        activate_actor_animation_track_banks(t);
        if (t->unk4 == 1) {
            t->unkD58 = 0;
            D_0071A069[t->set * 0x60] = 0;
        }
        Enemy_ResetColour(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (--t->timer1 <= 0) {
                Enemy_EnterState(t, 4, 0xC);
            }
        }
        break;
    }
}

/* Picks its next step of action 1: walks up to something solid it finds 120 units ahead (step 0x12); otherwise at
   random idles (step 0) or walks, on a slope the slope step, on flat ground the plain route walk (step 1).
   File 1 only. */
void Zombie_ChooseWalkStepBySlope(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    Vec3 off;
    s8 slope;

    off.x = 0.0f;
    off.y = 110.0f;
    off.z = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, &off.x, t->rot[1], hit, normal) == 1) {
        Enemy_EnterState(t, 1, 0x12);
        return;
    }
    if (random_number(1) & 1) {
        t->nextStep = 0;
    } else {
        slope = t->unkD45;
        if (slope == 1) {
            t->nextStep = 2;
        } else if (slope == -1) {
            t->nextStep = 3;
        } else {
            t->nextStep = 1;
        }
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}

/* Starts following its route without stopping (action 1, step 0x17).
   File 1 only. */
void Zombie_EnterFollowRoute(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0x17;
}

/* Picks its first step of action 1 at random (or by its slope) and tells the other players.
   File 1 only. */
void Zombie_ChooseStepRandomly(Thing *t) {
    s8 slope;

    if (random_number(1) & 1) {
        t->nextStep = 0;
    } else {
        slope = t->unkD45;
        if (slope == 1) {
            t->nextStep = 2;
        } else if (slope == -1) {
            t->nextStep = 3;
        } else {
            t->nextStep = 1;
        }
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}

/* Picks its next step of action 1: walks up to something solid it finds 120 units ahead (step 0x12); otherwise at
   random idles (step 0) or walks, on a slope the slope step, on flat ground the patrol (step 0xA).
   File 1 only. */
void Zombie_ChoosePatrolStepBySlope(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    Vec3 off;
    s8 slope;

    off.x = 0.0f;
    off.y = 110.0f;
    off.z = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, &off.x, t->rot[1], hit, normal) == 1) {
        Enemy_EnterState(t, 1, 0x12);
        return;
    }
    if (random_number(1) & 1) {
        t->nextStep = 0;
    } else {
        slope = t->unkD45;
        if (slope == 1) {
            t->nextStep = 2;
        } else if (slope == -1) {
            t->nextStep = 3;
        } else {
            t->nextStep = 0xA;
        }
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}

/* Starts going for its target (action 1, step 4).
   File 1 only. */
void Zombie_EnterGoToTarget(Thing *t) {
    Enemy_EnterState(t, 1, 4);
}

/* Tells whether the thing stands inside the zone rectangle the zombie selected from the room's list; a zombie with
   none selected accepts everything.
   File 1 only. */
s32 Zombie_IsTargetInZone(ActorRectRef *a, Thing *t) {
    XzRect *r;
    f32 x0, z0, x1, z1;
    s32 list = a->rectList;

    if (list >= 0) {
        r = D_006E5040[(s8)list];
        /* match: the integer sum keeps the offset as the left operand of the addu; the cast re-extends the list byte */
        r = (XzRect *)((a->rectIndex << 3) + (u32)r);
        x0 = r->x0;
        z0 = r->z0;
        x1 = r->x1;
        z1 = r->z1;
        if (t->pos[0] < x0 || t->pos[0] > x1 || t->pos[2] < z0 || t->pos[2] > z1) {
            return 0;
        }
    }
    return 1;
}

/* Advances its route (marking its enemy set for kind 1), picks the first route point for the node, tells the other
   players a random door transition and goes to action 7, step 2.
   File 1 only. */
void Zombie_FinishRouteToDoor(Thing *t, s8 node, void *desc) {
    RouteView *v = (RouteView *)t;
    Vec3 pt;
    void *seq;

    if (FIELD(t, u8, 4) == 1) {
        Enemy_SetScenarioEventFlag(v->route, 1);
    }
    seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(gEnemySets + v->route * 0x60);
    if (seq != 0) {
        advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(gEnemySets + v->route * 0x60, seq);
    }
    Enemy_PickRoutePoint(&pt, node, FIELD(t, s8, 0x1E2));
    EnemySet_MoveThroughLinkAndTell(t, desc, 0x23, random_number(1) & 7);
    Enemy_EnterState(t, 7, 2);
}
