/* BOTH GAMES | game > enemies > zombie > zombie_steps.c */
/* Zombie (type 1), both games: the small steps of its actions that both games build the same way: waiting poses
   (Zombie_PauseStart, Zombie_HoldPoseStart, Zombie_LieStillStart), the walks to a point and home, the drop to the
   floor (Zombie_DropStart, Zombie_FallToFloor), the four ways of getting up (Zombie_GetUpPoseA to D), the waits for
   its enemy set (Zombie_WaitForSetThenGetUp and the others), the door entrances and the hit and down tests. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "script.h"
#include "options.h"
#include "job.h"
#include "savedtarget.h"

extern u8 gFrameStep;

typedef struct {
    s16 v;
    u8 pad[6];
} Rec8;

extern Rec8 D_006E5380[];
extern Rec8 D_006E5382[];
extern Rec8 D_006E5384[];

void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 frame);
u8 Enemy_PickIdleMotion(void);
void activate_actor_animation_track_banks(Thing *t);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
void Enemy_EndAction(Thing *t);

extern EnemySet gEnemySets[];

/* The actor's walk to a destination: its position, the next point on the way and the destination. */
typedef struct {
    u8 pad0[0x38];
    Vec3 pos;
    u8 pad1[VER(0xC44, 0xC60) - 0x44];
    Vec3 next;
    u8 pad2[VER(0xC9B, 0xCB7) - VER(0xC50, 0xC6C)];
    s8 node;
    u8 pad3[VER(0xD6C, 0xD84) - VER(0xC9C, 0xCB8)];
    Vec3 goal;
} DestView;

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);

typedef struct {
    f32 speed;
    f32 pad[2];
} ThingSpeed;

extern ThingSpeed gEnemySpeeds[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a);
void Zombie_StartWander(Thing *t);
void Enemy_SaveStateAndEndAction(Thing *t);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
s16 S16_ClampAbs(s16 v, s16 lim);
void Enemy_EnterState(
    Thing *t, s32 act, s32 step);

typedef struct {
    u8 pad0[0xA];
    u8 step;
} StepView;

typedef struct {
    u8 pad0[0xC];
    s16 timer;
} TimerView;
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 sound, s32 a);
extern void (*jtbl_006E5690[])(Thing *t);

extern u8 gEnemySetTimer[];
s32 Enemy_TurnYawLimited(Thing *t, s16 turn, s16 step);
void Zombie_SetSideSpeedFromFacing(Thing *t);
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
extern f32 gEnemySpeedsColumn2[][3];
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);
extern u32 gEventFlags[];
void EvFlag_PutAsOurs(s32 id, s32 on);

f32 Coll_GetFloorHeight(f32 *p, u8 *kind, s32 want);

extern void (*jtbl_006E4AF0[])(Thing *);
s32 Enemy_SwitchTargetToAttacker(Thing *t, u8 chance);
void Zombie_ChooseAfterGetUp(Thing *t);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Zombie_DecayPushes(Thing *t);

void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 code);
void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);

typedef struct {
    u16 v[2];
} IdList2;

extern IdList2 D_0023AE40;

s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, u16 *list);

#ifndef VERSION_F2
void Zombie_ChooseDoorStep();
void Zombie_HoldDoorAndStepToSpot();
void Zombie_OpenDoorAfterWait();
void Zombie_PlayHitMotion();
void Zombie_ReactByHitSide();
void Zombie_RecoverFromHit();
void Zombie_StandUp();
void Zombie_WaitAtDoor();
void Zombie_WaitAtDoorByStatus();
#endif
void Zombie_Flinch(Enemy *t);
void Zombie_GoThroughDoorStart(Enemy *t);
void Zombie_IdleWhenDone(Enemy *t);
void Zombie_LeaveByDoor();
void Zombie_LieForTenUpdates();
void Zombie_PlayFallBySide(Enemy *t);
void Zombie_StartDownMotion(Enemy *t);
void Zombie_StartDownMotionLate(Enemy *t);
void Zombie_StartSidestepWhenDone(Enemy *t);
void Zombie_WalkToDoorSpot();
#ifdef VERSION_F2
extern unsigned char Zombie_FallBySide[];
extern unsigned char Zombie_SubstepTryDoor[];
void Zombie_DoorRecheck();
void Zombie_DoorWaitStart();
void Zombie_OpenDoorWalkStart();
void Zombie_ThrownOff();
void f2_func_00682FC0();
void func_0067C5D0();
void func_0067C710();
void func_0067CD10();
void func_00682F30();
void func_00683030();
void func_006830A0();
void func_00683140();
#endif

