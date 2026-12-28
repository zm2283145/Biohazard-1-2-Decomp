/* FILE 1 ONLY | game > enemies > zombie > zombie_chase_and_grab_hold_f1.c */
/* Zombie (type 1), File 1 only: the chase loops, the walks to a point or mark, how a grab holds its target
   (Zombie_GrabAWaitForHold, Zombie_GrabAHoldClose and their B and C twins), the bite effect (Zombie_ShowBiteEffect),
   the death step (Zombie_StepBackAndDie) and the choice of the next action by kind (Zombie_ChooseActionKind4,
   Zombie_ChooseActionKind5). */

#include "common.h"
#include "zombie_script_f1.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"

typedef struct {
    f32 speed;
    f32 mult;
    f32 pad;
} ThingSpeed;

extern ThingSpeed gEnemySpeeds[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a);
void Enemy_EndAction(Thing *t);
void Enemy_EnterState(Thing *t, s32 act, s32 step);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
s32 Zombie_CanChaseTarget(Thing *t);
s32 Zombie_ChooseActionByTargetHeight(Thing *t);

extern u8 gEnemySetsDead[];
extern u8 gEnemySetTimer[];
typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;
extern Row60S D_0071A04E[];
extern u8 gFrameStep;
void Enemy_ForgetTargets(Thing *t);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);
s32 Enemy_IsRunByThisMachine(Thing *t);
s16 Enemy_ScaleDifficultyWait(Thing *t, u8 a);
u16 random_number(s32 n);
extern u8 gFrameStep;

typedef struct {
    u8 pad[VER(0xC44, 0xC44)];
    f32 x;
    f32 y;
    f32 z;
} DestView;

typedef struct {
    u8 pad[VER(0xD6C, 0xD6C)];
    f32 x;
    f32 y;
    f32 z;
} RegionView;

typedef struct {
    u8 pad[VER(0xD48, 0xD48)];
    f32 x;
    f32 y;
    f32 z;
} GoalView;

extern f32 D_00239D80;
f32 Math_SafeSqrt(f32 x);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
s32 Enemy_TurnYawLimited(Thing *t, s16 turn, s16 step);
s16 func_00346C50(const f32 *a, const f32 *b);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
void Zombie_StepTowardPoint(Thing *t, f32 *goal, f32 threshold);
void Thing_RotateVector(Thing *t, f32 *in, f32 *out, s32 flip);
void emit_type_one_visual_effect_from_world_position_and_euler_halves_candidate(f32 *pos, s16 *angles);

extern f32 kTwoPi;


void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
void Vec3_Sub();
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);



void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, u8 motion);


typedef struct {
    u8 pad[0xC];
    s16 count;
} CountView;


s32 Thing_GetTargetAngle(Thing *t, DrawObjFull *other);
extern Vec3 D_006E5568;
typedef struct {
    s32 v;
    u8 pad[0x5C];
} I60;
extern I60 D_0071A040[];
extern I60 D_0071A048[];

typedef struct {
    u8 pad0[0x10];
    s16 publishTimer;
    u8 pad12[0x115 - 0x12];
    u8 unk115;
    u8 pad116[0xAB8 - 0x116];
    u8 unkAB8;
    u8 unkAB9;
    u8 padABA[0xAC8 - 0xABA];
    s32 heading;
    u8 padACC[VER(0xB98, 0xB98) - VER(0xACC, 0xACC)];
    u8 slot;
    u8 padB99[0xC82 - 0xB99];
    s8 unkC82;
    u8 padC83[0xD48 - 0xC83];
    f32 anchor[3];
} PoseActor;

typedef struct {
    u8 pad[0x60];
} PlayerRow;

extern PlayerRow D_0071A054[];
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 a, s32 b, Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);

typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60B;

extern Row60B D_0071A069[];
s32 Thing_Notices(f32 range, Thing *t, Thing *target, s32 flags, u8 kind);
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Enemy_ResetColour(Thing *t);
void Enemy_SaveStateAndEndAction(Thing *t);
extern u16 gOptionsScenario[];
extern EnemySet gEnemySets[];
void EvFlag_PutAsOurs(s32 id, s32 on);

Vec3 D_006E5460 = { 0.0f, 0.0f, -35.0f };

Vec3 D_006E5470 = { 0.0f, 0.0f, -14.0f };

/* Grab B */
Vec3 D_006E5490 = { 0.0f, 0.0f, -85.0f };

Vec3 D_006E54C0 = { 0.0f, 0.0f, -35.0f };

Vec3 D_006E54D0 = { 0.0f, 0.0f, -14.0f };

s8 D_006E57D0[16] = {
    -1, 0, -1, -1, -1, 1, -1, -1, -1, -1, -1, 2, -1, -1, -1, -1,
};

