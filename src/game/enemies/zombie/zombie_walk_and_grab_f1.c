/* FILE 1 ONLY | game > enemies > zombie > zombie_walk_and_grab_f1.c */
/* Zombie (type 1), File 1 only: the script reader (Zombie_ReadScriptCommand), the slope walks and chases (steps 2,
   3, 7, 8), the chase around a wall (Zombie_ChaseAround*), the four grabs (Zombie_GrabA to D: Zombie_GrabA,
   Zombie_GrabB, Zombie_GrabC, Zombie_PlacedGrab), the turning attacks (Zombie_TurnAttack*, Zombie_TurnSwipe*), the
   get-ups (Zombie_GetUpNoBlend, Zombie_GetUpBlend) and the door steps of action 7. Its actions are listed at the top
   of zombie.c. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "savedtarget.h"

typedef struct {
    u8 pad0[0xAD0];
    u8 link;
} LinkView;

typedef struct {
    u16 v[3];
} List3;

typedef struct {
    u16 v[2];
} List2;

/* A halfword of each enemy set. */
typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;

typedef struct {
    u8 pad0[VER(0xD5C, 0xD5C)];
    s16 *cursor;
    s16 op;
    s16 arg0;
    s16 arg1;
    s16 arg2;
    s16 arg3;
} StreamView;

typedef struct {
    u8 pad0[VER(0xC44, 0xC44)];
    Vec3 nav;
} NavView;

typedef struct {
    u8 state;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} RelocRecord;

extern List3 D_0023AE48;
extern List3 D_0023AE50;
extern List2 D_0023AE58;
extern List2 D_0023AE5C;
extern EnemySet gEnemySets[];
extern Row60S D_0071A06E[];     /* 0x3E of each enemy set */
extern s16 D_006E56E0[];
extern s8 D_006E5230[];
extern u8 gFrameStep;
extern f32 gEnemySpeeds[][3];
extern f32 kTwoPi;
extern u8 gEnemySetTimer[];
extern f32 gEnemySpeedsColumn2[][3];
extern f32 D_00239E78;
extern void (*D_006E4AB0[])(Thing *t);
extern void (*D_006E5440[])(Thing *t, DrawObjFull *p);
extern void (*D_006E54A0[])(Thing *t, DrawObjFull *p);
extern void (*D_006E5580[])(Thing *t);
extern void (*D_006E54F0[])(Thing *t);
extern u8 gRoomVariant[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *bank, u8 *out, u8 *unused);
void Enemy_EnterState(Thing *t, s32 act,
                                                                                                  s32 step);
void Enemy_EndAction(Thing *t);
void Zombie_FinishRouteToDoor(Thing *t, u8 a, u8 b);
s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, void *list);
void request_spatial_actor_sound_bank12(Thing *t, s32 a, s32 b);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);
s32 func_00346C50(f32 *from, f32 *to);
void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
void Zone_Trigger(f32 r, f32 *pos, Thing *o, s32 kind);
s32 Zombie_CanChaseTarget(Thing *t);
s32 Zombie_ChooseActionByTargetHeight(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);
void Zombie_ShowBiteEffect(Thing *t);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void Enemy_SaveStateAndEndAction(Thing *t);
/* match: the original leaves a second pointer in a1 when it calls flvecRotY, so this file declares it with one more
   argument and keeps its own declarations of the maths functions instead of including vu0.h. */
void flvecRotY(f32 angle, f32 *dst, f32 *src);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Zombie_DecayPushes(Thing *t);
s32 Thing_TakeCandidateTarget(Thing *t);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 step);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(Thing *t, s32 first);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void Zombie_StepTowardPoint(Thing *t, f32 *goal, f32 threshold);
void func_003404F0(f32 *out, f32 *a, f32 *b);
s32 Enemy_TurnYawLimited(Thing *t, s32 error, s32 step);
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 n);
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
u16 random_number(s32 n);
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 frame);
void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);

/* Heading offsets when the zombie has a clear path to its target. */
s16 D_006E5330[8] = { 0, 0, 0, 0, 0x1000, 0x1000, -0x1000, -0x1000 };

Vec3 D_006E5480 = { 0.0f, 0.0f, -14.0f };

Vec3 D_006E54E0 = { 0.0f, 0.0f, -14.0f };

void Zombie_Drop();
void Zombie_GrabA(Enemy *t);
void Zombie_GrabABite(Enemy *t);
void Zombie_GrabAFollowTarget(Enemy *t);
void Zombie_GrabAHoldClose();
void Zombie_GrabAHoldFar();
void Zombie_GrabASnapToTarget();
void Zombie_GrabAStart();
void Zombie_GrabAStartBites(Enemy *t);
void Zombie_GrabAWaitForHold();
void Zombie_GrabB(Enemy *t);
void Zombie_GrabBBite(Enemy *t);
void Zombie_GrabBFollowTarget(Enemy *t);
void Zombie_GrabBHoldClose();
void Zombie_GrabBHoldFar();
void Zombie_GrabBSnapToTarget();
void Zombie_GrabBStart(Enemy *t);
void Zombie_GrabBStartBites(Enemy *t);
void Zombie_GrabBWaitForHold();
void Zombie_GrabC(Enemy *t);
void Zombie_GrabCFinish(Enemy *t);
void Zombie_GrabCStart(Enemy *t);
void Zombie_GrabCStartBites(Enemy *t);
void Zombie_GrabCWaitForHold();
void Zombie_HalfTurnGrab();
void Zombie_HoldAtPlace();
void Zombie_HopToSetPlace();
void Zombie_Lunge();
void Zombie_PlacedGrab(Enemy *t);
void Zombie_PlacedGrabEnd(Enemy *t);
void Zombie_PlacedGrabHold();
void Zombie_PlacedGrabStart(Enemy *t);
void Zombie_PlacedGrabWait();
void Zombie_ReachGrab();
void Zombie_StepBackAndDie();
void Zombie_Swipe();
void Zombie_TurnAttack();
void Zombie_TurnGrab();
void Zombie_TurnSwipe();
void Zombie_WaitWhileHolding();