#ifdef VERSION_F2
/* Zombie_MarkSetAndRunStep */
void (*jtbl_006E4AF0[10])(Enemy *) = {
    (void (*)(Enemy *))Zombie_Flinch, (void (*)(Enemy *))Zombie_PlayFallBySide, (void (*)(Enemy *))func_0067C5D0,
    (void (*)(Enemy *))func_0067C710, (void (*)(Enemy *))Zombie_FallBySide, (void (*)(Enemy *))Zombie_ThrownOff,
    (void (*)(Enemy *))func_0067CD10, (void (*)(Enemy *))Zombie_StartDownMotion,
    (void (*)(Enemy *))Zombie_LieForTenUpdates, (void (*)(Enemy *))Zombie_StartDownMotionLate,
};

/* Zombie_GoThroughDoor */
void (*jtbl_006E5690[14])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_GoThroughDoorStart, (void (*)(Enemy *t))Zombie_WalkToDoorSpot,
    (void (*)(Enemy *t))Zombie_SubstepTryDoor, (void (*)(Enemy *t))Zombie_OpenDoorWalkStart,
    (void (*)(Enemy *t))Zombie_LeaveByDoor, (void (*)(Enemy *t))Zombie_DoorWaitStart,
    (void (*)(Enemy *t))func_00682F30, (void (*)(Enemy *t))f2_func_00682FC0, (void (*)(Enemy *t))func_00683030,
    (void (*)(Enemy *t))func_006830A0, (void (*)(Enemy *t))Zombie_StartSidestepWhenDone,
    (void (*)(Enemy *t))func_00683140, (void (*)(Enemy *t))Zombie_IdleWhenDone,
    (void (*)(Enemy *t))Zombie_DoorRecheck,
};
#else
/* Zombie_MarkSetAndRunStep */
void (*jtbl_006E4AF0[9])(Enemy *) = {
    (void (*)(Enemy *))Zombie_Flinch, (void (*)(Enemy *))Zombie_PlayFallBySide,
    (void (*)(Enemy *))Zombie_RecoverFromHit, (void (*)(Enemy *))Zombie_ReactByHitSide,
    (void (*)(Enemy *))Zombie_StandUp, (void (*)(Enemy *))Zombie_PlayHitMotion,
    (void (*)(Enemy *))Zombie_StartDownMotion, (void (*)(Enemy *))Zombie_LieForTenUpdates,
    (void (*)(Enemy *))Zombie_StartDownMotionLate,
};

/* Zombie_GoThroughDoor */
void (*jtbl_006E5690[10])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_GoThroughDoorStart, (void (*)(Enemy *t))Zombie_WalkToDoorSpot,
    (void (*)(Enemy *t))Zombie_ChooseDoorStep, (void (*)(Enemy *t))Zombie_LeaveByDoor,
    (void (*)(Enemy *t))Zombie_WaitAtDoor, (void (*)(Enemy *t))Zombie_OpenDoorAfterWait,
    (void (*)(Enemy *t))Zombie_StartSidestepWhenDone, (void (*)(Enemy *t))Zombie_HoldDoorAndStepToSpot,
    (void (*)(Enemy *t))Zombie_IdleWhenDone, (void (*)(Enemy *t))Zombie_WaitAtDoorByStatus,
};
#endif

/* Local offsets rotated by the zombie's heading for a grab at its starting point. */
Vec3 D_006E5548 = { 0.0f, 0.0f, 30.0f };

/* Action 1, step 6, sub-step 0: starts a motion (picking it again unless its last step was 6) and a one-second wait.
   Both games. */