s8 D_006E57E0[12] = {
    64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75,
};

/* Grab A */
Vec3 D_006E5428 __attribute__((aligned(8))) = { 0.0f, 0.0f, -70.0f };

/* Grab C and the step back before dying. */
Vec3 D_006E5508 __attribute__((aligned(8))) = { -16.0f, 0.0f, -88.0f };

Vec3 D_006E5598 __attribute__((aligned(8))) = { 0.0f, 0.0f, -4.0f };

/* Chases its target while its first motion plays; leaves the chase when the target is near and ahead, when it has
   no target or when it comes to a slope; otherwise starts the next motion when its motion ends.
   File 1 only. */
void Zombie_ChaseEntryLoop(Thing *t) {
    s16 err;
    s16 lim;
    s8 r;
    u8 idx;

    idx = t->speedRow;
    r = tick_actor_animation_tracks_candidate(t, t->unkC40 * gEnemySpeeds[idx].mult);
    Enemy_UpdateChaseGoal(t, 1);
    Enemy_TurnTowardPoint(t, (f32 *)t->unkC44, t->turnSpeed);
    if (Zombie_CanChaseTarget(t) == 0 || Zombie_ChooseActionByTargetHeight(t) == 0) {
        lim = (u32)t->sightAngle >> 1;
        err = t->targetAngle;
        if (err >= -lim && err <= lim && t->targetDist < 100.0f) {
            Enemy_EndAction(t);
            return;
        }
        if (!(t->enemyFlags & 0x800)) {
            Enemy_EndAction(t);
            return;
        }
        if (t->unkD45 == 1) {
            Enemy_EnterState(t, 1, 7);
            return;
        }
        if (t->unkD45 == -1) {
            Enemy_EnterState(t, 1, 8);
            return;
        }
        if (r == 1) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, FIELD(t, s16, VER(0xD62, 0xD62)), 0);
            activate_actor_animation_track_banks(t);
        }
    }
}

/* Chases, looping its motion: steers to its goal; when near the goal and facing it, or when its state changes, it
   picks what to do next; otherwise it picks the turning step from the direction flag and times the cycle out.
   File 1 only. */
void Zombie_ChaseLoopTimeout(Thing *t) {
    s16 err;
    s16 lim;
    s8 r;
    u8 idx;

    idx = FIELD(t, u8, VER(0xBA1, 0xBA1));
    r = tick_actor_animation_tracks_candidate(t, FIELD(t, f32, VER(0xC40, 0xC40)) * gEnemySpeeds[idx].mult);
    Enemy_UpdateChaseGoal(t, 1);
    Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + ENM(0xC44)), FIELD(t, s16, VER(0xBDA, 0xBDA)));
    if (Zombie_CanChaseTarget(t) == 0 || Zombie_ChooseActionByTargetHeight(t) == 0) {
        lim = FIELD(t, u32, VER(0xC8C, 0xC8C)) >> 1;
        err = FIELD(t, s16, VER(0xBD8, 0xBD8));
        if (err >= -lim && err <= lim && FIELD(t, f32, VER(0xBD4, 0xBD4)) < 100.0f) {
            Enemy_EndAction(t);
            return;
        }
        if (!(FIELD(t, s32, VER(0xC94, 0xC94)) & 0x800)) {
            if (FIELD(t, s16, VER(0xD62, 0xD62)) != 5) {
                Enemy_EnterState(t, 1, 5);
                return;
            }
            Enemy_EnterState(t, 1, 0);
            return;
        }
        if (FIELD(t, s8, VER(0xD45, 0xD45)) == 1) {
            Enemy_EnterState(t, 1, 7);
            return;
        }
        if (FIELD(t, s8, VER(0xD45, 0xD45)) == -1) {
            Enemy_EnterState(t, 1, 8);
            return;
        }
        if (r == 1) {
            if (--t->timer1 <= 0) {
                Enemy_EndAction(t);
            }
        }
    }
}

/* Action 1, step 0xE: walks to its destination, turning to it; within 50 units it picks what to do next, otherwise
   on a slope it starts the slope step (0xF or 0x10).
   File 1 only. */
void Zombie_GoToPointLoop(Thing *t) {
    f32 dx;
    f32 dz;
    s8 d;

    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (Zombie_CanChaseTarget(t) == 0 || Zombie_ChooseActionByTargetHeight(t) == 0) {
        Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + ENM(0xC44)), t->turnSpeed);
        dx = ((DestView *)t)->x - t->pos[0];
        dz = ((DestView *)t)->z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            Enemy_EndAction(t);
            return;
        }
        d = t->unkD45;
        if (d == 1) {
            Enemy_EnterState(t, 1, 0xF);
        } else if (d == -1) {
            Enemy_EnterState(t, 1, 0x10);
        }
    }
}