/* Zombie_RunGrab */
void (*D_006E4AB0[13])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_GrabA, (void (*)(Enemy *t))Zombie_GrabB, (void (*)(Enemy *t))Zombie_GrabC,
    (void (*)(Enemy *t))Zombie_TurnGrab, (void (*)(Enemy *t))Zombie_Lunge, (void (*)(Enemy *t))Zombie_ReachGrab,
    (void (*)(Enemy *t))Zombie_HalfTurnGrab, (void (*)(Enemy *t))Zombie_HopToSetPlace,
    (void (*)(Enemy *t))Zombie_PlacedGrab, (void (*)(Enemy *t))Zombie_TurnAttack, (void (*)(Enemy *t))Zombie_Drop,
    (void (*)(Enemy *t))Zombie_Swipe, (void (*)(Enemy *t))Zombie_TurnSwipe,
};

/* Zombie_GrabA */
void (*D_006E5440[8])(Enemy *t, Character *p) = {
    (void (*)(Enemy *t, Character *p))Zombie_GrabAStart, (void (*)(Enemy *t, Character *p))Zombie_GrabAWaitForHold,
    (void (*)(Enemy *t, Character *p))Zombie_GrabASnapToTarget,
    (void (*)(Enemy *t, Character *p))Zombie_GrabAHoldClose, (void (*)(Enemy *t, Character *p))Zombie_GrabAStartBites,
    (void (*)(Enemy *t, Character *p))Zombie_GrabAHoldFar, (void (*)(Enemy *t, Character *p))Zombie_GrabABite,
    (void (*)(Enemy *t, Character *p))Zombie_GrabAFollowTarget,
};

/* Zombie_GrabB */
void (*D_006E54A0[8])(Enemy *t, Character *p) = {
    (void (*)(Enemy *t, Character *p))Zombie_GrabBStart, (void (*)(Enemy *t, Character *p))Zombie_GrabBWaitForHold,
    (void (*)(Enemy *t, Character *p))Zombie_GrabBSnapToTarget,
    (void (*)(Enemy *t, Character *p))Zombie_GrabBHoldClose, (void (*)(Enemy *t, Character *p))Zombie_GrabBStartBites,
    (void (*)(Enemy *t, Character *p))Zombie_GrabBHoldFar, (void (*)(Enemy *t, Character *p))Zombie_GrabBBite,
    (void (*)(Enemy *t, Character *p))Zombie_GrabBFollowTarget,
};

/* Zombie_GrabC */
void (*D_006E54F0[6])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_GrabCStart, (void (*)(Enemy *t))Zombie_GrabCWaitForHold,
    (void (*)(Enemy *t))Zombie_GrabCStartBites, (void (*)(Enemy *t))Zombie_WaitWhileHolding,
    (void (*)(Enemy *t))Zombie_GrabCFinish, (void (*)(Enemy *t))Zombie_GrabCFinish,
};

/* Zombie_PlacedGrab */
void (*D_006E5580[6])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_PlacedGrabStart, (void (*)(Enemy *t))Zombie_PlacedGrabWait,
    (void (*)(Enemy *t))Zombie_PlacedGrabHold, (void (*)(Enemy *t))Zombie_HoldAtPlace,
    (void (*)(Enemy *t))Zombie_PlacedGrabEnd, (void (*)(Enemy *t))Zombie_StepBackAndDie,
};

/* match: reads the divisor first, as the original does
   File 1 only. */
static inline s16 S16Val(s16 v) {
    return v;
}

/* Kind 1 (scripted zombies): reads the next command of its script and the command's one to four values.
   File 1 only. */
void Zombie_ReadScriptCommand(StreamView *v) {
    v->op = *v->cursor++;
    switch (v->op) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 7:
        v->arg0 = *v->cursor++;
        return;
    case 6:
        v->arg0 = *v->cursor++;
        v->arg1 = *v->cursor++;
        return;
    case 5:
        v->arg0 = *v->cursor++;
        v->arg1 = *v->cursor++;
        v->arg2 = *v->cursor++;
        return;
    case 1:
        v->arg0 = *v->cursor++;
        v->arg1 = *v->cursor++;
        v->arg2 = *v->cursor++;
        v->arg3 = *v->cursor++;
    default:
        return;
    }
}

/* Action 1, step 2, sub-step 1: walks on a slope and goes back to idling when its wait, counted in loops of the
   motion, runs out or it leaves the slope; when it has a target it goes on to sub-step 2 with a short wait.
   File 1 only. */