void Zombie_PauseStart(Thing *t) {
    t->act[2]++;
    if (t->prevAct[1] != 6) {
        t->pickup = Enemy_PickIdleMotion();
    }
    Zombie_SetMotionBlend(t, t->pickup, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
    t->timer0 = 0x3C / gFrameStep;
}

/* Action 1, step 9, sub-step 1: turns toward its target and, when the target is close, grabs at it (action 2, step
   5).
   Both games. */
void Zombie_ReachForTargetLoop(Thing *t) {
    Thing *target = t->target;

    if (t->targetDist < 150.0f && (t->enemyFlags & 0x800) && target != NULL && target->motionKind
 != 0x90) {
        Enemy_EnterState(t, 2, 5);
    } else {
        t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed);
    }
    tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
}

/* Action 1, step 0xB, sub-step 0: goes on to the next sub-step, sets its wait to its enemy set's seconds and plays
   the motion its action argument names.
   Both games. */
void Zombie_HoldPoseStart(Thing *t) {
    t->act[2]++;
    t->timer1 = (s16)gEnemySets[t->set].startDelay * 0x3C / gFrameStep;
    Zombie_SetMotionBlend(t, t->act[3], 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Action 1, step 0xB, sub-step 1: steps its motion and counts its wait down, then picks what to do next; goes on to
   sub-step 2 when a target is within 300 units.
   Both games. */
void Zombie_HoldPoseLoop(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->timer1 <= 0) {
        Enemy_SaveStateAndEndAction(t);
        return;
    }
    if ((t->enemyFlags & 0x800) && t->target != NULL && t->targetDist <= 300.0f) {
        t->act[2]++;
        t->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
    }
}

/* Action 1, step 0xC, sub-step 0: goes on to the next sub-step, sets a wait of 30 frames for each unit of its
   parameter and starts its lying motion at a random frame.
   Both games. */
void Zombie_LieStillStart(Thing *t) {
    t->act[2]++;
    t->posture = 6;
    t->timer1 = t->params[5] * 0x1E;
    Zombie_SetMotionFromFrame(t, VER(0x61, 0x2F), 0, (f32)(random_number(1) % 70));
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0xE, sub-step 0: checks whether the way to its goal is blocked, picks its next point and starts
   walking.
   Both games. */
void Zombie_GoToPointStart(Thing *t) {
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
    Zombie_SetMotionBlend(t, VER(8, 3), 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 1;
}

/* Action 1, step 0x14, sub-step 0: takes the home point of its enemy set as its goal and starts walking.
   Both games. */
void Zombie_ReturnHomeStart(Thing *t) {
    t->act[2]++;
    FIELD(t, f32, VER(0xD6C, 0xD84)) = D_006E5380[t->unkBA7].v;
    FIELD(t, f32, VER(0xD70, 0xD88)) = D_006E5382[t->unkBA7].v;
    FIELD(t, f32, VER(0xD74, 0xD8C)) = D_006E5384[t->unkBA7].v;
    Zombie_SetMotionBlend(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0x17, sub-step 1: heads for the current point of its route, turning toward it.
   Both games. */
void Zombie_FollowRouteLoop(Thing *t) {
    Enemy_UpdateRouteGoal(t, 1, (s8)t->unkB9D);
    Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), t->turnSpeed);
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Action 1, step 0x18, sub-step 0: shows the zombie where its enemy set places it and starts its idle motion.
   Both games. */
void Zombie_StandAtPlacementStart(Thing *t) {
    t->act[2]++;
    t->visible = 1;
    Zombie_SetMotionBlend(t, 0, 0);
    activate_actor_animation_track_banks(t);
    t->pos[0] = gEnemySets[t->set].pos[0];
    t->pos[1] = gEnemySets[t->set].pos[1];
    t->pos[2] = gEnemySets[t->set].pos[2];
}

/* Action 1, step 0x18, sub-step 1: steps its motion and counts its wait down; at zero it goes on to its attack
   (action 2, step 7) when a target is within 230 units.
   Both games. */
void Zombie_StandAtPlacementWait(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->timer1 <= 0) {
        t->timer1 = 0;
        if ((t->enemyFlags & 0x800) && t->target != NULL && t->targetDist <= 230.0f) {
            Enemy_EnterState(t, 2, 7);
        }
    }
}

/* Action 1, step 0x19, sub-step 0: goes on to the next sub-step and starts its lying motion.
   Both games. */
void Zombie_LieWaitStart(Thing *t) {
    t->act[2]++;
    Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0);
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0x19, sub-step 1: steps its motion and counts its wait down at each loop of it, then goes on when
   the wait runs out.
   Both games. */
void Zombie_LieWaitLoop(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->timer1 <= 0) {
            Enemy_SaveStateAndEndAction(t);
        }
    } else if (t->enemyFlags & 0x800) {
        t->act[2]++;
        t->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
    }
}

/* Action 1, step 0x19, sub-step 2: counts its wait down and, when it ends, picks what to do next or goes back to
   the previous sub-step.
   Both games. */
void Zombie_LieWaitRecheck(Thing *t) {
    if (--t->timer0 <= 0) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Action 1, step 0x1A, sub-step 0: goes on to the next sub-step, starts walking and heads for the current point of
   its route.
   Both games. */
void Zombie_SlowRouteWalkStart(Thing *t) {
    t->act[2]++;
    Zombie_SetMotionBlend(t, VER(0xA, 6), 0);
    activate_actor_animation_track_banks(t);
    Enemy_UpdateRouteGoal(t, 0, (s8)t->unkB9D);
}

/* Action 1, step 0x1A, sub-step 1: steps its motion while turning slowly toward its route goal, then picks what to
   do next when its wait ends.
   Both games. */
void Zombie_SlowRouteWalkLoop(Thing *t) {
    TimerView *v = (TimerView *)t;

    tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
    Enemy_UpdateRouteGoal(t, 1, (s8)t->unkB9D);
    Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), 0x40);
    if (--v->timer <= 0) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
            return;
        }
        t->act[2] = 1;
    }
}