/* Like Zombie_GoToPointLoop, but probes ahead first and starts the approach step (action 1, step 0x12) when the
   probe finds something.
   File 1 only. */
void Zombie_WalkToBarrierOrPoint(Thing *t) {
    f32 dx;
    f32 dz;
    f32 dist;
    f32 hit[3];
    f32 normal[3];
    f32 off[3];

    tick_actor_animation_tracks_candidate(t, D_00239D80);
    if (Zombie_CanChaseTarget(t) == 0 || Zombie_ChooseActionByTargetHeight(t) == 0) {
        Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + ENM(0xC44)), t->turnSpeed);
        dx = ((DestView *)t)->x - t->pos[0];
        dz = ((DestView *)t)->z - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        off[0] = 0.0f;
        off[1] = 110.0f;
        off[2] = 100.0f;
        if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, off, t->rot[1], hit, normal) == 1) {
            Enemy_EnterState(t, 1, 0x12);
            return;
        }
        if (dist <= 50.0f) {
            Enemy_EndAction(t);
        }
    }
}

/* The same walk as Zombie_GoToPointLoop, run while its motion is not in its second state or the tests for acting on
   its target fail.
   File 1 only. */
void Zombie_WalkToMarkLoop(Thing *t) {
    f32 dx;
    f32 dz;

    if (tick_actor_animation_tracks_candidate(t, 1.0f) != 2 || Zombie_CanChaseTarget(t) == 0 ||
        Zombie_ChooseActionByTargetHeight(t) == 0) {
        Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + ENM(0xC44)), t->turnSpeed);
        dx = ((DestView *)t)->x - t->pos[0];
        dz = ((DestView *)t)->z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            Enemy_EndAction(t);
        }
    }
}

/* Action 1, step 0x16: turns to the heading of its region and starts its next motion when the turn is done, then
   moves five units a frame toward its destination until it is within five units.
   File 1 only. */
void Zombie_ActAtMarkTurn(Thing *t) {
    f32 dx;
    f32 dz;
    s16 yaw;

    FIELD(t, s8, VER(0xC82, 0xC82)) = 1;
    if (Enemy_TurnYawLimited(t, t->timer2 - t->rot[1], 0x100) != 0) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x69, 0);
        activate_actor_animation_track_banks(t);
    }
    dx = ((RegionView *)t)->x - t->pos[0];
    dz = ((RegionView *)t)->z - t->pos[2];
    if (!(Math_SafeSqrt(dx * dx + dz * dz) <= 5.0f)) {
        yaw = func_00346C50(t->pos, (f32 *)((u8 *)t + ENM(0xD6C)));
        t->pos[0] = t->pos[0] + 5.0f * func_003400C0(yaw);
        t->pos[2] = t->pos[2] + 5.0f * func_00340100(yaw);
    }
}

/* Action 1, step 0x1D: while its linked partner keeps its flag set it probes ahead and walks toward its goal;
   otherwise it starts its next motion. With no partner it picks what to do next.
   File 1 only. */
void Zombie_GoToTargetNodeProbe(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    f32 off[3];
    Thing *other;

    other = *(Thing **)((u8 *)t + 0x24);
    FIELD(t, s8, VER(0xC82, 0xC82)) = 1;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (other == NULL) {
        Enemy_EndAction(t);
        return;
    }
    if (!(FIELD(other, s32, CHR_VER(0xBA0, 0xBA0)) & 0x20000000)) {
        Enemy_EndAction(t);
        return;
    }
    off[0] = 0.0f;
    off[1] = 110.0f;
    off[2] = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, off, t->rot[1], hit, normal) != 2) {
        t->act[2]++;
        t->parts[33] |= 1;
        Zombie_SetMotionBlend(t, 0x59, 0);
        return;
    }
    Zombie_StepTowardPoint(t, (f32 *)((u8 *)t + ENM(0xC44)), 10.0f);
}

/* Action 2, step 0, sub-step 1: waits for its target to be held, then starts its grab motion at a spot beside it;
   gives up after its wait.
   File 1 only. */
