/* BOTH GAMES | game > enemies > crow > crow.c */
/* The crow (enemy type 5).
 *
 * It stands or flies. act[0] is its action, act[1] the step of that action and act[2] where in the step it is. Which
 * function runs each step in this file:
 *
 *   action 0, starting   Crow_Init
 *   action 1, moving     Crow_RunMoveAction
 *                          step 0 Crow_MoveStep0, 1 Crow_MoveStep1, 2 Crow_MoveStep2, 6 Crow_MoveStep6,
 *                          7 Crow_TakeOffStep, 10 Crow_ClimbAwayStep, 13 Crow_GlideToSentPose
 *                          (steps 3 and 4 are in crow_idle_steps_and_helpers.c)
 *   action 2, attacking  Crow_Attack
 *   action 3, hurt       Crow_RunHurtAction: step 0 Crow_TakeOffAfterHitStep, steps 1 and 2 Crow_HurtAndTakeOffStep
 *   action 4, down       Crow_Down: Crow_LieStep
 *   action 5, away       Crow_Waiting: steps 0 and 1 Crow_CircleStep, step 3 Crow_HideStep
 *
 * How it picks its next step and changes motion is in crow_motion_and_next_step.c. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "crow.h"
#include "enemy_update.h"
#include "model.h"

extern void (*D_006D7FB0[])(Thing *t);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 Thing_PickTarget(Thing *t, s32 range);

void activate_actor_animation_track_banks(Thing *t);

extern void (*jtbl_006D8000[])(Thing *t);
extern void (*jtbl_006D7FE8[])(Thing *t);
extern void (*jtbl_006D8020[])(Thing *t);
extern void (*jtbl_23A930)(Thing *t);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);

extern DrawObjFull gPlayers[];
extern Npc gNpcPool[];

s8 Thing_Notices(Thing *t, DrawObjFull *target, u32 range, s32 a, f32 far);
extern EnemySet gEnemySets[];
extern u8 gFrameStep;

extern void *D_0023AC6C[];
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
extern f32 D_00239D7C;
#define CROW_DIVE_ACCEL_Y D_00239D7C
#else
#define CROW_DIVE_ACCEL_Y 0.2f
#endif
extern Vec4f **D_006F4C94[];
void *memset(void *p, int c, int n);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
s32 Coll_IsLineBlocked(const f32 *a, const f32 *b, s32 c, s32 d);

#ifdef VERSION_F2
void Crow_DiveAndLand();

void Crow_HideStepF2();

void Crow_HurtAndTakeOffStepF2();

void Crow_RecoilAndFlyOff();

void Crow_WaitReleaseTakeOff();

void Crow_DropToFloorF2();

void tick_variant_e_stand_sequence();
#else
void Crow_PeckGrabbedPlayer();
#endif

#ifdef VERSION_F2
void (*D_0071A1E0[8])(Enemy *t) = {
    (void (*)(Enemy *t))0x5b8520, (void (*)(Enemy *t))Crow_HurtAndTakeOffStepF2,
    (void (*)(Enemy *t))Crow_HurtAndTakeOffStepF2, (void (*)(Enemy *t))Crow_RecoilAndFlyOff,
    (void (*)(Enemy *t))Crow_DiveAndLand, (void (*)(Enemy *t))Crow_DiveAndLand,
    (void (*)(Enemy *t))tick_variant_e_stand_sequence, (void (*)(Enemy *t))Crow_DropToFloorF2,
};

void (*D_0071A200[4])(Enemy *t) = {
    (void (*)(Enemy *t))0x5b9310, (void (*)(Enemy *t))0x5b9310, (void (*)(Enemy *t))Crow_WaitReleaseTakeOff,
    (void (*)(Enemy *t))Crow_HideStepF2,
};
#else
void (*jtbl_006D7FE8[3])(Enemy *t) = {
    (void (*)(Enemy *t))Crow_DivePeckStep, (void (*)(Enemy *t))Crow_DiveLatchStep,
    (void (*)(Enemy *t))Crow_PeckGrabbedPlayer,
};
#endif

#ifndef VERSION_F2
void Crow_CircleStep(Enemy *t);
void Crow_ClimbAwayStep(Enemy *t);
void Crow_DescendAndLand();
void Crow_DiveAndLand();
void Crow_DropAndTakeOff();
void Crow_DropToFloorAfterHit();
void Crow_GlideToSentPose(Enemy *t);
void Crow_HideStep(Enemy *o);
void Crow_HurtAndTakeOffStep(Enemy *t);
void Crow_IdlePeckOrLook();
void Crow_MoveStep0(Enemy *t);
void Crow_MoveStep1(Enemy *t);
void Crow_MoveStep2(Enemy *t);
void Crow_MoveStep3();
void Crow_MoveStep4();
void Crow_MoveStep6(Enemy *t);
void Crow_RecoilAndFlyOff();
void Crow_RoamFlyStep();
void Crow_TakeOffAfterHitStep(Enemy *t);
void Crow_TakeOffStep(Enemy *t);
void Crow_WaitReleaseTakeOff();
void tick_variant_e_stand_sequence();
#endif

#ifndef VERSION_F2
/* Moving and attacking. */
void (*D_006D7FB0[14])(Enemy *t) = {
    (void (*)(Enemy *t))Crow_MoveStep0, (void (*)(Enemy *t))Crow_MoveStep1, (void (*)(Enemy *t))Crow_MoveStep2,
    (void (*)(Enemy *t))Crow_MoveStep3, (void (*)(Enemy *t))Crow_MoveStep4, (void (*)(Enemy *t))Crow_IdlePeckOrLook,
    (void (*)(Enemy *t))Crow_MoveStep6, (void (*)(Enemy *t))Crow_TakeOffStep, (void (*)(Enemy *t))Crow_ChaseFlyStep,
    (void (*)(Enemy *t))Crow_DescendAndLand, (void (*)(Enemy *t))Crow_ClimbAwayStep,
    (void (*)(Enemy *t))Crow_DropAndTakeOff, (void (*)(Enemy *t))Crow_RoamFlyStep,
    (void (*)(Enemy *t))Crow_GlideToSentPose,
};