/* Action 1, step 0x1D, sub-step 0: makes the route node nearest its target its goal and starts its motion, or picks
   what to do next when it has no target.
   Both games. */
void Zombie_GoToTargetNodeStart(Thing *t) {
    Thing *target = t->target;

    t->act[2]++;
    if (target == NULL) {
        Enemy_EndAction(t);
        return;
    }
    t->unk9A = t->timer0;
    Nav_GetNodePos(&FIELD(t, u8, VER(0xC44, 0xC60)), flGetHierarchySI(target->pos, 8));
    Zombie_SetMotionBlend(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0x1D: when its motion ends, picks what to do next.
   Both games. */
void Zombie_GoToTargetNodeFinish(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        Enemy_EndAction(t);
    }
}

/* Starts its idle motion, then starts the half-turn grab (action 2, step 6) once its flag is set.
   Both games. */
void Zombie_IdleThenHalfTurnGrab(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (t->enemyFlags & 0x800) {
            Enemy_EnterState(t, 2, 6);
        }
        break;
    }
}

/* Action 1, step 0x24, sub-step 1: steps its motion and counts its wait down, then goes on.
   Both games. */
void Zombie_LieForAWhileCountdown(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->timer1 <= 0) {
        if (t->enemyFlags & 0x800) {
            Enemy_EndAction(t);
        } else {
            Enemy_SaveStateAndEndAction(t);
        }
    }
}

/* Action 2 (grab): waits while it holds its target; when the target breaks free the zombie loses 10 health (but
   never its last), and when its wait runs out it lets go itself.
   Both games. */
void Zombie_WaitWhileHolding(Thing *t) {
    Thing *partner = t->target;
    u8 link = t->grabAnswer;

    if (link == 7) {
        t->act[2] = 5;
        t->hp -= 0xA;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        Zombie_SetMotionBlend(t, VER(0x4B, 0x27), 0);
        return;
    }
    if (link == 4) {
        t->act[2] = 5;
        t->hp -= 0xA;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        Zombie_SetMotionBlend(t, VER(0x4A, 0x26), 0);
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        if (--t->timer1 < 0) {
            t->act[2] = 5;
            partner->grabAnswer = 0x63;
            Zombie_SetMotionBlend(t, VER(0x4B, 0x27), 0);
        }
    }
}

/* Action 2, step 3, sub-step 0: goes on to the next sub-step, starts its turning motion and remembers its facing.
   Both games. */