void Zombie_GrabAWaitForHold(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off;

    if (other->motionKind == 0xB0) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x3E, 0);
        off = D_006E5428;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(&off, (Vec3 *)other->pos, &off);
        Vec3_Sub((Vec3 *)&t->unkCC, &off, (Vec3 *)t->pos);
        t->timer0 = 5;
        other->unkB1C[2] = 0x62;
        FIELD(t, s8, VER(0xCEF, 0xCEF)) = 0;
        return;
    }
    if (--t->timer2 <= 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

/* Action 2, step 0: moves a fifth of the way to its place beside its target each frame, for five frames, while its
   motion plays, then starts the next motion.
   File 1 only. */
void Zombie_GrabASnapToTarget(Thing *t) {
    CountView *v = (CountView *)t;

    if (v->count > 0) {
        v->count--;
        t->pos[0] += t->unkCC / 5.0f;
        t->pos[2] += t->unkD4 / 5.0f;
    }
    t->unkC82 = 0;
    if (t->grabAnswer == 6) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x40, 0);
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->timer1 = 4;
        t->timer2 = 0;
        Zombie_SetMotionBlend(t, 0x5E, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Action 2, step 0: keeps beside its target at the close hold place and plays the motions that go with how the
   target is held.
   File 1 only. */
void Zombie_GrabAHoldClose(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E5460;
    u8 link;

    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    link = t->grabAnswer;
    if (link == 5) {
        t->act[2] = 6;
        t->timer2 = 0x8A;
        Zombie_SetMotionBlend(t, 0x41, 0);
    } else if (link == 3) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x4C, 0);
        t->rot[1] += (s16)Thing_GetTargetAngle(t, other);
    } else if (link == 4 || link == 6) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x40, 0);
    } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        if (--t->timer1 < 0) {
            t->act[2] = 6;
            Zombie_SetMotionBlend(t, 0x40, 0);
            other->unkB1C[2] = 0x63;
        } else {
            if (t->timer1 & 1) {
                Zombie_SetMotionBlend(t, 0x5D, 0);
            } else {
                Zombie_SetMotionBlend(t, 0x5E, 0);
            }
            activate_actor_animation_track_banks(t);
        }
    }
}

/* Action 2, step 0: keeps beside its target at the far hold place and plays the motions that go with how the target
   is held.
   File 1 only. */
void Zombie_GrabAHoldFar(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E5470;
    u8 link;

    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    link = t->grabAnswer;
    if (link == 5) {
        t->act[2] = 6;
        t->timer2 = 0x6A;
        Zombie_SetMotionBlend(t, 0x4F, 0);
    } else if (link == 4) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x4E, 0);
    } else if (link == 6) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x52, 0);
    } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->timer1 < 0) {
            t->act[2] = 7;
            other->unkB1C[2] = 2;
            Zombie_SetMotionBlend(t, 0x50, 0);
        } else {
            if (t->timer1 & 1) {
                Zombie_SetMotionBlend(t, 0x5F, 0);
            } else {
                Zombie_SetMotionBlend(t, 0x60, 0);
            }
            activate_actor_animation_track_banks(t);
        }
    }
}

/* Action 2, step 1, sub-step 1: waits for its target to be held, then starts its grab motion at a spot beside it;
   gives up after its wait.
   File 1 only. */
void Zombie_GrabBWaitForHold(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off;

    if (other->motionKind == 0xB0) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x42, 0);
        off = D_006E5490;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(&off, (Vec3 *)other->pos, &off);
        Vec3_Sub((Vec3 *)&t->unkCC, &off, (Vec3 *)t->pos);
        t->timer0 = 5;
        other->unkB1C[2] = 0x62;
        FIELD(t, s8, VER(0xCEF, 0xCEF)) = 0;
        return;
    }
    if (--t->timer2 <= 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

/* Action 2, step 1: moves a fifth of the way to its place beside its target each frame, for five frames, while its
   motion plays, then starts the next motion.
   File 1 only. */
void Zombie_GrabBSnapToTarget(Thing *t) {
    CountView *v = (CountView *)t;

    if (v->count > 0) {
        v->count--;
        t->pos[0] += t->unkCC / 5.0f;
        t->pos[2] += t->unkD4 / 5.0f;
    }
    if (t->grabAnswer == 6) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x44, 0);
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->timer1 = 4;
        t->timer2 = 0;
        Zombie_SetMotionBlend(t, 0x65, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Action 2, step 1: keeps beside its target at the close hold place and plays the motions that go with how the
   target is held.
   File 1 only. */
void Zombie_GrabBHoldClose(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E54C0;
    u8 link;

    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    link = t->grabAnswer;
    if (link == 5) {
        t->act[2] = 6;
        t->timer2 = 0x66;
        Zombie_SetMotionBlend(t, 0x45, 0);
    } else if (link == 3) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x53, 0);
        t->rot[1] += (s16)Thing_GetTargetAngle(t, other);
    } else if (link == 4 || link == 6) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x44, 0);
    } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        if (--t->timer1 < 0) {
            t->act[2] = 6;
            other->unkB1C[2] = 0x63;
            Zombie_SetMotionBlend(t, 0x44, 0);
        } else if (t->timer1 & 1) {
            Zombie_SetMotionBlend(t, 0x64, 0);
        } else {
            Zombie_SetMotionBlend(t, 0x65, 0);
        }
    }
}