void Zombie_WalkSlopePlusLoop(Thing *t) {
    u8 profile = t->speedRow;

    if (tick_actor_animation_tracks_candidate(t, gEnemySpeeds[profile][0]) == 2) {
        if (--t->timer1 < 0) {
            Enemy_SaveStateAndEndAction(t);
        }
    } else {
        if (t->enemyFlags & 0x800) {
            t->act[2]++;
            *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
            return;
        }
        if (t->unkD45 == 0) {
            Enemy_SaveStateAndEndAction(t);
        }
    }
}

/* Action 1, step 3, sub-step 1: walks on a slope the other way and goes back to idling when its wait, counted in
   loops of the motion, runs out or it leaves the slope; when it has a target it goes on to sub-step 2 with a short
   wait.
   File 1 only. */
void Zombie_WalkSlopeMinusLoop(Thing *t) {
    u8 profile = t->speedRow;

    if (tick_actor_animation_tracks_candidate(t, gEnemySpeeds[profile][0]) == 2) {
        if (--t->timer1 < 0) {
            Enemy_SaveStateAndEndAction(t);
        }
    } else {
        if (t->enemyFlags & 0x800) {
            t->act[2]++;
            *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
            return;
        }
        if (t->unkD45 == 0) {
            Enemy_SaveStateAndEndAction(t);
        }
    }
}

/* Action 1, step 7, sub-step 0: starts chasing on a slope with the fast walking motion when it moves fast, else the
   normal one.
   File 1 only. */
void Zombie_ChaseSlopePlusStart(Thing *t) {
    t->act[2]++;
    if (t->unkC37 != 0) {
        Zombie_SetMotionBlend(t, 0xC, 0);
    } else {
        Zombie_SetMotionBlend(t, 0xB, 0);
    }
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 7, sub-step 1: turns towards its target as it goes, half as fast unless it moves fast, until its
   wait runs out or it is no longer on the slope; then it picks what to do next.
   File 1 only. */
void Zombie_ChaseSlopePlusLoop(Thing *t) {
    u8 profile = t->speedRow;
    s32 step;

    if (tick_actor_animation_tracks_candidate(t, gEnemySpeeds[profile][0]) == 2) {
        if (--t->timer1 < 0) {
            Enemy_EndAction(t);
        }
    } else {
        if (t->unkC37 != 0) {
            step = t->turnSpeed;
        } else {
            step = t->turnSpeed / 2;
        }
        t->rot[1] += S16_ClampAbs(t->targetAngle, step);
        if (t->unkD45 != 1) {
            Enemy_EndAction(t);
        }
    }
}

/* Action 1, step 8, sub-step 0: starts chasing on a slope the other way, in the fast walking motion when it moves
   fast, else the normal one.
   File 1 only. */
void Zombie_ChaseSlopeMinusStart(Thing *t) {
    t->act[2]++;
    if (t->unkC37 != 0) {
        Zombie_SetMotionBlend(t, 0xE, 0);
    } else {
        Zombie_SetMotionBlend(t, 0xD, 0);
    }
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 8, sub-step 1: turns towards its target as it goes, half as fast unless it moves fast, until its
   wait runs out or it is no longer on the slope; then it picks what to do next.
   File 1 only. */
void Zombie_ChaseSlopeMinusLoop(Thing *t) {
    u8 profile = t->speedRow;
    s32 step;

    if (tick_actor_animation_tracks_candidate(t, gEnemySpeeds[profile][0]) == 2) {
        if (--t->timer1 < 0) {
            Enemy_EndAction(t);
        }
    } else {
        if (t->unkC37 != 0) {
            step = t->turnSpeed;
        } else {
            step = t->turnSpeed / 2;
        }
        t->rot[1] += S16_ClampAbs(t->targetAngle, step);
        if (t->unkD45 != -1) {
            Enemy_EndAction(t);
        }
    }
}

/* Action 1, step 0xA, sub-step 1: turns to the next point of its route while its first motion plays, then starts
   the motion picked for it; on a slope it starts step 2 or 3 instead.
   File 1 only. */
void Zombie_PatrolEntry(Thing *t) {
    Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
    Enemy_TurnTowardPoint(t, (f32 *)t->unkC44, t->turnSpeed);
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, FIELD(t, s16, VER(0xD62, 0xD62)), 0);
        activate_actor_animation_track_banks(t);
        return;
    }
    if (t->unkD45 == 1) {
        Enemy_EnterState(t, 1, 2);
    } else if (t->unkD45 == -1) {
        Enemy_EnterState(t, 1, 3);
    }
}

/* Action 1, step 0xD, sub-step 0: starts the chase: for its target, or for a route point when a wall blocks the
   way. It starts in the walk motion when it has to turn a quarter or more, else in the turning one.
   File 1 only. */