void Zombie_TurnGrabStart(Thing *t) {
    t->act[2]++;
    t->parts[33] &= 0xFE;
    Zombie_SetMotionBlend(t, VER(0x3C, 0x19), 0);
    t->timer2 = t->targetAngle + t->rot[1];
    t->enemyFlags &= ~0x20;
}

/* Action 2, step 3: turns toward the heading it noted in fixed steps and, when it is there, goes on to the next
   sub-step.
   Both games. */
void Zombie_TurnGrabTurn(Thing *t) {
    t->unkC82 = 1;
    if (Enemy_TurnYawLimited(t, t->timer2 - t->rot[1], 0x800) != 0) {
        t->act[2]++;
    }
}

/* Action 2, step 3: steps its motion at a speed that depends on the zombie and, when it ends, picks what to do next.
   Both games. */
void Zombie_TurnGrabEnd(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

/* Action 2, step 6, sub-step 0: starts one of two turning motions, by whether its target is behind it.
   Both games. */
void Zombie_HalfTurnGrabStart(Thing *t) {
    s16 yaw;

    t->timer2 = t->targetAngle + t->rot[1];
    yaw = t->targetAngle;
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, VER(0x71, 0x40), 0);
    } else {
        t->act[2] += 3;
        Zombie_SetMotionBlend(t, VER(0x3D, 0x1C), 0);
    }
    t->grabAnswer = 0;
    t->parts[33] &= 0xFE;
    t->unkC37 = 1;
    t->enemyFlags &= ~0x20;
}

/* Action 2, step 7, sub-step 0: starts its approach to the place of its enemy set: arms a six second timer, raises
   its event flag if it is still down and sets the speeds that bring it to that place, shifted by a fixed offset
   turned to its heading, in 16 steps.
   Both games. */
void Zombie_HopToSetPlaceStart(Thing *t) {
    Vec3 offset;
    s32 id;
    s32 bit;
    u32 word;
    f32 dx;
    f32 dz;

    t->noHitTimer = 0xFF;
    t->act[2]++;
    t->timer2 = 0x168 / gFrameStep;
    id = t->params[3];
    bit = 1 << (id & 0x1F);
    word = gEventFlags[id >> 5];
    if (!(word & bit)) {
        EvFlag_PutAsOurs(id, 1);
    }
    offset = D_006E5548;
    flvecRotY(&offset.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
    dx = offset.x + gEnemySets[t->set].pos[0];
    dz = offset.z + gEnemySets[t->set].pos[2];
    dx -= t->pos[0];
    dz -= t->pos[2];
    t->unkCC = dx / 16.0f;
    t->unkD4 = dz / 16.0f;
    Zombie_SetMotionBlend(t, VER(0x6A, 0x39), 0);
}

/* Action 2, step 0xA, sub-step 0: starts a fall: goes on to the next sub-step with a downward speed of 12, plays
   its motion from frame 50 and shows the landing effect.
   Both games. */
void Zombie_DropStart(Thing *t) {
    t->act[2]++;
    t->unkD0 = -12.0f;
    Zombie_SetMotionFromFrame(t, VER(0x24, 0x35), 0, 50.0f);
    t->parts[33] &= 0xFE;
    attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x53, 1);
}

/* Action 2, step 0xA, sub-step 1: falls with its motion held, gaining 4.5 of speed each frame up to 300; when it
   reaches the floor it goes on to the next sub-step.
   Both games. */
void Zombie_FallToFloor(Thing *t) {
    u8 kind;
    f32 floor;
    f32 y;
    f32 vy;

    tick_actor_animation_tracks_candidate(t, 0.0f);
    floor = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
    vy = t->unkD0;
    y = t->pos[1] + vy;
    t->pos[1] = y;
    if (y <= floor) {
        t->act[2]++;
        t->pos[1] = floor;
        t->parts[33] |= 1;
    }
    vy = t->unkD0 - 4.5f;
    t->unkD0 = vy;
    if (vy <= -300.0f) {
        t->unkD0 = -300.0f;
    }
}

/* Action 2, step 0xA, sub-step 2: stops falling and steps its motion; when it ends it gets up (action 4, step 3).
   Both games. */
void Zombie_LandThenGetUp(Thing *t) {
    t->noFloor = 0;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        Enemy_EnterState(t, 4, 3);
    }
}