/* Action 2, step 1: keeps beside its target at the far hold place and plays the motions that go with how the target
   is held.
   File 1 only. */
void Zombie_GrabBHoldFar(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E54D0;
    u8 link;

    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    link = t->grabAnswer;
    if (link == 5) {
        t->act[2] = 6;
        t->timer2 = 0x6C;
        Zombie_SetMotionBlend(t, 0x4F, 0);
    } else if (link == 4) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x4E, 0);
    } else if (link == 6) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x52, 0);
    } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->timer1 < 0) {
            t->act[2] = 7;
            other->unkB1C[2] = 2;
            Zombie_SetMotionBlend(t, 0x50, 0);
        } else {
            if (t->timer1 & 1) {
                Zombie_SetMotionBlend(t, 0x5F, 0);
            } else {
                Zombie_SetMotionBlend(t, 0x60, 0);
            }
            activate_actor_animation_track_banks(t);
        }
    }
}

/* Shows the bite effect at the zombie's mouth: 10 units in front of it, facing back at it.
   File 1 only. */
void Zombie_ShowBiteEffect(Thing *t) {
    f32 pos[3];
    f32 rotated[3];
    f32 fwd[3];
    s16 euler[3];
    Mat44 m;
    s32 flip;
    u8 node;
    s16 yaw;

    flip = t->unkB9B & 1;
    node = flip != 0 ? 0xE : 0x15;
    m = **(Mat44 **)((node << 2) + (s32)(u8 *)t->model + 0x820);
    pos[0] = m.m[3][0];
    pos[1] = m.m[3][1];
    pos[2] = m.m[3][2];
    fwd[2] = 10.0f;
    fwd[0] = 0.0f;
    fwd[1] = 0.0f;
    Thing_RotateVector(t, fwd, rotated, flip);
    pos[0] += rotated[0];
    pos[1] += rotated[1];
    pos[2] += rotated[2];
    euler[0] = 0;
    yaw = t->rot[1] - 0x8000;
    euler[2] = 0;
    euler[1] = yaw;
    emit_type_one_visual_effect_from_world_position_and_euler_halves_candidate(pos, euler);
}

/* Action 2, step 2, sub-step 1: waits for its target to be held, then starts its grab motion and moves to a spot
   beside it; gives up after its wait.
   File 1 only. */
void Zombie_GrabCWaitForHold(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E5508;

    if (other->motionKind == 0xB0) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x48, 0);
        flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = other->pos[0] + off.x;
        t->pos[2] = other->pos[2] + off.z;
        other->unkB1C[2] = 0x62;
        FIELD(t, s8, VER(0xCEF, 0xCEF)) = 0;
        return;
    }
    if (--t->timer2 <= 0) {
        Enemy_EnterState(t, 1, 0x19);
    }
}

/* Action 2, step 8, sub-step 1: waits for its target to be held, then starts its grab motion at a spot beside it;
   gives up after its wait and goes to step 7.
   File 1 only. */
void Zombie_PlacedGrabWait(Thing *t) {
    Vec3 v;
    Thing *p;
    s16 n;

    p = t->target;
    if (FIELD(p, u8, 0x54F) == 0xB0) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x6F, 0);
        v = D_006E5568;
        flvecRotY(&v.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = v.x + D_0071A040[t->set].v;
        t->pos[2] = v.z + D_0071A048[t->set].v;
        FIELD(p, s8, VER(0xB1E, 0xB1E)) = 0x62;
        return;
    }
    n = t->timer2 - 1;
    t->timer2 = n;
    if (n <= 0) {
        Enemy_EnterState(t, 2, 7);
    }
}

/* Moves the zombie four units back along its facing while its motion plays; when it ends the zombie dies: its enemy
   set is marked dead and it goes to the down action (4, 8).
   File 1 only. */
void Zombie_StepBackAndDie(Thing *t) {
    Vec3 off;

    t->unkC82 = 0;
    t->noHitTimer = 0xFF;
    off = D_006E5598;
    flvecRotY(&off.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] += off.x;
    t->pos[2] += off.z;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        refresh_actor_control_and_store_explicit_substate_candidate(t, 8);
        gEnemySetsDead[t->set * 0x60] = 1;
        Enemy_EnterState(t, 4, 8);
    }
}

/* Action 4 (down): lies in its waiting motion; when its enemy set's timer runs out it gets up (action 4, step 3). A
   zombie with no health left waits until its set is ready to respawn, then comes back with full health.
   File 1 only. */