void Zombie_ChaseAroundStart(Thing *t) {
    Vec3 from;
    Vec3 to;
    s32 hit;
    Thing *p;
    s32 d;
    s16 diff;
    s32 col;
    s32 row;

    p = t->target;
    t->act[2]++;
    t->unkC40 = 1.5f;
    from = *(Vec3 *)t->pos;
    to = *(Vec3 *)p->pos;
    from.y += 20.0f;
    to.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &hit) == 1) {
        t->hasGoal = 1;
        t->nextNode = Nav_NextPoint(&((NavView *)t)->nav, (Vec3 *)p->pos, (Vec3 *)t->pos);
        d = func_00346C50(t->pos, (f32 *)t->unkC44);
    } else {
        t->hasGoal = 0;
        d = t->targetAngle + t->rot[1] + D_006E5330[*(s16 *)t->unkC];
    }
    *(s16 *)t->unk10 = d;
    diff = *(s16 *)t->unk10 - t->rot[1];
    if (diff >= 0x4000 || diff < -0x3FFF) {
        Zombie_SetMotionBlend(t, 5, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 0;
    } else {
        Zombie_SetMotionBlend(t, 8, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 1;
    }
    col = (t->timer1 >> 8) & 7;
    row = t->unkBA7;
    *(s16 *)t->unkC = D_006E5230[col + row * 8];
    t->timer1 = (u8)t->timer1;
}

/* Action 1, step 0xD, sub-step 4: chases, slowing to normal speed, and attacks its target when it can; picks what
   to do next when its wait runs out or it comes onto a slope.
   File 1 only. */
void Zombie_ChaseAroundLoop(Thing *t) {

    t->unkC40 -= D_00239E78;
    if (t->unkC40 <= 1.0f) {
        t->unkC40 = 1.0f;
    }
    if (Zombie_CanChaseTarget(t) == 0 ||
        Zombie_ChooseActionByTargetHeight(t) == 0) {
        if (tick_actor_animation_tracks_candidate(t, t->unkC40) == 2) {
            if (--t->timer1 <= 0) {
                Enemy_EndAction(t);
            }
        } else if (t->unkD45 != 0) {
            Enemy_EndAction(t);
        }
    }
}

/* Action 1, step 0x16, sub-step 2: when its motion ends, starts the next one.
   File 1 only. */
void Zombie_ActAtMarkNext(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0xA, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Action 1, step 0x16, sub-step 3: plays its motion as many times as it has to, then starts the get-up motion.
   File 1 only. */
void Zombie_ActAtMarkCycles(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->timer1 <= 0) {
            t->act[2]++;
            Zombie_SetMotionBlend(t, 0x36, 0);
            activate_actor_animation_track_banks(t);
        }
    }
}

/* Action 1, step 0x1C, sub-step 0: starts lying in its waiting motion.
   File 1 only. */
void Zombie_LieAfterGrabStart(Thing *t) {
    t->act[2]++;
    Zombie_SetMotionBlend(t, 0x33, 0);
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0x1D, sub-step 2: steps to its route point and starts the next motion when this one ends; picks
   what to do next when its target is gone.
   File 1 only. */
void Zombie_GoToTargetNodeLoop(Thing *t) {
    DrawObjFull *p = t->target;

    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        /* @bug: keeps bit 0 and clears the rest; the same step elsewhere (Zombie_ApproachObstacleNext) clears bit 0. */
        t->parts[33] &= 1;
        Zombie_SetMotionBlend(t, 0x58, 0);
        activate_actor_animation_track_banks(t);
    }
    if (p == NULL) {
        Enemy_EndAction(t);
        return;
    }
    if (!(p->status & 0x20000000)) {
        Enemy_EndAction(t);
        return;
    }
    Zombie_StepTowardPoint(t, (f32 *)t->unkC44, 10.0f);
}

/* Action 1, step 0x24, sub-step 0: starts lying in its waiting motion.
   File 1 only. */