/* Marks its enemy set as in trouble (one status bit) and runs the function of its current sub-step.
   Both games. */
void Zombie_MarkSetAndRunStep(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    jtbl_006E4AF0[t->act[1]](t);
}

/* Action 3 (hit reaction), step 0: binds the zombie's cached target and plays the motion its action argument names,
   then picks what to do next when the motion ends.
   Both games. */
void Zombie_Flinch(Thing *t) {
    if (t->act[3] & 0x10) {
        gEnemySets[t->set].dead &= 0xEF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Enemy_SwitchTargetToAttacker(t, t->unkC24);
        Zombie_SetMotionBlend(t, (t->act[3] & 0xF) + VER(0x13, 7), t->act[3] >> 4);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Zombie_ChooseAfterGetUp(t);
        }
        break;
    }
}

/* Action 3 (hit reaction): binds the zombie's cached target and plays the fall motion for the side it was hit on,
   then picks what to do next.
   Both games. */
void Zombie_PlayFallBySide(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Enemy_SwitchTargetToAttacker(t, t->unkC24);
        if (t->hitWhere == 0) {
            Zombie_SetMotionBlend(t, VER(0x21, 0xB), 0);
            break;
        }
        Zombie_SetMotionBlend(t, VER(0x22, 0xC), 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Zombie_ChooseAfterGetUp(t);
        }
        break;
    }
}

/* Action 3: sets its recovery flags, plays its first falling motion, then goes down (action 4, step 8).
   Both games. */
void Zombie_StartDownMotion(Thing *t) {
    t->moveFlags = 0x24;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    gEnemySets[t->set].dead &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] |= 1;
        Zombie_SetMotionBlend(t, VER(0x25, 0x3E), 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy_EnterState(t, 4, 8);
        }
        break;
    }
}

/* Action 3: plays its second falling motion from frame 46, then goes down (action 4, step 9).
   Both games. */
void Zombie_StartDownMotionLate(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags = 4;
    gEnemySets[t->set].dead &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Zombie_SetMotionFromFrame(t, VER(0x4B, 0x27), 0, 46.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy_EnterState(t, 4, 9);
        }
        break;
    }
}

/* Action 4, step 0xD: gets up from its first lying pose: plays the motion, marks its enemy set ready to respawn and
   goes back to idling when the motion ends.
   Both games. */
void Zombie_GetUpPoseA(Thing *t) {
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 2;
        Zombie_SetMotion(t, VER(0x37, 0x15), 0);
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->posture = 0;
            Enemy_EnterState(t, 1, 0);
            break;
        }
        if (t->unkD45 != 0 && !(t->layers[0].frame <= VER(50.0f, 90.0f))) {
            Zombie_DecayPushes(t);
        }
        break;
    }
}

/* Action 4: gets up from its second lying pose: plays the motion, marks its enemy set ready to respawn and goes
   back to idling when the motion ends.
   Both games. */
void Zombie_GetUpPoseB(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 1;
        Zombie_SetMotionBlend(t, VER(0x52, 0x2E), 0);
        gEnemySetTimer[t->set] = 0xFF;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy_EnterState(t, 1, 0);
        }
        break;
    }
}

/* Action 4: gets up from its third lying pose: plays the motion, marks its enemy set ready to respawn and goes back
   to idling when the motion ends.
   Both games. */
void Zombie_GetUpPoseC(Thing *t) {
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 0;
        Zombie_SetMotionBlend(t, VER(0x38, 0x16), 0);
        gEnemySetTimer[t->set] = 0xFF;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy_EnterState(t, 1, 0);
        }
        break;
    }
}

/* Action 4: gets up from the pose its parameter names: plays the motion, marks its enemy set ready to respawn and
   goes back to idling when the motion ends.
   Both games. */
void Zombie_GetUpPoseD(Thing *t) {
    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 0;
        Zombie_SetMotionBlend(t, t->params[5] + VER(0x3A, 0x17), 0);
        gEnemySetTimer[t->set] = 0xFF;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy_EnterState(t, 1, 0);
        }
        break;
    }
}

/* Hides the zombie, moves it to sub-step 2 and starts its waiting motion.
   Both games. */