void Zombie_LieThenGetUp(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags = 4;
    if (t->hp <= 0) {
        t->noHitTimer = 0xFF;
    }
    gEnemySetsDead[t->set * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 1;
        Enemy_ForgetTargets(t);
        if (t->act[3] != 0) {
            Zombie_SetMotionBlend(t, 0x33, 0);
        } else {
            Zombie_SetMotion(t, 0x33, 0);
        }
        activate_actor_animation_track_banks(t);
        if (t->hp <= 0) {
            t->act[2] = 3;
        }
        break;
    case 1:
        if (t->timer1 >= 0) {
            t->timer1--;
        }
        if (Enemy_IsRunByThisMachine(t) && t->timer1 < 0) {
            gEnemySetsDead[t->set * 0x60] = 0;
            Enemy_EnterState(t, 4, 3);
        } else {
            if (--t->timer0 < 0) {
                t->act[2] = 2;
            }
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        return;
    case 2:
        if (t->timer1 >= 0) {
            t->timer1--;
        }
        if (Enemy_IsRunByThisMachine(t)) {
            if (t->timer1 < 0) {
                gEnemySetsDead[t->set * 0x60] = 0;
                Enemy_EnterState(t, 4, 3);
                tick_actor_animation_tracks_candidate(t, 0.0f);
                break;
            }
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2] = 1;
            t->timer0 = (random_number(1) % 120 + 0x3C) / gFrameStep;
        }
        break;
    case 3:
        if (Enemy_IsRunByThisMachine(t)) {
            if (gEnemySetTimer[t->set] == 0xFF) {
                gEnemySetsDead[t->set * 0x60] = 0;
                t->hp = D_0071A04E[t->set].v;
                t->prevAct[0] = t->act[0];
                t->prevAct[1] = t->act[1];
                t->act[0] = 4;
                t->act[1] = 3;
                t->act[2] = 0;
                Zombie_SetWait(t);
                Enemy_SetEventCode(t, 3);
            }
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 5:
        t->act[2] = 3;
        Zombie_SetMotionBlend(t, 0x33, 0);
        t->posture = 1;
        break;
    case 6:
        t->act[2] = 1;
        t->timer1 = Enemy_ScaleDifficultyWait(t, t->unkC2A);
        t->timer0 = (random_number(1) % 120 + 0x3C) / gFrameStep;
        Zombie_SetMotionBlend(t, 0x33, 0);
        t->posture = 1;
        break;
    }
}

/* Action 7 (door): turns toward the stored heading and moves five units a frame toward the stored point until it is
   within five units, then steps its motion.
   File 1 only. */
void Zombie_WalkToDoorSpot(Thing *t) {
    f32 dx;
    f32 dz;
    s16 yaw;

    FIELD(t, s16, 0x54A) = 4;
    FIELD(t, s8, VER(0xC82, 0xC82)) = 1;
    if (Enemy_TurnYawLimited(t, t->standHeading - t->rot[1], 0x80) != 0) {
        t->act[2]++;
    }
    dx = ((GoalView *)t)->x - t->pos[0];
    dz = ((GoalView *)t)->z - t->pos[2];
    if (!(Math_SafeSqrt(dx * dx + dz * dz) <= 5.0f)) {
        yaw = func_00346C50(t->pos, (f32 *)((u8 *)t + ENM(0xD48)));
        t->pos[0] = t->pos[0] + 5.0f * func_003400C0(yaw);
        t->pos[2] = t->pos[2] + 5.0f * func_00340100(yaw);
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Action 7 (door): holds its pose, tells the other players where it is every 60 frames and moves on when the door
   interaction ends.
   File 1 only. */
void Zombie_WaitInDoorway(Thing *t) {
    PoseActor *actor = (PoseActor *)t;
    s32 status;
    s16 left;

    actor->unkC82 = 1;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    actor->unkAB8 = 0;
    actor->unkAB9 = 0;
    dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, *(u8 *)&D_0071A054[actor->slot], t);
    t->rot[1] = actor->heading;
    *(Vec3 *)t->pos = *(Vec3 *)actor->anchor;
    if (actor->publishTimer >= 0x3D) {
        actor->publishTimer = 0x3C;
    }
    left = actor->publishTimer - 1;
    actor->publishTimer = left;
    if (left <= 0) {
        actor->publishTimer = 0x3C;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x22);
    }
    status = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(
        *(u8 *)&D_0071A054[actor->slot]);
    if (status == 1 || status == 6 || status == 5) {
        t->act[2]++;
        actor->unk115 |= 1;
        Zombie_SetMotionBlend(t, 0x59, 0);
        return;
    }
    if (actor->unkAB8 != 0) {
        switch (actor->unkAB9) {
        case 7:
            t->act[2]++;
            actor->unk115 |= 1;
            Zombie_SetMotionBlend(t, 0x59, 0);
            break;
        }
    }
}

/* Shows the zombie and plays three motions in turn (get up, walk, and the last one), then goes to action 4, step
   0xC.
   File 1 only. */
void Zombie_AppearSequence(Thing *t) {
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
        Zombie_SetMotion(t, 0x36, 0);
        if (t->unk4 == 1) {
            t->unkD58 = 0;
            D_0071A069[t->set].v = 0;
        }
        t->unkC37 = 0;
        Enemy_ResetColour(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 8, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x68, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy_EnterState(t, 4, 0xC);
        }
        break;
    }
}