void Zombie_LieForAWhileStart(Thing *t) {
    t->act[2]++;
    Zombie_SetMotionBlend(t, 0x33, 0);
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0x25: slides back to the place it was saved at over 20 frames (position and heading in equal
   parts), in the walk motion, or the turning one when far, then goes back to the saved action, step and timers.
   File 1 only. */
void Zombie_SlideBackToSavedPlace(Thing *t) {
    u8 step;
    s16 n;

    t->moveFlags = 5;
    t->unkC82 = 1;
    step = t->act[2];
    switch (step) {
    case 0:
        t->act[2] = step + 1;
        t->slideTime = 20;
        t->slideStep[0] /= (f32)t->slideTime;
        t->slideStep[1] /= (f32)t->slideTime;
        t->slideStep[2] /= (f32)t->slideTime;
        t->slideTurn /= S16Val(t->slideTime);
        if (((SavedTargetThing *)t)->farBand != 0) {
            Zombie_SetMotionBlend(t, 8, 0);
            activate_actor_animation_track_banks(t);
        } else {
            Zombie_SetMotionBlend(t, 5, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, t->slideStep, t->pos);
        t->rot[1] += t->slideTurn;
        n = t->slideTime - 1;
        t->slideTime = n;
        if (n <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            *(s16 *)t->unkC = t->unkCC6;
            t->timer1 = t->unkCC8;
        }
        break;
    }
}

/* Action 2 (grab): runs the function of its current step, which needs a target except for step 11.
   File 1 only. */
void Zombie_RunGrab(Thing *t) {
    void *target;
    s32 state;

    state = t->act[1];
    target = t->target;
    if (state == 0xB || target != NULL) {
        D_006E4AB0[(u8)state](t);
    }
}

/* Action 2, step 0 (first kind of hold): runs the function of its current sub-step, or picks another action when
   its target gets free during sub-steps 2 to 5.
   File 1 only. */
void Zombie_GrabA(Thing *t) {
    DrawObjFull *p = t->target;
    u8 phase;

    t->moveFlags = 0x2C;
    if (p->motionKind != 0xB0) {
        phase = t->act[2];
        if (phase > 1 && phase < 6) {
            select_actor_action_one_variant_from_session_mode_zero_candidate(t);
            return;
        }
    }
    D_006E5440[t->act[2]](t, p);
}

/* Action 2, step 0, sub-step 4: when its motion ends, starts the biting motion, four times over.
   File 1 only. */
void Zombie_GrabAStartBites(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->timer1 = 4;
        Zombie_SetMotionBlend(t, 0x5F, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Action 2, step 0, sub-step 6: plays its biting motion to the end; at its mark the zombie itself loses 500
   health (never its last; why a bite costs the zombie health is not known) and shows the bite effect.
   File 1 only. */
void Zombie_GrabABite(Thing *t) {
    t->moveFlags &= 0xFFDF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        return;
    }
    if (*(s16 *)t->unk10 != 0 && !(t->layers[0].frame < (f32)*(s16 *)t->unk10)) {
        *(s16 *)t->unk10 = 0;
        t->hp -= 0x1F4;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        Zombie_ShowBiteEffect(t);
    }
}

/* Action 2, step 0, sub-step 7: stays at a fixed place beside its target and, when its motion ends, goes on to sub-
   step 6.
   File 1 only. */
void Zombie_GrabAFollowTarget(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E5480;

    flvecRotY(kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x52, 0);
    }
}

/* Action 2, step 1 (second kind of hold): runs the function of its current sub-step, or picks another action when
   its target gets free during sub-steps 2 to 5.
   File 1 only. */
void Zombie_GrabB(Thing *t) {
    DrawObjFull *p = t->target;
    u8 phase;

    t->moveFlags = 0x2C;
    if (p->motionKind != 0xB0) {
        phase = t->act[2];
        if (phase > 1 && phase < 6) {
            select_actor_action_one_variant_from_session_mode_zero_candidate(t);
            return;
        }
    }
    D_006E54A0[t->act[2]](t, p);
}

/* Action 2, step 1, sub-step 0: sets a wait of one second.
   File 1 only. */
void Zombie_GrabBStart(Thing *t) {
    t->act[2]++;
    *(s16 *)t->unk10 = 0x3C / gFrameStep;
}

/* Action 2, step 1, sub-step 4: when its motion ends, starts the biting motion, four times over.
   File 1 only. */
void Zombie_GrabBStartBites(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->timer1 = 4;
        Zombie_SetMotionBlend(t, 0x5F, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Action 2, step 1, sub-step 6: plays its biting motion to the end; at its mark the zombie itself loses 500
   health (never its last; why a bite costs the zombie health is not known) and shows the bite effect.
   File 1 only. */
void Zombie_GrabBBite(Thing *t) {
    t->moveFlags &= 0xFFDF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        return;
    }
    if (*(s16 *)t->unk10 != 0 && !(t->layers[0].frame < (f32)*(s16 *)t->unk10)) {
        *(s16 *)t->unk10 = 0;
        t->hp -= 0x1F4;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        Zombie_ShowBiteEffect(t);
    }
}

/* Action 2, step 1, sub-step 7: stays at a fixed place beside its target and, when its motion ends, goes on to sub-
   step 6.
   File 1 only. */
void Zombie_GrabBFollowTarget(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E54E0;

    flvecRotY(kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2] = 6;
        Zombie_SetMotionBlend(t, 0x52, 0);
    }
}

/* Action 2, step 2 (third kind of hold): runs the function of its current sub-step, or goes to action 1, step 0x1C
   when its target gets free during sub-steps 2 to 4.
   File 1 only. */
void Zombie_GrabC(Thing *t) {
    DrawObjFull *p = t->target;
    u8 step;

    t->moveFlags = 0x2C;
    if (p->motionKind != 0xB0) {
        step = t->act[2];
        if (step > 1 && step <= 4) {
            Enemy_EnterState(t, 1, 0x1C);
            return;
        }
    }
    D_006E54F0[t->act[2]](t);
}

/* Action 2, step 2, sub-step 0: sets a wait of one second.
   File 1 only. */
void Zombie_GrabCStart(Thing *t) {
    t->act[2]++;
    *(s16 *)t->unk10 = 0x3C / gFrameStep;
}

/* Action 2, step 2, sub-step 2: when its motion ends, starts its biting motion, four times over.
   File 1 only. */
void Zombie_GrabCStartBites(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->timer1 = 4;
        Zombie_SetMotionBlend(t, 0x63, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Action 2, step 2, sub-steps 4 and 5: lets go of its movement flag and, when its motion ends, goes on to idling in
   action 1, step 0x24.
   File 1 only. */
void Zombie_GrabCFinish(Thing *t) {
    t->moveFlags &= 0xFFDF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        Enemy_EnterState(t, 1, 0x24);
    }
}

/* Action 2, step 4, sub-step 0: starts the lunge motion, ready to grab whoever it touches.
   File 1 only. */
void Zombie_LungeStart(Thing *t) {
    t->act[2]++;
    Zombie_SetMotionBlend(t, 0x3D, 0);
    t->grabAnswer = 0;
    t->parts[33] &= 0xFE;
    t->enemyFlags &= ~0x20;
}

/* Action 2, step 4, sub-step 1: grabs whoever it touches (first or second kind of hold) with its grab sound, or
   picks another action when its motion ends.
   File 1 only. */
void Zombie_LungeGrab(Thing *t) {
    u8 profile = t->speedRow;

    if (tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn2[profile][0]) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        return;
    }
    if (t->grabAnswer == 1 && Thing_TakeCandidateTarget(t) != 0) {
        request_spatial_actor_sound_bank12(t, 0xE, 0);
        if (t->hitWhere == 0) {
            Enemy_EnterState(t, 2, 0);
            return;
        }
        Enemy_EnterState(t, 2, 1);
    }
}

/* Action 2, step 5, sub-step 1: grabs whoever it touches (third kind of hold) with its grab sound, or picks what to
   do next when its motion ends.
   File 1 only. */
void Zombie_ReachGrabCatch(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        Enemy_EndAction(t);
        return;
    }
    if (t->grabAnswer == 1 && Thing_TakeCandidateTarget(t) != 0) {
        Enemy_EnterState(t, 2, 2);
        request_spatial_actor_sound_bank12(t, 0xE, 0);
    }
}

/* Action 2, step 6, sub-step 1: when its motion ends, turns it half round and starts the next motion.
   File 1 only. */
void Zombie_HalfTurnGrabTurn(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += (s16)0x8000;
        Zombie_SetMotion(t, 0x72, 0);
    }
}