/* After a hit. */
void (*jtbl_006D8000[8])(Enemy *t) = {
    (void (*)(Enemy *t))Crow_TakeOffAfterHitStep, (void (*)(Enemy *t))Crow_HurtAndTakeOffStep,
    (void (*)(Enemy *t))Crow_HurtAndTakeOffStep, (void (*)(Enemy *t))Crow_RecoilAndFlyOff,
    (void (*)(Enemy *t))Crow_DiveAndLand, (void (*)(Enemy *t))Crow_DiveAndLand,
    (void (*)(Enemy *t))tick_variant_e_stand_sequence, (void (*)(Enemy *t))Crow_DropToFloorAfterHit,
};

/* Waiting. */
void (*jtbl_006D8020[4])(Enemy *t) = {
    (void (*)(Enemy *t))Crow_CircleStep, (void (*)(Enemy *t))Crow_CircleStep,
    (void (*)(Enemy *t))Crow_WaitReleaseTakeOff, (void (*)(Enemy *t))Crow_HideStep,
};
#endif

#ifndef VERSION_F2
typedef struct {
    s8 bank;
    u8 pad1[3];
    s16 frame0;
    s16 frame1;
} CategoryMot8F1;
#endif

#ifndef VERSION_F2
CategoryMot8F1 D_006D7EA0[27] = {
    { 0, { 0, 0, 0 }, 100, 0 },
    { 0, { 0, 101, 0 }, 0, 0 },
    { 102, { 0, 0, 0 }, 0, 110 },
    { 0, { 0, 0, 0 }, 111, 0 },
    { 0, { 0, 112, 0 }, 0, 0 },
    { 120, { 0, 0, 0 }, 0, 121 },
    { 0, { 0, 0, 0 }, 122, 0 },
    { 0, { 0, 123, 0 }, 0, 0 },
    { 44, { 1, 0, 0 }, 0, 301 },
    { 0, { 0, 0, 0 }, 302, 0 },
    { 0, { 0, 47, 1 }, 0, 0 },
    { 48, { 1, 0, 0 }, 0, 305 },
    { 0, { 0, 0, 0 }, 306, 0 },
    { 0, { 0, 51, 1 }, 0, 0 },
    { 52, { 1, 0, 0 }, 0, 309 },
    { 0, { 0, 0, 0 }, 311, 0 },
    { 0, { 0, 57, 1 }, 0, 0 },
    { 59, { 1, 0, 0 }, 0, 330 },
    { 1, { 0, 0, 0 }, 200, 2 },
    { 0, { 0, 130, 0 }, 0, 0 },
    { -125, { 0, 0, 0 }, 0, 132 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
};
#endif

/* Action 0 of the crow: sets up its matrix, collision and hit spheres and timers. One whose set is already dead is
   put on the floor below it (or far below when there is none) in action 4; one with a waiting step starts action 5
   at it; the others stand on the floor (action 1, step 0) when they are on it, or else fly (step 8).
   File 1 only. */
void Crow_Init(Thing *t) {
    f32 to[3];
    Vec3 from;
    u8 kind;
    f32 h;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->noFloor = 1;
    t->enemyFlags |= 0x201;
    t->shadowDef = NULL;
    t->hitShape = D_0023AC6C[0];
    *(Vec4f *)&t->unkC70 = **D_006F4C94[0];
    *(Vec4f *)t->sphere = *(Vec4f *)&t->unkC70;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    t->enemyFlags |= 4;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    FIELD(t, u8, ENM(0xCE8)) = 0;
    FIELD(t, u8, ENM(0xCFC)) = 0;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    t->unkD27 = 1;
    t->lookBone = 10;
    t->unk551 = 2;
    t->timer3 = 0;
    if (gEnemySetsDead[t->set * 0x60] & 3) {
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 5;
        t->act[3] = 0;
        to[1] = -1000.0f;
        to[0] = 0.0f;
        to[2] = 0.0f;
        func_003404F0(to, to, t->pos);
        from = *(Vec3 *)t->pos;
        from.y += 100.0f;
        if (Coll_IsLineBlocked(&from.x, to, 0xFF, 0x81) == 1) {
            t->pos[1] = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        } else {
            t->pos[1] = -2000.0f;
        }
    } else {
        *(Vec3 *)&FIELD(t, f32, ENM(0xD18)) = *(Vec3 *)t->pos;
        if (t->unkC2B == 0) {
            to[1] = -1000.0f;
            to[0] = 0.0f;
            to[2] = 0.0f;
            func_003404F0(to, to, t->pos);
            from = *(Vec3 *)t->pos;
            from.y += 100.0f;
            if (Coll_IsLineBlocked(&from.x, to, 0xFF, 0x81) == 1) {
                h = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
                if (!(t->pos[1] < h + 1.0f)) {
                    Crow_SetMotion(t, 7, 20.0f);
                    activate_actor_animation_track_banks(t);
                    t->act[0] = 1;
                    t->act[1] = 8;
                    t->act[2] = 0;
                    t->act[3] = 0;
                    t->noFloor = 1;
                } else {
                    Crow_SetMotion(t, 0, 0.0f);
                    activate_actor_animation_track_banks(t);
                    t->act[0] = 1;
                    t->act[1] = 0;
                    t->act[2] = 0;
                    t->act[3] = 0;
                    t->noFloor = 0;
                }
            } else {
                Crow_SetMotion(t, 7, 20.0f);
                activate_actor_animation_track_banks(t);
                t->act[0] = 1;
                t->act[1] = 8;
                t->act[2] = 0;
                t->act[3] = 0;
                t->noFloor = 1;
            }
        } else {
            t->act[0] = 5;
            t->act[1] = t->unkC2B;
            t->act[2] = 0;
            t->act[3] = 0;
            Crow_SetMotion(t, 0, 0.0f);
            t->unkD27 = 0;
            return;
        }
    }
    Crow_StartStepTimers(t);
    t->tellOthers = 1;
}

/* Action 1 of the crow, moving: looks for targets, then runs the step from the table.
   File 1 only. */
void Crow_RunMoveAction(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0xA);
    D_006D7FB0[t->act[1]](t);
}