/* Shows the zombie walking for about three seconds and then puts it back in its start state; when the first three
   scenario values are all 1 it plays the whole walk and the last motion instead and goes to action 4, step 0xC.
   File 1 only. */
void Zombie_AppearTimedOrSkip(Thing *t) {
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
        if (gOptionsScenario[0] == 1 && gOptionsScenario[1] == 1 && gOptionsScenario[2] == 1) {
            t->act[2] = 2;
            Zombie_SetMotion(t, 8, 0);
        } else {
            t->timer1 = 180 / gFrameStep;
            Zombie_SetMotion(t, 8, 0);
            activate_actor_animation_track_banks(t);
        }
        if (t->unk4 == 1) {
            t->unkD58 = 0;
            D_0071A069[t->set].v = 0;
        }
        t->unkC37 = 0;
        Enemy_ResetColour(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy_SaveStateAndEndAction(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x68, 0);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy_EnterState(t, 4, 0xC);
        }
        break;
    }
}

s32 Zombie_IsTargetInZone(Thing *t, Thing *target);

/* Picks the zombie's next action by its mode (unkD60): mostly chasing its target when it can (else action 1 step 6,
   0xE or 0x11); mode 1 also steps 0xD toward a target in its zone more than 50 away, and modes 3 and 4 take action 7
   (step 0 or 1) within 50 of their goal at 0xD48. Then sets its wait and clears its event code.
   File 1 only. */
void Zombie_ChooseStepByMode(Thing *t) {
    Thing *target = t->target;
    GoalView *g = (GoalView *)t;
    f32 dx;
    f32 dz;
    f32 dist;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->unkD60) {
    case 0:
    case 5:
        if (Zombie_CanChaseTarget(t) && Zombie_ChooseActionByTargetHeight(t)) {
            return;
        }
        t->act[0] = 1;
        t->act[1] = 6;
        break;
    case 1:
        if (target == NULL && t->interest[t->targetIsNpc][t->targetIndex] < 4000) {
            t->act[0] = 1;
            t->act[1] = 6;
            break;
        }
        if (Zombie_CanChaseTarget(t) && Zombie_ChooseActionByTargetHeight(t)) {
            return;
        }
        dx = target->pos[0] - t->pos[0];
        dz = target->pos[2] - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        if (t->act[1] != 0xD && Zombie_IsTargetInZone(t, target) && !(dist <= 50.0f)) {
            t->act[0] = 1;
            t->act[1] = 0xD;
            break;
        }
        t->act[0] = 1;
        t->act[1] = 6;
        break;
    case 2:
        if (Zombie_CanChaseTarget(t) && Zombie_ChooseActionByTargetHeight(t)) {
            return;
        }
        t->act[0] = 1;
        t->act[1] = 0xE;
        break;
    case 3:
        dx = g->x - t->pos[0];
        dz = g->z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            t->act[0] = 7;
            t->act[1] = 0;
            break;
        }
        if (Zombie_CanChaseTarget(t) && Zombie_ChooseActionByTargetHeight(t)) {
            return;
        }
        t->act[0] = 1;
        t->act[1] = 0xE;
        break;
    case 4:
        dx = g->x - t->pos[0];
        dz = g->z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            t->act[0] = 7;
            t->act[1] = 1;
            break;
        }
        if (Zombie_CanChaseTarget(t) && Zombie_ChooseActionByTargetHeight(t)) {
            return;
        }
        t->act[0] = 1;
        t->act[1] = 0xE;
        break;
    case 6:
        if (Zombie_CanChaseTarget(t) && Zombie_ChooseActionByTargetHeight(t)) {
            return;
        }
        t->act[0] = 1;
        t->act[1] = 0x11;
        break;
    case 7:
        break;
    case 8:
        t->act[0] = 1;
        t->act[1] = 6;
        break;
    }
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}

/* Picks the next step of action 1 for a zombie on a marked route: head for its route point (step 0x15), or step
   0x16 within 50 units of it; off the route, by how interested it is in its target and how far away that is.
   File 1 only. */