void Zombie_HideAndPlayWaitMotion(Thing *t) {
    t->act[2] = 2;
    t->visible = 0;
    Zombie_SetMotionBlend(t, VER(0x32, 0x12), 0);
}

/* Waits in its lying motion until its enemy set may start, then, after the set's seconds, gets up (action 4, step
   0xC).
   Both games. */
void Zombie_WaitForSetThenGetUp(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 1;
        Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0);
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->timer1 <= 0) {
            Enemy_EnterState(t, 4, 0xC);
        }
        break;
    }
}

/* Waits in its other lying motion until its enemy set may start, then, after the set's seconds, starts action 4,
   step 1.
   Both games. */
void Zombie_WaitForSetThenDown(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 1;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 2;
        Zombie_SetMotionBlend(t, VER(0x32, 0x12), 0);
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->timer1 <= 0) {
            Enemy_EnterState(t, 4, 1);
        }
        break;
    }
}

/* Waits in one of two lying motions (its parameter picks) until its enemy set may start, then, after the set's
   seconds, starts action 4, step 6.
   Both games. */
void Zombie_WaitForSetThenDownVariant(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->params[5] == 0) {
            t->posture = 3;
            Zombie_SetMotionBlend(t, VER(0x3A, 0x17), 0);
        } else {
            t->posture = 4;
            Zombie_SetMotionBlend(t, VER(0x3B, 0x18), 0);
        }
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->timer1 <= 0) {
            Enemy_EnterState(t, 4, 6);
        }
        break;
    }
}

/* Waits in its other lying motion until its enemy set may start, then, after the set's seconds, goes to action 1,
   step 9; it also tells the other players.
   Both games. */
void Zombie_WaitForSetThenWalk(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 1;
        Zombie_SetMotionBlend(t, VER(0x32, 0x12), 0);
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep;
            FIELD(t, s8, VER(0xC2B, 0xC48)) = 0xC;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->timer1 <= 0) {
            Enemy_EnterState(t, 1, 9);
        }
        break;
    }
}

/* Starts its lying motion and goes straight to lying in wait (action 1, step 0x1E); its later sub-steps wait for
   its enemy set and the set's seconds, then start the reaching grab (action 2, step 5).
   Both games. */
void Zombie_WaitForSetThenReach(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 1;
        Zombie_SetMotionBlend(t, VER(0x33, 0x13), 0);
        t->act[0] = 1;
        t->act[1] = 0x1E;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep;
            FIELD(t, s8, VER(0xC2B, 0xC48)) = 0xC;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->timer1 <= 0) {
            Enemy_EnterState(t, 2, 5);
        }
        break;
    }
}

/* Starts holding a pose (action 1, step 0xB): sets its movement flags and tells the other players.
   Both games. */
void Zombie_EnterHoldPose(Thing *t) {
    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    Enemy_ClearAndSendEvent(t, 0);
    t->act[0] = 1;
    t->act[1] = 0xB;
    t->act[2] = 0;
    t->act[3] = 0;
}

/* Shows the zombie, starts its walking motion and then holds it.
   Both games. */
void Zombie_ShowAndWalk(Thing *t) {
    StepView *v = (StepView *)t;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (v->step) {
    case 0:
        v->step++;
        t->visible = 1;
        Zombie_SetMotionBlend(t, VER(8, 3), 0);
        activate_actor_animation_track_banks(t);
        return;
    case 1:
        t->unkC82 = 1;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        return;
    }
}

/* Action 5, waiting step of a zombie that drops in: stays hidden until its enemy set may start, waits the set's
   seconds, then shows it dropping (action 2, step 0xA).
   Both games. */
void Zombie_WaitThenDropIn(Thing *t) {
    s16 delay;

    t->moveFlags = 0xD;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Zombie_SetMotionFromFrame(t, VER(0x24, 0x35), 0, 50.0f);
    case 1:
        t->visible = 0;
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2:
        if (--t->timer1 <= 0) {
            t->visible = 1;
            Enemy_EnterState(t, 2, 0xA);
        }
        break;
    }
}

/* Action 5, waiting step of a zombie that stands in view: plays its idle motion until its enemy set may start,
   waits the set's seconds, then starts action 1, step 0x21.
   Both games. */