/* Action 2, step 6, sub-step 2: from frame 12 of its turning motion, starts the lunge motion.
   File 1 only. */
void Zombie_HalfTurnGrabLunge(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (t->layers[0].frame >= 12.0f) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x3D, 0);
    }
}

/* Action 2, step 6, sub-step 4: grabs whoever it touches (first or second kind of hold) with its grab sound, or
   picks another action when its motion ends.
   File 1 only. */
void Zombie_HalfTurnGrabCatch(Thing *t) {
    u8 profile = t->speedRow;

    if (tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn2[profile][0]) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        return;
    }
    if (t->grabAnswer == 1 && Thing_TakeCandidateTarget(t) != 0) {
        request_spatial_actor_sound_bank12(t, 0xE, 0);
        if (t->hitWhere == 0) {
            Enemy_EnterState(t, 2, 0);
            return;
        }
        Enemy_EnterState(t, 2, 1);
    }
}

/* Action 2, step 8 (grab by a zombie placed beside its target): runs the function of its current sub-step, or goes
   to step 7 when its target gets free during sub-steps 2 to 4.
   File 1 only. */
void Zombie_PlacedGrab(Thing *t) {
    DrawObjFull *p = t->target;
    u8 step;

    t->moveFlags = 0x2C;
    t->unkC82 = 1;
    if (p->motionKind != 0xB0) {
        step = t->act[2];
        if (step > 1 && step <= 4) {
            Enemy_EnterState(t, 2, 7);
            return;
        }
    }
    D_006E5580[t->act[2]](t);
}

/* Action 2, step 8, sub-step 0: sets a wait of one second.
   File 1 only. */
void Zombie_PlacedGrabStart(Thing *t) {
    t->act[2]++;
    *(s16 *)t->unk10 = 0x3C / gFrameStep;
}

/* Action 2, step 8, sub-step 4: when its motion ends, lets its target go with its answer set to 2 and hides (action
   5, step 0x11), telling the others.
   File 1 only. */
void Zombie_PlacedGrabEnd(Thing *t) {
    DrawObjFull *p = t->target;

    t->unkC82 = 0;
    t->noHitTimer = 0xFF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        p->unkB1C[2] = 2;
        Enemy_EnterState(t, 5, 0x11);
        t->unkC2B = 0x11;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
    }
}

/* Action 2, step 9, sub-step 1: when its motion ends, turns it half round and starts the next motion.
   File 1 only. */
void Zombie_TurnAttackTurn(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += (s16)0x8000;
        Zombie_SetMotion(t, 0x72, 0);
    }
}

/* Action 2, step 9, sub-step 2: from frame 12 of its turning motion, starts its attack motion.
   File 1 only. */
void Zombie_TurnAttackStrike(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (t->layers[0].frame >= 12.0f) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x6D, 0);
    }
}

/* Action 2, step 9, sub-step 3: turns to the heading it noted while its attack motion plays.
   File 1 only. */
void Zombie_TurnAttackFace(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (Enemy_TurnYawLimited(t, (s16)(*(s16 *)t->unk10 - t->rot[1]),
                                                                   0x800) != 0) {
        t->act[2]++;
    }
}

/* Action 2, step 0xC, sub-step 1: when its motion ends, turns it half round and starts the next motion.
   File 1 only. */
void Zombie_TurnSwipeTurn(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += (s16)0x8000;
        Zombie_SetMotion(t, 0x72, 0);
    }
}

/* Action 2, step 0xC, sub-step 2: from frame 12 of its turning motion, starts its swipe motion.
   File 1 only. */