void Zombie_ChooseMarkStep(Thing *t) {
    Thing *target = t->target;
    ZombieMark *row;
    f32 dx;
    f32 dz;
    f32 dist;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (Zombie_CanChaseTarget(t) == 0 ||
        Zombie_ChooseActionByTargetHeight(t) == 0) {
        if (t->unkD5B != 0) {
            /* match: the row address is table + index * 10 with the table first; &D[a][b] adds them the other way. */
            row = (ZombieMark *)((s32)D_0023AD68[t->unkD58] + t->params[3] * 10);
            dx = row->x - t->pos[0];
            dz = row->z - t->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
                t->act[0] = 1;
                t->act[1] = 0x16;
            } else {
                t->act[0] = 1;
                t->act[1] = 0x15;
            }
        } else {
            dx = target->pos[0] - t->pos[0];
            dz = target->pos[2] - t->pos[2];
            dist = Math_SafeSqrt(dx * dx + dz * dz);
            if (target != NULL && t->interest[(u8)t->unkC25][t->targetIndex] >= 0xFA0) {
                if (!(dist <= 150.0f)) {
                    t->act[0] = 1;
                    t->act[1] = 4;
                } else {
                    t->act[0] = 1;
                    t->act[1] = 6;
                }
            } else {
                t->act[0] = 1;
                t->act[1] = 0xA;
            }
        }
        Zombie_SetWait(t);
        Enemy_SetEventCode(t, 0);
    }
}

/* Picks the next action for kind 4 zombies: a grab (action 2, step 0xC) when it can act on its target and notices
   it within 150 units, otherwise a step of action 1 by how interested it is in its target and how far away that is.
   File 1 only. */
void Zombie_ChooseActionKind4(Thing *t) {
    Thing *target = t->target;
    f32 dx;
    f32 dz;
    f32 dist;

    if (target != NULL) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (Zombie_CanChaseTarget(t) != 0 &&
            Thing_Notices(150.0f, t, target, 0x10000, t->unkD55) != 0) {
            Enemy_EnterState(t, 2, 0xC);
            return;
        }
        dx = target->pos[0] - t->pos[0];
        dz = target->pos[2] - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        if (target != NULL && t->interest[(u8)t->unkC25][t->targetIndex] >= 0xFA0) {
            if (!(dist <= 150.0f)) {
                t->act[0] = 1;
                t->act[1] = 4;
            } else {
                t->act[0] = 1;
                t->act[1] = 6;
            }
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
        Zombie_SetWait(t);
        Enemy_SetEventCode(t, 0);
    }
}

/* Picks the next action for kind 5 zombies: a step of action 1 by how interested it is in its target and how far
   away that is, unless the tests for acting on its target take over.
   File 1 only. */
void Zombie_ChooseActionKind5(Thing *t) {
    Thing *target = t->target;
    f32 dx;
    f32 dz;
    f32 dist;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (Zombie_CanChaseTarget(t) == 0 ||
        Zombie_ChooseActionByTargetHeight(t) == 0) {
        dx = target->pos[0] - t->pos[0];
        dz = target->pos[2] - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        if (target != NULL && t->interest[(u8)t->unkC25][t->targetIndex] >= 0xFA0) {
            if (!(dist <= 150.0f)) {
                t->act[0] = 1;
                t->act[1] = 4;
            } else {
                t->act[0] = 1;
                t->act[1] = 6;
            }
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
        Zombie_SetWait(t);
        Enemy_SetEventCode(t, 0);
    }
}

/* Picks a step of action 1: lie and wait (0x19) when its interest in its target is low, otherwise the reaching
   chase (0x1B) or step 0x1C by whether the target is more than 150 units away; the tests for acting on its target
   may take over.
   File 1 only. */
void Zombie_ChooseChaseStepByDistance(Thing *t) {
    Thing *target = t->target;
    f32 dx;
    f32 dz;

    if (target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->interest[(u8)t->unkC25][t->targetIndex] < 0xFA0) {
        Enemy_EnterState(t, 1, 0x19);
        return;
    }
    if (Zombie_CanChaseTarget(t) == 0 ||
        Zombie_ChooseActionByTargetHeight(t) == 0) {
        dx = target->pos[0] - t->pos[0];
        dz = target->pos[2] - t->pos[2];
        if (!(Math_SafeSqrt(dx * dx + dz * dz) <= 150.0f)) {
            t->act[0] = 1;
            t->act[1] = 0x1B;
        } else {
            t->act[0] = 1;
            t->act[1] = 0x1C;
        }
        Zombie_SetWait(t);
        Enemy_SetEventCode(t, 0);
    }
}

/* Sets the scenario event flag that belongs to this zombie's enemy set, for this player.
   File 1 only. */
void Enemy_SetScenarioEventFlag(s32 idx, s32 on) {
    EnemySet *rec = &gEnemySets[idx & 0xFF];
    s8 k = D_006E57D0[rec->room];

    if (k >= 0) {
        /* match: the cast pair extends k again before the multiply */
        EvFlag_PutAsOurs(D_006E57E0[rec->unk29 + (s8)(s32)k * 4], on);
    }
}