void Zombie_StandThenStart(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        Zombie_SetMotionBlend(t, 0, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = delay * 0x3C / gFrameStep;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy_ClearAndSendEvent(t, 0);
            t->act[0] = 1;
            t->act[1] = 0x21;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Runs the function of its current sub-step while the zombie goes through a door.
   Both games. */
void Zombie_GoThroughDoor(Thing *t) {
    jtbl_006E5690[t->act[2]](t);
}

/* Sub-step 0 of going through a door: goes on to the next sub-step, sets a flag, starts a motion and clears a state
   byte.
   Both games. */
void Zombie_GoThroughDoorStart(Thing *t) {
    t->act[2]++;
    t->unkC82 = 1;
    Zombie_SetMotionBlend(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Action 7: when its motion ends, starts its next motion and sets its sideways speed.
   Both games. */
void Zombie_StartSidestepWhenDone(Thing *t) {
    t->moveFlags = 5;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->parts[33] &= 0xFE;
        Zombie_SetMotionBlend(t, VER(0x58, 0x33), 0);
        activate_actor_animation_track_banks(t);
        Zombie_SetSideSpeedFromFacing(t);
    }
}

/* Action 7: steps its motion and, when it ends, goes on to the next sub-step and starts its idle motion.
   Both games. */
void Zombie_IdleWhenDone(Thing *t) {
    t->moveFlags = 5;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0, 0);
    }
}

/* Steps its motion and hides the zombie when its countdown runs out.
   Both games. */
void Zombie_HideWhenTimerEnds(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (t->timer1 > 0) {
        if (--t->timer1 <= 0) {
            t->visible = 0;
        }
    }
}

/* Steps its motion and, when a countdown ends, starts walking its route (action 1, step 1).
   Both games. */
void Zombie_WaitThenFollowRoute(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->timer1 <= 0) {
        Enemy_EnterState(t, 1, 1);
    }
}

/* Action 7: goes on to the next sub-step, clears its stop flag and starts a motion with a wait.
   Both games. */
void Zombie_StartTimedMotion(Thing *t) {
    t->unkC82 = 1;
    t->act[2]++;
    t->parts[33] &= 0xFE;
    Zombie_SetMotionBlend(t, VER(0x58, 0x33), 0);
    activate_actor_animation_track_banks(t);
    t->timer2 = 0x3C;
}

/* Picks at random between lying and waiting (action 1, step 0x19) and walking its route slowly (step 0x1A), and
   tells the other players.
   Both games. */
void Zombie_ChooseLieOrSlowWalk(Thing *t) {
    if (random_number(1) & 1) {
        t->nextStep = 0x19;
    } else {
        t->nextStep = 0x1A;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}

/* Action 1, step 0xD, sub-step 0: gives a zombie that has a target a random wait of 0 to 7.
   Both games. */
void Zombie_RandomiseChaseWait(Thing *t) {
    if (t->target != NULL && t->act[2] == 0 && t->act[0] == 1) {
        switch (t->act[1]) {
        case 0xD:
            t->timer0 = random_number(1) & 7;
            break;
        }
    }
}

/* Picks one motion at random from a short list, or none.
   Both games. */
s32 Zombie_PickRandomMotion(Thing *t) {
    IdList2 list = D_0023AE40;
    s32 r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, list.v);

    if (r != 0) {
        r -= 0x6E;
    }
    return r;
}

/* Tells whether the zombie is answering a hit (action 3, step 0 or 1) that is stronger than the number given.
   File 1 only. */
s32 Zombie_IsHitStrongerThanStage(Thing *t) {
    u8 v;

    if (t->act[0] != 3) {
        return 0;
    }
    switch (t->act[1]) {
    case 0:
        v = 0;
        break;
    case 1:
        v = 1;
        break;
    default:
        return 0;
    }
    if (t->parts2[0] > v) {
        return 1;
    }
    return 0;
}

/* Tells whether the zombie is in a down step (action 4, step 0, 2, 0xA or 0xB).
   Both games. */
s32 Zombie_IsInDownedStep(Thing *t) {
    if (t->act[0] != 4) {
        return 0;
    }
    if (t->act[1] == 0) {
        return 1;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 0xA) {
        return 1;
    }
    return t->act[1] == 0xB;
}