void Zombie_TurnSwipeStrike(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (t->layers[0].frame >= 12.0f) {
        t->act[2]++;
        Zombie_SetMotionBlend(t, 0x73, 0);
    }
}

/* Action 2, step 0xC, sub-step 3: turns to the heading it noted while its swipe motion plays at 1.5 times its speed.
   File 1 only. */
void Zombie_TurnSwipeFace(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.5f);
    if (Enemy_TurnYawLimited(t, (s16)(*(s16 *)t->unk10 - t->rot[1]),
                                                                   0x800) != 0) {
        t->act[2]++;
    }
}

/* Action 3 (hit reaction), step 5: plays its hit motion, then picks what to do next.
   File 1 only. */
void Zombie_PlayHitMotion(Thing *t) {
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] |= 1;
        Zombie_SetMotionBlend(t, 0x1B, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Enemy_EndAction(t);
        }
        break;
    }
}

/* Action 4 (down), step 3: gets up in its get-up motion, without blending, and goes back to idling (action 1, step
   0); on a slope the pushes on it fade from frame 50.
   File 1 only. */
void Zombie_GetUpNoBlend(Thing *t) {

    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 1;
        Zombie_SetMotion(t, 0x36, 0);
        tick_actor_animation_tracks_candidate(t, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->posture = 0;
            Enemy_EnterState(t, 1, 0);
        } else if (t->unkD45 != 0 && !(t->layers[0].frame <= 50.0f)) {
            Zombie_DecayPushes(t);
        }
        break;
    }
}

/* Action 4, steps 0xA and 0xB, sub-step 3: stays hidden until its enemy set is ready to respawn; then, if the room
   has a respawn point for it, it goes there with full health and starts an action there.
   File 1 only. */
void Zombie_RespawnAtRoomPoint(Thing *t) {
    RelocRecord *r;

    t->moveFlags |= 1;
    t->visible = 0;
    if (gEnemySetTimer[t->set] == 0xFF) {
        r = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(t->scenario, gRoomVariant[t->scenario],
                                                                               t->params[9]);
        if (r != NULL) {
            gEnemySets[t->set].dead = 0;
            gEnemySets[t->set].unk43[0] = r->unk1;
            t->pos[0] = r->pos[0];
            t->pos[1] = r->pos[1];
            t->pos[2] = r->pos[2];
            t->rot[1] = r->yaw;
            t->hp = t->maxHp;
            t->unkD7B = 0;
            t->noFloor = 1;
            Enemy_EnterState(t, 0xA,
                                                                                                         r->state);
        }
    }
}

/* Action 4, step 0xC: gets up in its get-up motion, blending into it, and goes back to idling (action 1, step 0);
   on a slope the pushes on it fade from frame 50.
   File 1 only. */
void Zombie_GetUpBlend(Thing *t) {

    t->moveFlags = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 1;
        Zombie_SetMotionBlend(t, 0x36, 0);
        tick_actor_animation_tracks_candidate(t, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->posture = 0;
            Enemy_EnterState(t, 1, 0);
        } else if (t->unkD45 != 0 && !(t->layers[0].frame <= 50.0f)) {
            Zombie_DecayPushes(t);
        }
        break;
    }
}

/* Action 5, step 0x1A: hidden until its enemy set may start; then it lies in its lying motion, from a random frame,
   for that set's delay and goes on lying (action 1, step 0xC).
   File 1 only. */
void Zombie_WaitHiddenThenLieStill(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 1;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 6;
        t->visible = 0;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->visible = 1;
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Zombie_SetMotionFromFrame(t, 0x61, 0, (f32)(random_number(1) % 70));
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            Enemy_ClearAndSendEvent(t, 0);
            t->act[0] = 1;
            t->act[1] = 0xC;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Action 7 (door), step 0, sub-step 3: after a wait, goes through the door into the next room; with no door switch
   it starts step 2, and a switch of kind 0 makes it pick what to do next.
   File 1 only. */
void Zombie_LeaveByDoor(Thing *t) {
    LinkView *v = (LinkView *)t;
    u8 bank;
    u8 id;
    u8 unused;

    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->timer1 <= 0) {
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(v->link, &bank, &id, &unused) == 0) {
            Enemy_EnterState(t, 7, 2);
            return;
        }
        if (bank == 0) {
            Enemy_EndAction(t);
            return;
        }
        Zombie_FinishRouteToDoor(t, id, v->link);
    }
}

/* Action 7, step 0, sub-step 5: after a wait, starts its walking motion and sets the door going.
   File 1 only. */
void Zombie_OpenDoorAfterWait(Thing *t) {

    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->timer1 <= 0) {
        t->act[2] = 3;
        t->timer1 = 0x3C;
        Zombie_SetMotionBlend(t, 8, 0);
        activate_actor_animation_track_banks(t);
        choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, (u8)t->doorId);
    }
}

/* Action 7, step 1, sub-step 2: looks 60 units ahead for a zone of kind 1: for one of type 7 it starts a walking
   motion chosen by the slope, for two seconds; for any other it picks what to do next.
   File 1 only. */