/* Action 1, step 0: stands in motion 0 until its timer runs out and then moves on to another step. When it notices
   someone it waits out a reaction time and goes for them if they are still there; a set timer sends it off at once.
   File 1 only. */
void Crow_MoveStep0(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = Enemy_RandomWaitFrames();
        Crow_SetMotion(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->timer1 - 1;
            t->timer1 = n;
            if (n < 0) {
                Crow_ChooseNextMoveStep(t);
            }
            break;
        }
        if (Thing_PickTarget(t, 250)) {
            t->act[2]++;
            *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
        }
        break;
    case 2:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
        } else {
            n = *(s16 *)t->unkC - 1;
            *(s16 *)t->unkC = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 250)) {
                    Crow_TakeOffOrChooseNextStep(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 1: as step 0, but plays motion 1 once instead of waiting for a timer.
   File 1 only. */
void Crow_MoveStep1(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Crow_SetMotion(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(t);
            break;
        }
        if (Thing_PickTarget(t, 250)) {
            t->act[2]++;
            *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
        }
        break;
    case 2:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
        } else {
            n = *(s16 *)t->unkC - 1;
            *(s16 *)t->unkC = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 250)) {
                    Crow_TakeOffOrChooseNextStep(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 2: as step 1, with motion 2.
   File 1 only. */
void Crow_MoveStep2(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Crow_SetMotion(t, 2, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(t);
            break;
        }
        if (Thing_PickTarget(t, 250)) {
            t->act[2]++;
            *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
        }
        break;
    case 2:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
        } else {
            n = *(s16 *)t->unkC - 1;
            *(s16 *)t->unkC = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 250)) {
                    Crow_TakeOffOrChooseNextStep(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 6: as step 0, with motion 6.
   File 1 only. */
void Crow_MoveStep6(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = Enemy_RandomWaitFrames();
        Crow_SetMotion(t, 6, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->timer1 - 1;
            t->timer1 = n;
            if (n < 0) {
                Crow_ChooseNextMoveStep(t);
            }
            break;
        }
        if (Thing_PickTarget(t, 250)) {
            t->act[2]++;
            *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
        }
        break;
    case 2:
        if (t->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(t);
        } else {
            n = *(s16 *)t->unkC - 1;
            *(s16 *)t->unkC = n;
            if (n < 0) {
                if (Thing_PickTarget(t, 250)) {
                    Crow_TakeOffOrChooseNextStep(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 7: the crow takes off. It plays motion 7 up to frame 20 and goes on to step 8.
   File 1 only. */
void Crow_TakeOffStep(Thing *t) {
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Crow_SetMotion(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].frame < 20.0f)) {
            t->unkC82 = 0;
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}

#ifdef VERSION_F1
/* Action 1, step 8: flies after its target (or the last spot where it saw one), banking around walls and holding its
   height until its step timer runs out and it chooses the next action.
   File 1 only. */
void Crow_ChaseFlyStep(CrowChaseFlyView *t) {
    Vec3 hit;
    Vec3 away;
    Vec3 nrm;
    Thing *target = t->e.target;
    s32 flag;
    f32 dist;
    s32 diff;
    s16 step;
    f32 dx;
    f32 dz;

    tick_actor_animation_tracks_candidate((Thing *)t, 1.0f);
    if (Thing_PickTarget((Thing *)t, 0xFA)) {
        t->lostTarget = 0;
    } else {
        if (t->lostTarget == 0) {
            *(Vec3 *)t->savedPos = *(Vec3 *)t->e.pos;
        }
        t->lostTarget = 1;
    }
    switch (t->e.act[2]) {
    case 0:
        t->e.act[2]++;
        t->noFloor = 1;
        t->climbVec[0] = 0.0f;
        t->climbVec[2] = 0.0f;
        t->climbVec[1] = 3.5f;
        t->e.timer2 = 180;
        if (!(t->prevAct0 == 1 && t->prevAct1 == 8)) {
            t->prevTurnStep = 0;
            t->avoidTimer = 0;
        }
        Crow_SetMotion((Thing *)t, 7, 20.0f);
        activate_actor_animation_track_banks((Thing *)t);
        /* fallthrough */
    case 1:
        t->pushActive = 1;
        Crow_MoveByMotionStep((Thing *)t);
        t->turnStep = 0;
        flag = 0;
        if (t->avoidTimer > 0) {
            if (--t->avoidTimer <= 0) {
                t->avoidTimer = 0;
            }
            t->turnStep = t->prevTurnStep;
        } else if (probe_variant_e_forward((DrawObjFull *)t, &nrm.x, &hit.x, 0, 100.0f) != 0) {
            if ((step = t->prevTurnStep) != 0) {
                if (step >= 0) {
                    t->turnStep = gFrameStep << 10;
                } else {
                    t->turnStep = (-gFrameStep) << 10;
                }
            } else {
                Vec3_Scale(&away.x, &nrm.x, 300.0f);
                func_003404F0(&away.x, &away.x, &hit.x);
                if ((s16)(func_00346C50(t->e.pos, &away.x) - t->e.rot[1]) >= 0) {
                    t->turnStep = gFrameStep << 10;
                } else {
                    t->turnStep = (-gFrameStep) << 10;
                }
            }
            t->avoidTimer = 4 / gFrameStep;
        } else {
            if (t->lostTarget != 0) {
                dx = t->savedPos[0] - t->e.pos[0];
                dz = t->savedPos[2] - t->e.pos[2];
                dist = Math_SafeSqrt(dx * dx + dz * dz);
                diff = (s16)(func_00346C50(t->e.pos, t->savedPos) - t->e.rot[1]);
            } else {
                dist = t->e.targetDist;
                diff = t->e.targetAngle;
            }
            if (dist > 125.0f && ((s16)diff >= 0x38F || (s16)diff < -0x38E)) {
                t->turnStep = S16_ClampAbs(diff, t->e.turnSpeed2);
            }
            t->avoidTimer = 0;
        }
        if (t->turnStep > 0) {
            flag = 2;
        } else if (t->turnStep < 0) {
            flag = 1;
        }
        t->e.rot[1] += t->turnStep;
        t->prevTurnStep = t->turnStep;
        if (flag != 0) {
            if ((s8)flag == 1) {
                if ((t->e.rot[2] += 0x400) >= 0x2000) {
                    t->e.rot[2] = 0x2000;
                }
            } else {
                if ((t->e.rot[2] -= 0x400) < -0x1FFF) {
                    t->e.rot[2] = -0x2000;
                }
            }
        } else if (t->e.rot[2] > 0) {
            if ((t->e.rot[2] -= 0x400) <= 0) {
                t->e.rot[2] = 0;
            }
        } else {
            if ((t->e.rot[2] += 0x400) >= 0) {
                t->e.rot[2] = 0;
            }
        }
        flag = 0;
        if (t->ceilingClamp != 0) {
            if (D_0047092C[0] - 100.0f > t->e.pos[1]) {
                func_003404F0(t->e.pos, t->e.pos, t->climbVec);
                flag = 1;
            } else if (D_0047092C[0] - 20.0f < t->e.pos[1]) {
                Vec3_Sub(t->e.pos, t->e.pos, t->climbVec);
            }
        } else if (200.0f + t->groundY > t->e.pos[1] || 200.0f + target->pos[1] >= t->e.pos[1]) {
            func_003404F0(t->e.pos, t->e.pos, t->climbVec);
            flag = 1;
        } else if (250.0f + t->groundY <= t->e.pos[1]) {
            Vec3_Sub(t->e.pos, t->e.pos, t->climbVec);
        }
        if (flag != 0) {
            if ((t->e.rot[0] -= 0x400) < -0xFFF) {
                t->e.rot[0] = -0x1000;
            }
        } else {
            if ((t->e.rot[0] += 0x400) >= 0) {
                t->e.rot[0] = 0;
            }
        }
        if (--t->e.timer2 <= 0) {
            t->e.timer2 = 180;
            if ((random_number(1) & 0xF) != 0) {
                Crow_SpawnFeatherBurst((Thing *)t, 2);
            }
        }
        if (--t->e.timer1 <= 0) {
            Crow_ChooseAction((Thing *)t);
        }
        break;
    }
}
#endif

/* Action 1, step 10: climbs away, nose up, until it is 1500 units above its floor value, then goes to action 5, step 3
   (hidden).
   File 1 only. */
void Crow_ClimbAwayStep(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->noFloor = 1;
        t->unkCC = 0.0f;
        t->unkD4 = 0.0f;
        t->unkD0 = 2.5f;
        break;
    case 1:
        t->unkC82 = 1;
        if (!(t->pos[1] < (f32)1500 + t->pushB.unk6)) {
            t->act[0] = 5;
            t->act[1] = 3;
            t->act[2] = 0;
            t->act[3] = 0;
            return;
        }
        Crow_MoveByMotionStep(t);
        /* @bug: the limit is tested against 0 and not against the height, so it never levels out before the end. */
        if ((f32)1700 + t->pushB.unk6) {
            t->pos[1] += t->unkD0;
            n = t->rot[0] - 0x400;
            t->rot[0] = n;
            if (n < -0xFFF) {
                t->rot[0] = -0x1000;
            }
        } else {
            n = t->rot[0] + 0x400;
            t->rot[0] = n;
            if (n >= 0) {
                t->rot[0] = 0;
            }
        }
        n = t->rot[2];
        if (n > 0) {
            n -= 0x400;
            t->rot[2] = n;
            if (n <= 0) {
                t->rot[2] = 0;
            }
        } else {
            n += 0x400;
            t->rot[2] = n;
            if (n >= 0) {
                t->rot[2] = 0;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 13: glides over 20 frames to the pose another machine sent, then takes its position, heading, action
   and timers.
   Both games. */
void Crow_GlideToSentPose(Thing *t) {
    t->moveFlags = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->slideTime = 20;
        t->slideStep[0] /= t->slideTime;
        t->slideStep[1] /= t->slideTime;
        t->slideStep[2] /= t->slideTime;
        t->slideTurn /= t->slideTime;
        Crow_SetMotion(t, 7, 20.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, t->slideStep, t->pos);
        t->rot[1] += t->slideTurn;
        if (--t->slideTime <= 0) {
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

/* Action 2, attacking: runs the step from the table.
   File 1 only. */
void Crow_Attack(Thing *t) {
    jtbl_006D7FE8[t->act[1]](t);
}

#ifdef VERSION_F1
/* match: -O4,s schedules direct stack float loads and omits redundant reloads in both dive attack steps. */
#pragma optimization_level 4
#pragma optimize_for_size on

/* Action 2, step 0: climbs, dives at the target's upper body to peck on contact, levels out, and returns to chasing
   in action 1, step 8.
   File 1 only. */
void Crow_DivePeckStep(CrowDiveView *t) {
    Vec3 vec;
    s16 ang[4];
    Vec3 nrm;
    Vec3 hit;
    Thing *target = t->e.target;
    f32 floorY;
    f32 d;

    if (target == NULL) {
        return;
    }
    switch (t->e.act[2]) {
    case 0:
        t->e.act[2]++;
        t->e.rot[2] = 0;
        t->e.rot[0] = 0;
        t->e.timer1 = 30 / gFrameStep;
        t->accel[1] = 4.0f;
        Crow_SetMotion((Thing *)t, 9, 0.0f);
        activate_actor_animation_track_banks((Thing *)t);
        break;
    case 1:
        t->pushActive = 1;
        t->e.pos[1] += t->accel[1];
        if (t->ceilingClamp != 0 && D_0047092C[0] - 20.0f <= t->e.pos[1]) {
            t->e.pos[1] = D_0047092C[0] - 20.0f;
        }
        t->e.rot[1] = t->e.rot[1] + S16_ClampAbs(t->e.targetAngle, t->e.turnSpeed2);
        tick_actor_animation_tracks_candidate((Thing *)t, 1.0f);
        if (--t->e.timer1 < 0) {
            t->e.act[2]++;
            Crow_SetMotion((Thing *)t, 10, 0.0f);
            activate_actor_animation_track_banks((Thing *)t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((Thing *)t, 1.0f) == 1) {
            t->e.act[2]++;
            PointToPoint(&vec.x, ((FlBone **)((Slot1468 *)target->model)->blockTable)[11]->world[3], t->e.pos);
            d = Math_SafeSqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
            Vec3_Scale(t->speed, &vec.x, 20.0f / d);
            vec = *(Vec3 *)((FlBone **)((Slot1468 *)target->model)->blockTable)[11]->world[3];
            Geom_PitchAndHeadingTo(ang, t->e.pos, &vec.x);
            t->e.rot[1] = ang[1];
            if ((t->e.rot[0] = ang[0]) < 0) {
                t->e.rot[0] = 0x10000 - t->e.rot[0];
            }
            Crow_SetMotion((Thing *)t, 11, 0.0f);
            activate_actor_animation_track_banks((Thing *)t);
            t->hitOff &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)t, 0x10, 1);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate((Thing *)t, 1.0f);
        func_003404F0(t->e.pos, t->e.pos, t->speed);
        floorY = Crow_FindFloorBelow((DrawObjFull *)t);
        if (!(floorY < t->e.pos[1])) {
            t->e.pos[1] = floorY;
        }
        if (Enemy_HasTouchedCharacter((Thing *)t)) {
            t->e.act[2]++;
            t->hitOff |= 1;
            t->e.timer1 = 10 / gFrameStep;
            /* @bug: scales accel by +1 / (timer1 + 1) instead of -1 / (timer1 + 1), speeding up during the pull-out. */
            Vec3_Scale(t->accel, t->speed, 1.0f / (f32)(t->e.timer1 + 1));
            t->pitchStep = (s16)(s32)((f32)(-t->e.rot[0]) / (f32)t->e.timer1);
        } else if (t->e.pos[1] <= ((FlBone **)((Slot1468 *)target->model)->blockTable)[21]->world[3][1] ||
                   probe_variant_e_forward((DrawObjFull *)t, &nrm.x, &hit.x, 0, 70.0f) != 0) {
            t->e.act[2]++;
            t->hitOff |= 1;
            t->e.timer1 = 10 / gFrameStep;
            Vec3_Scale(t->accel, t->speed, 1.0f / (f32)(t->e.timer1 + 1));
            t->pitchStep = (s16)(s32)((f32)(-t->e.rot[0]) / (f32)t->e.timer1);
            Crow_SetMotion((Thing *)t, 13, 0.0f);
            activate_actor_animation_track_banks((Thing *)t);
        }
        break;
    case 4:
        func_003404F0(t->e.pos, t->e.pos, t->speed);
        func_003404F0(t->speed, t->speed, t->accel);
        floorY = Crow_FindFloorBelow((DrawObjFull *)t);
        if (!(floorY < t->e.pos[1])) {
            t->e.pos[1] = floorY;
        }
        t->e.rot[0] += t->pitchStep;
        if (--t->e.timer1 <= 0) {
            t->e.act[2]++;
            t->e.rot[0] = 0;
            SetVector((Vec3 *)t->accel, 0.0f, CROW_DIVE_ACCEL_Y, 0.0f);
            SetVector((Vec3 *)t->speed, 0.0f, 0.0f, 0.0f);
            Crow_SetMotion((Thing *)t, 12, 0.0f);
            activate_actor_animation_track_banks((Thing *)t);
        }
        break;
    case 5:
        func_003404F0(t->e.pos, t->e.pos, t->speed);
        func_003404F0(t->speed, t->speed, t->accel);
        floorY = Crow_FindFloorBelow((DrawObjFull *)t);
        if (!(floorY < t->e.pos[1])) {
            t->e.pos[1] = floorY;
        }
        if (tick_actor_animation_tracks_candidate((Thing *)t, 1.0f) == 1) {
            t->e.rot[1] -= 0x8000;
            Crow_SetMotion((Thing *)t, 7, 20.0f);
            activate_actor_animation_track_banks((Thing *)t);
            Crow_StartAction((Thing *)t, 1, 8);
        }
        break;
    }
}

/* Action 2, step 1: climbs, dives at the target to latch on in action 2, step 2 when grabAnswer confirms contact, or
   pulls out and returns to chasing in action 1, step 8.
   File 1 only. */
void Crow_DiveLatchStep(CrowDiveView *t) {
    Vec3 vec;
    s16 ang[4];
    Vec3 nrm;
    Vec3 hit;
    Thing *target = t->e.target;
    f32 floorY;
    f32 d;

    if (target == NULL) {
        return;
    }
    switch (t->e.act[2]) {
    case 0:
        t->e.act[2]++;
        t->e.rot[2] = 0;
        t->e.rot[0] = 0;
        t->e.timer1 = 30 / gFrameStep;
        t->accel[1] = 4.0f;
        Crow_SetMotion((Thing *)t, 9, 0.0f);
        activate_actor_animation_track_banks((Thing *)t);
        break;
    case 1:
        t->pushActive = 1;
        t->e.pos[1] += t->accel[1];
        if (t->ceilingClamp != 0 && D_0047092C[0] - 20.0f <= t->e.pos[1]) {
            t->e.pos[1] = D_0047092C[0] - 20.0f;
        }
        t->e.rot[1] = t->e.rot[1] + S16_ClampAbs(t->e.targetAngle, t->e.turnSpeed2);
        tick_actor_animation_tracks_candidate((Thing *)t, 1.0f);
        if (--t->e.timer1 < 0) {
            t->e.act[2]++;
            Crow_SetMotion((Thing *)t, 10, 0.0f);
            activate_actor_animation_track_banks((Thing *)t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((Thing *)t, 1.0f) == 1) {
            t->e.act[2]++;
            PointToPoint(&vec.x, ((FlBone **)((Slot1468 *)target->model)->blockTable)[21]->world[3], t->e.pos);
            d = Math_SafeSqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
            Vec3_Scale(t->speed, &vec.x, 20.0f / d);
            vec = *(Vec3 *)((FlBone **)((Slot1468 *)target->model)->blockTable)[11]->world[3];
            Geom_PitchAndHeadingTo(ang, t->e.pos, &vec.x);
            t->e.rot[1] = ang[1];
            if ((t->e.rot[0] = ang[0]) < 0) {
                t->e.rot[0] = 0x10000 - t->e.rot[0];
            }
            Crow_SetMotion((Thing *)t, 11, 0.0f);
            activate_actor_animation_track_banks((Thing *)t);
            t->e.grabAnswer = 0;
            t->hitOff &= ~1;
            attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)t, 0x11, 1);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate((Thing *)t, 1.0f);
        func_003404F0(t->e.pos, t->e.pos, t->speed);
        floorY = Crow_FindFloorBelow((DrawObjFull *)t);
        if (!(floorY < t->e.pos[1])) {
            t->e.pos[1] = floorY;
        }
        if (t->e.grabAnswer == 1) {
            if (Crow_TargetContactActor((Thing *)t)) {
                Crow_StartAction((Thing *)t, 2, 2);
            }
        } else if (t->e.pos[1] <= ((FlBone **)((Slot1468 *)target->model)->blockTable)[21]->world[3][1] ||
                   probe_variant_e_forward((DrawObjFull *)t, &nrm.x, &hit.x, 0, 70.0f) != 0) {
            t->e.act[2]++;
            t->hitOff |= 1;
            t->e.timer1 = 10 / gFrameStep;
            /* @bug: scales accel by +1 / (timer1 + 1) instead of -1 / (timer1 + 1), speeding up during the pull-out. */
            Vec3_Scale(t->accel, t->speed, 1.0f / (f32)(t->e.timer1 + 1));
            t->pitchStep = (s16)(s32)((f32)(-t->e.rot[0]) / (f32)t->e.timer1);
            Crow_SetMotion((Thing *)t, 13, 10.0f);
            activate_actor_animation_track_banks((Thing *)t);
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate((Thing *)t, 1.0f);
        func_003404F0(t->e.pos, t->e.pos, t->speed);
        func_003404F0(t->speed, t->speed, t->accel);
        floorY = Crow_FindFloorBelow((DrawObjFull *)t);
        if (!(floorY < t->e.pos[1])) {
            t->e.pos[1] = floorY;
        }
        t->e.rot[0] += t->pitchStep;
        if (--t->e.timer1 <= 0) {
            t->e.act[2]++;
            t->e.rot[0] = 0;
            SetVector((Vec3 *)t->accel, 0.0f, CROW_DIVE_ACCEL_Y, 0.0f);
            SetVector((Vec3 *)t->speed, 0.0f, 0.0f, 0.0f);
            Crow_SetMotion((Thing *)t, 12, 0.0f);
            activate_actor_animation_track_banks((Thing *)t);
        }
        break;
    case 5:
        func_003404F0(t->e.pos, t->e.pos, t->speed);
        func_003404F0(t->speed, t->speed, t->accel);
        floorY = Crow_FindFloorBelow((DrawObjFull *)t);
        if (!(floorY < t->e.pos[1])) {
            t->e.pos[1] = floorY;
        }
        if (tick_actor_animation_tracks_candidate((Thing *)t, 1.0f) == 1) {
            t->e.rot[1] -= 0x8000;
            Crow_SetMotion((Thing *)t, 7, 20.0f);
            activate_actor_animation_track_banks((Thing *)t);
            Crow_StartAction((Thing *)t, 1, 8);
        }
        break;
    }
}

#pragma optimize_for_size reset
#pragma optimization_level reset
#endif

/* Takes the player or NPC that the crow's contact record names as its target; returns 0 when there is none. The name
   is a guess.
   File 1 only. */
s32 Crow_TargetContactActor(Thing *o) {
    void *p;

    switch (o->parts[35]) {
    case 0:
        p = &gPlayers[o->parts[36]];
        break;
    case 1:
        p = &gNpcPool[o->parts[36]];
        break;
    default:
        p = NULL;
        break;
    }
    if (p == NULL) {
        o->grabAnswer = 0;
        return 0;
    }
    o->targetIndex = o->foundIndex;
    o->found = p;
    o->target = p;
    return 1;
}

/* Action 3, hurt: raises the hurt flag of its set and runs the step from the table.
   File 1 only. */
#ifdef VERSION_F2
extern void (*D_0071A1E0[])(Thing *t);
extern void (*D_0071A200[])(Thing *t);
void Crow_StartActionF2(Thing *t, s32 act, s32 step);
#endif
/* Both games. */
void Crow_RunHurtAction(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
#ifdef VERSION_F2
    D_0071A1E0[t->act[1]](t);
#else
    jtbl_006D8000[t->act[1]](t);
#endif
}

/* Action 3, step 0: plays motion 0x10, then takes to the air (action 1, step 8) with motion 7 from frame 20.
   Both games. */
void Crow_TakeOffAfterHitStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Crow_SetMotion(t, 0x10, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Crow_SetMotion(t, 7, 20.0f);
            activate_actor_animation_track_banks(t);
#ifdef VERSION_F2
            Crow_StartActionF2(t, 1, 8);
#else
            Crow_StartAction(t, 1, 8);
#endif
        }
        break;
    }
}

/* Action 3, steps 1 and 2: plays motions 0x18, 0x14 and 0x16 one after another, then takes to the air like step 0.
   File 1 only. */
void Crow_HurtAndTakeOffStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Crow_SetMotion(t, 0x18, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Crow_SetMotion(t, 0x14, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            Crow_SetMotion(t, 0x16, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Crow_SetMotion(t, 7, 20.0f);
            activate_actor_animation_track_banks(t);
            Crow_StartAction(t, 1, 8);
        }
        break;
    }
}

/* Action 4, down: marks the crow as down and out of reach and runs the step from the table.
   Both games. */
void Crow_Down(Thing *t) {
    t->moveFlags |= 4;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    (&jtbl_23A930)[t->act[1]](t);
}

/* Action 4: lies in motion 0x15, which loops; phase 5 starts it again.
   Both games. */
void Crow_LieStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Crow_SetMotion(t, 0x15, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 1;
        Crow_SetMotion(t, 0x15, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Action 5, away: runs the step from the table.
   Both games. */
void Crow_Waiting(Thing *t) {
#ifdef VERSION_F2
    D_0071A200[t->act[1]](t);
#else
    jtbl_006D8020[t->act[1]](t);
#endif
}

/* Action 5, steps 0 and 1: hidden until its set starts, then flies in circles with motion 7, turning at the rate its
   parameters give.
   Both games. */
void Crow_CircleStep(Thing *t) {
    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->visible = 1;
            Crow_SetMotion(t, 7, 20.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->rot[1] += (s16)((s8)t->params[5] << 8);
        break;
    }
}

/* Action 5, step 3: hides the crow, takes it out of play and marks its set.
   File 1 only. */
void Crow_HideStep(Thing *o) {
    o->visible = 0;
    o->moveFlags = 0x1F;
    o->noHitTimer = 0xFF;
    o->noFloor = 1;
    o->enemyFlags |= 0x209;
    o->unkC2B = 3;
    gEnemySets[o->set].hiddenStep = 3;
}

#ifdef VERSION_F2
void func_006F70D0(Thing *t);
#endif

/* Chooses what to do about its target: keeps flying (action 1, step 8) when the target is in a state it ignores, is in
   action 5 or is not noticed within 800 units; otherwise attacks (action 2), with step 0 ten times in 16. With its
   timer set it climbs away.
   File 2 backs off while the crow count is under 250 or the target is busy (status 0x8DC8).
   Both games. */
void Crow_ChooseAction(Thing *t) {
    DrawObjFull *target = t->target;

    if (target != NULL) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->timer3 != 0) {
            t->act[0] = 1;
            t->act[1] = 0xA;
#ifdef VERSION_F2
        /* File 2 backs off while the crow's own count is under 250 or the target is busy. */
        } else if (((s16 (*)[10])((u8 *)t + 0xC00))[FIELD(t, u8, 0xC42)][FIELD(t, u8, 0xC43)] < 250 ||
                   (target->status & 0x8DC8)) {
#else
        } else if ((target->status & 0x2000178) || target->act[0] == 5) {
#endif
            t->act[0] = 1;
            t->act[1] = 8;
        } else if (!Thing_Notices(t, target, 0x10000, 10, 800.0f)) {
            t->act[0] = 1;
            t->act[1] = 8;
        } else if ((random_number(1) & 0xF) < 10) {
            t->act[0] = 2;
            t->act[1] = 0;
        } else {
            t->act[0] = 2;
            t->act[1] = 1;
        }
        VER_LABEL(Crow_StartStepTimers, func_006F70D0)(t); /* File 2 keeps its own copy */
        t->tellOthers = 1;
    }
}

/* Reads the phase of a moving crow with a target and drops it; it does nothing. The read stays only so that the
   callers keep their registers.
   File 1 only. */
static void Crow_ReadStepForMatch(Thing *t) {
    if (t->target != NULL) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}

/* Sets the timers that a step starts with: in action 1 a random time at step 0 and 2 to 10 seconds at step 8.
   File 1 only. */
void Crow_StartStepTimers(Thing *t) {
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 8:
            t->timer1 = ((random_number(1) % 9) + 2) * 60 / gFrameStep;
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
        break;
    }
    Crow_ReadStepForMatch(t);
}

/* Starts action 3 for a hit of strength 0 to 2: steps 0 to 2 on the ground, steps 3 to 5 in the air.
   Both games. */
void Crow_StartHurt(Thing *t, u8 k) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (k) {
    case 0:
        if (t->noFloor != 0) {
            t->act[1] = 3;
        } else {
            t->act[1] = 0;
        }
        break;
    case 1:
        if (t->noFloor != 0) {
            t->act[1] = 4;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        if (t->noFloor != 0) {
            t->act[1] = 5;
        } else {
            t->act[1] = 2;
        }
        break;
    }
}

/* Starts action 3 at step 6 on the ground or step 7 in the air. The name is a guess.
   File 1 only. */
void Crow_StartStrongHurt(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->noFloor != 0) {
        t->act[1] = 7;
    } else {
        t->act[1] = 6;
    }
}

/* Shows one of the first two model parts and hides the other, by the motion and, for three motions, the frame.
   File 1 only. */
void Crow_ShowModelParts(Thing *t) {
    switch ((u16)t->layers[0].motion) {
    case 0x96:
        if (t->layers[0].frame < 10.0f) {
            t->parts[0] = 0;
            t->parts[1] = 1;
        } else {
            t->parts[0] = 1;
            t->parts[1] = 0;
        }
        break;
    case 0x12C:
    case 0x12D:
        if (t->layers[0].frame < 1.0f) {
            t->parts[0] = 0;
            t->parts[1] = 1;
        } else {
            t->parts[0] = 1;
            t->parts[1] = 0;
        }
        break;
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
        t->parts[0] = 0;
        t->parts[1] = 1;
        break;
    default:
        t->parts[0] = 1;
        t->parts[1] = 0;
        break;
    }
}

/* Moves the crow by what its motion moves it this frame, turned by its heading and scaled.
   File 1 only. */
void Crow_MoveByMotionStep(Thing *t) {
    Mat44 rot;
    Mat44 scale;
    f32 move[3];

    flmatInit((f32 *)&rot);
    func_00340310(0, t->rot[1], 0, (f32 *)&rot);
    if (!(t->moveFlags & 8)) {
        flmatMakeScale((f32 *)&scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul2((f32 *)&rot, (f32 *)&scale);
    }
    t->moveFlags &= 0xFFF7;
    flvecApplyMat33(move, t->rootMove, (f32 *)&rot);
    move[0] *= t->moveScale;
    move[1] *= t->moveScale;
    move[2] *= t->moveScale;
    t->pos[0] += move[0];
    t->pos[1] += move[1];
    t->pos[2] += move[2];
}