void Zombie_ProbeZoneAhead(Thing *t) {
    f32 v[3];
    f32 r[3];
    s8 dir;

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 60.0f;
    Thing_RotateVector(t, v, r);
    v[0] = t->pos[0] + r[0];
    v[1] = t->pos[1] + r[1];
    v[2] = t->pos[2] + r[2];
    Zone_Trigger(50.0f, v, t, 1);
    if (t->doorPending != 0) {
        switch (t->doorAction) {
        case 7:
            t->act[2]++;
            dir = t->unkD45;
            if (dir == 1) {
                t->act[3] = 1;
                Zombie_SetMotionBlend(t, 0xC, 0);
            } else if (dir == -1) {
                t->act[3] = 2;
                Zombie_SetMotionBlend(t, 0xE, 0);
            } else {
                t->act[3] = 0;
                Zombie_SetMotionBlend(t, 8, 0);
            }
            activate_actor_animation_track_banks(t);
            t->timer1 = 0x78 / gFrameStep;
            FIELD(t, s8, VER(0xD7A, 0xD7A)) = 1;
            t->noHitTimer = 0xFF;
            break;
        default:
            Enemy_EndAction(t);
            break;
        }
    }
}

/* Action 7, step 3, sub-step 0: starts its idle motion.
   File 1 only. */
void Zombie_ClearDoorwayStart(Thing *t) {
    t->act[2]++;
    Zombie_SetMotionBlend(t, 0, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Action 7, step 3, sub-step 1: looks 60 units ahead for a zone of kind 4: one of type 1 to 7 makes it start step
   0; with none it picks what to do next. At the end of its motion it attacks its target when it can.
   File 1 only. */
void Zombie_ProbeBlockedZoneAhead(Thing *t) {
    f32 v[3];
    f32 r[3];

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 60.0f;
    Thing_RotateVector(t, v, r);
    v[0] = t->pos[0] + r[0];
    v[1] = t->pos[1] + r[1];
    v[2] = t->pos[2] + r[2];
    Zone_Trigger(50.0f, v, t, 4);
    if (t->doorPending != 0) {
        switch (t->doorAction) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            Enemy_EnterState(t, 7, 0);
            break;
        }
    } else {
        Enemy_EndAction(t);
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1 &&
        Zombie_CanChaseTarget(t) != 0) {
        Zombie_ChooseActionByTargetHeight(t);
    }
}

/* Action 7, steps 4 and 6, sub-step 7: waits for the switch of its enemy set: in state 1 or 6 it shows its shadow
   and goes back to sub-step 1 with a wait from a table, in states 2 to 4 it goes on to sub-step 4.
   File 1 only. */
void Zombie_WaitForDoorSwitch(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(gEnemySets[t->set].unk23[1])) {
    case 1:
    case 6:
        t->act[2] = 1;
        t->shadow = 1;
        FIELD(t, s8, VER(0xD7A, 0xD7A)) = 1;
        t->timer1 = D_006E56E0[D_0071A06E[t->set].v];
        Zombie_SetMotionBlend(t, 8, 0);
        activate_actor_animation_track_banks(t);
        return;
    case 2:
    case 3:
    case 4:
        t->act[2] = 4;
        Zombie_SetMotionBlend(t, 0x57, 0);
    case 0:
    case 5:
    default:
        return;
    }
}

/* Kind 5 zombies: picks how to idle: walk its route (step 1) when it is in its zone, else patrol (step 0xA).
   File 1 only. */
void Zombie_ChooseIdleStep(Thing *t) {
    if (FIELD(t, s16, VER(0xD60, 0xD60)) != 0) {
        t->nextStep = 1;
    } else {
        t->nextStep = 0xA;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}

/* Picks the step of action 1 for going to its target: a slope step on a slope, else the plain walk (step 4).
   File 1 only. */
void Zombie_ChooseGoToTargetStep(Thing *t) {
    s8 mode = t->unkD45;

    if (mode == 1) {
        t->act[1] = 7;
    } else if (mode == -1) {
        t->act[1] = 8;
    } else {
        t->act[1] = 4;
    }
}

/* Action 3, step 0: picks one of the hit motions at random, from one of two lists by where the hit landed.
   File 1 only. */
void Zombie_PickFlinchMotion(Thing *t) {
    List3 a;
    List3 b;
    s32 r;

    if (t->hitWhere == 0) {
        a = D_0023AE48;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &a);
    } else {
        b = D_0023AE50;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &b);
    }
    if (r != 0) {
        r -= 0x12C;
    }
    t->act[1] = 0;
    t->act[3] = r;
}

/* Picks one of the motions for a hit that knocks it down, at random from one of two lists by where the hit landed:
   action 3 step 4, or action 1 step 0 when none will do. It makes its hit sound unless it is set not to.
   File 1 only. */
void Zombie_PickStagger(Thing *t) {
    List2 a;
    List2 b;
    s32 r;
    s32 d;
    s32 v;

    if (t->hitWhere == 0) {
        a = D_0023AE58;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &a);
    } else {
        b = D_0023AE5C;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &b);
    }
    switch (r) {
    case 0x140:
        d = 4;
        v = 0;
        break;
    case 0x141:
        d = 4;
        v = 1;
        break;
    default:
        t->act[0] = 1;
        d = 0;
        v = 0;
        break;
    }
    t->act[1] = d;
    t->act[3] = v;
    if (t->pad120[0x13E - 0x120] == 0) {
        request_spatial_actor_sound_bank12(t, 0xA, 0);
    }
}
