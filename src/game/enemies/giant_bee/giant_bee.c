/* BOTH GAMES | game > enemies > giant bee > giant_bee.c */
/* Giant bee (type 6), both games: its steps for idling, walking about, flying, hurt and down, and the helpers they
   share.
 *
 * It holds on to a surface: t->posture is 0 the floor, 1 a wall, 2 the ceiling, 3 nothing (it flies). Its actions are
 * 1 moving, 2 attacking, 3 hurt, 4 down or dead, 5 hidden until its enemy set may start and 10 respawned. One function
 * runs each action and calls the step in act[1] from a table:
 *   Action 1 (GiantBee_Move): 0 IdleStep, 1 WalkAboutStep, 2 TakeOffStep, 3 TakeOffFromWallStep, 4 ChaseTarget,
 *     5 Descend, 6 EmergeOntoWallStep, 7 ChangeSurfaceStep, 8 TurnInPlaceStep, 9 WaitUnhittableStep, 10 StandStep,
 *     12 DescendAndWatchStep, 13 FlyToPointHeightStep, 14 HoverNearPointStep (steps 11, 15 and 16 are not decompiled).
 *   Action 2 (GiantBee_Attack): the dart attack and swoop, in giant_bee_dart_and_swoop_f1.c and _f2.c.
 *   Action 3 (GiantBee_Hurt): 0 FallAndLandStep, 1 and 2 FallAndLandStepCopy, 3 FlinchInAirStep, 4 and 5 SinkToFloor,
 *     6 StaggerStep, 7 FallFromWallStep, 8 FallFromCeilingStep, 9 DieOnFloorStep (step 10 is not decompiled).
 *   Action 4 (GiantBee_Down): 0 FadeAwayStep, 1 GetUpStep, 2 Respawn.
 *   Action 5 (GiantBee_Hidden, in giant_bee_f1.c and giant_bee_f2.c): 0 and 1 StayHidden, 2 WaitToAppearStep,
 *     3 AppearOnWallNowStep, 4 AppearOnWallStep.
 * File 1 and File 2 differ in where the moving and hidden actions are written (the _f1 and _f2 files). */

#include "common.h"
#include "thing.h"
#include "ver.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "enemy_ai.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void GiantBee_PlayMotion(Thing *t, s32 motion, f32 start);
void GiantBee_ChooseIdle(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void GiantBee_StartApproach(Thing *t);
void GiantBee_StartAction(Thing *t, s32 act, s32 step);

typedef struct {
    u8 pad0[4];
    Vec4f *src; /* 0x04 */
} PoseSource;

extern PoseSource *D_006F4C98[];
extern f32 gEnemySpeeds[][3];

void GiantBee_SteerOffSurface(Thing *t);

extern f32 D_006FC1EC[];

s16 func_346C50(f32 *from, f32 *to);
void GiantBee_Bob(Thing *t, s8 mode, s8 idx);
void GiantBee_TurnBy(Thing *t, s16 a);
void GiantBee_SteerTowardPoint(Thing *t, s16 a, f32 *to);
void GiantBee_ChooseAttack(Thing *t);
extern f32 D_006FC1E8[];
extern void (*D_0023B050[2])(Thing *t);
extern void (*D_0023B068[2])(Thing *t);

extern EnemySet gEnemySets[];
extern void (*D_006FC180[])(Thing *);
extern void (*jtbl_006FC1B0[])(Thing *);
extern void (*D_0023B070[2])(Thing *);

u16 random_number(s32 n);
void GiantBee_SetStepTimers(Thing *t);

#ifdef VERSION_F2
extern void (*jtbl_006FC180[])(Thing *);
#endif

void Enemy_ForgetTargets(Thing *t);
extern u8 gFrameStep;
s32 flGetHierarchySI(const f32 *pos, s8 group);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 a, f32 b);

#ifdef VERSION_F2
void Enemy_StartMotionLayers(Thing *t, s16 motion, f32 a, f32 b);
#endif

s32 func_00346C50(f32 *a, f32 *b);
void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *q);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void flQuatMul(f32 *a, f32 *b, f32 *out);

/* GiantBee_FindWall probes along both horizontal axes. */
WallProbes D_006FC250 = { {
    { 1000.0f, 0.0f, 0.0f },
    { -1000.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, -1000.0f },
} };

Vec3 D_006FC280 = { 0.0f, 1.0f, 0.0f };

Vec3 D_006FC290 = { 0.0f, -1.0f, 0.0f };

void GiantBee_FadeAwayStep(Enemy *t);
void GiantBee_GetUpStep();
void GiantBee_Respawn(Enemy *t);
#ifdef VERSION_F2
extern unsigned char GiantBee_DieInAir[];
void GiantBee_DieOnFloorStep();
void GiantBee_FallAndLandStep(Enemy *t);
void GiantBee_FallAndLandStepCopy(Enemy *t);
void GiantBee_FallFromCeilingStep();
void GiantBee_FallFromWallStep();
void GiantBee_FlinchInAirStep(Enemy *t);
void GiantBee_SinkToFloor();
void GiantBee_StaggerStep(Enemy *t);
#endif

/* Down. */
void (*jtbl_006FC1B0[3])(Enemy *) = {
    (void (*)(Enemy *))GiantBee_FadeAwayStep, (void (*)(Enemy *))GiantBee_GetUpStep,
    (void (*)(Enemy *))GiantBee_Respawn,
};

#ifdef VERSION_F2
/* After a hit. */
void (*jtbl_006FC180[11])(Enemy *) = {
    (void (*)(Enemy *))GiantBee_FallAndLandStep, (void (*)(Enemy *))GiantBee_FallAndLandStepCopy,
    (void (*)(Enemy *))GiantBee_FallAndLandStepCopy, (void (*)(Enemy *))GiantBee_FlinchInAirStep,
    (void (*)(Enemy *))GiantBee_SinkToFloor, (void (*)(Enemy *))GiantBee_SinkToFloor,
    (void (*)(Enemy *))GiantBee_StaggerStep, (void (*)(Enemy *))GiantBee_FallFromWallStep,
    (void (*)(Enemy *))GiantBee_FallFromCeilingStep, (void (*)(Enemy *))GiantBee_DieOnFloorStep,
    (void (*)(Enemy *))GiantBee_DieInAir,
};
#endif

#ifdef VERSION_F2
typedef struct {
    s8 bank;
    u8 pad1[3];
    s16 frame0;
    s16 frame1;
} CategoryMot8F2;
#else
typedef void (*EnemyStep)(Thing *t);

typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F1;
#endif

#ifndef VERSION_F2
void GiantBee_DieInAir();
void GiantBee_DieOnFloorStep();
void GiantBee_FallAndLandStep(Enemy *t);
void GiantBee_FallAndLandStepCopy(Enemy *t);
void GiantBee_FallFromCeilingStep();
void GiantBee_FallFromWallStep();
void GiantBee_FlinchInAirStep(Enemy *t);
void GiantBee_SinkToFloor();
void GiantBee_StaggerStep(Enemy *t);
#endif

#ifdef VERSION_F2
CategoryMot8F2 D_0073CE20[42] = {
    { 2, { 0, 0, 0 }, 0, 0 },
    { 100, { 0, 100, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 150, 150 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -96, { 0, 160, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 161, 161 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -94, { 0, 162, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 163, 163 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -56, { 0, 200, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -6, { 0, 250, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 151, 151 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -104, { 0, 152, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 251, 251 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -4, { 0, 252, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 260, 260 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 44, { 1, 44, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 46, { 1, 46, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 307, 307 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 52, { 1, 52, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 48, { 1, 48, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 50, { 1, 50, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 5, { 1, 5, 1 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 72, 67 }, 0, 16968 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 220, 66 }, 0, 17136 },
};

CategoryMot8F2 D_0073CF70[12] = {
    { 0, { 0, 0, 0 }, 100, 0 },
    { 0, { 0, 100, 0 }, 0, 0 },
    { 111, { 0, 0, 0 }, 0, 112 },
    { 0, { 0, 0, 0 }, 200, 0 },
    { 0, { 0, 201, 0 }, 0, 0 },
    { -46, { 0, 0, 0 }, 0, 214 },
    { 0, { 0, 0, 0 }, 212, 0 },
    { 0, { 0, 213, 0 }, 0, 0 },
    { -42, { 0, 0, 0 }, 0, 300 },
    { 0, { 0, 0, 0 }, 301, 0 },
    { 0, { 0, 46, 1 }, 0, 0 },
    { 54, { 1, 0, 0 }, 0, 311 },
};
#else
/* After a hit. */
EnemyStep jtbl_006FC180[11] = {
    GiantBee_FallAndLandStep,
    GiantBee_FallAndLandStepCopy,
    GiantBee_FallAndLandStepCopy,
    GiantBee_FlinchInAirStep,
    GiantBee_SinkToFloor,
    GiantBee_SinkToFloor,
    GiantBee_StaggerStep,
    GiantBee_FallFromWallStep,
    GiantBee_FallFromCeilingStep,
    GiantBee_DieOnFloorStep,
    GiantBee_DieInAir,
};

CategoryMot12F1 D_006FC350[25] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 150, 150 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 160, 160 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 161, 161 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 162, 162 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 163, 163 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 250, 250 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 151, 151 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 152, 152 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 251, 251 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 252, 252 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 260, 260 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 307, 307 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 308, 308 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 304, 304 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 306, 306 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 261, 261 },
};
#endif

typedef struct {
    f32 off[3];
    f32 radius;
    s32 bone;
} ActorHitSphere;

ActorHitSphere D_006FC2E0[] = {
    { { 0.0f, -15.0f,  0.0f }, 25.0f, 24 },
    { { 0.0f,   0.0f, 18.0f }, 25.0f, 29 },
    { { 0.0f,   0.0f,  0.0f }, 40.0f, 30 },
    { { 0.0f,   0.0f,  0.0f }, -1.0f,  0 },
};

Vec4f D_006FC330 = { { 0.0f, 45.0f,   0.0f, 48.0f } };

Vec4f D_006FC340 = { { 0.0f,  0.0f, -48.0f, 48.0f } };

/* Action 1, step 0: idles for a number of cycles. When a target comes into sight it waits a moment and then picks
   how to go for it; when the cycles are up it picks another idle action.
   Both games. */
void GiantBee_IdleStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantBee_PlayMotion(t, 0, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (--t->timer1 < 0) {
                GiantBee_ChooseIdle(t);
            }
        } else {
            if (Thing_PickTarget(t, 0xFA) != 0) {
                t->act[2]++;
                t->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
            }
        }
        break;
    case 2:
        if (--t->timer0 < 0) {
            if (Thing_PickTarget(t, 0xFA) != 0) {
                GiantBee_StartApproach(t);
            } else {
                t->act[2] = 1;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 1: walks about, steering clear of floors, ceilings and walls, until its wait ends (then it picks
   another idle action) or a target comes into sight (then it goes for it).
   Both games. */
void GiantBee_WalkAboutStep(Thing *t) {
    u8 profile;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantBee_PlayMotion(t, 1, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (--t->timer1 <= 0) {
            GiantBee_ChooseIdle(t);
        } else if (Thing_PickTarget(t, 0xFA) != 0) {
            GiantBee_StartApproach(t);
        } else {
            GiantBee_SteerOffSurface(t);
        }
        profile = t->speedRow;
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]);
        break;
    }
}

/* Action 1, step 2: takes off: plays the take-off motion and, from its frame 48, starts flying (action 1, step 4).
   Both games. */
void GiantBee_TakeOffStep(Thing *t) {
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantBee_PlayMotion(t, 2, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].frame < 48.0f)) {
            GiantBee_StartAction(t, 1, 4);
        }
        break;
    }
}

/* Action 1, step 3: takes off from a wall, plays its turn motion, then turns half way round and starts flying
   (action 1, step 4) when the motion ends.
   Both games. */
void GiantBee_TakeOffFromWallStep(Thing *t) {
    t->moveFlags |= 1;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 3;
        GiantBee_PlayMotion(t, 3, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x8000;
            GiantBee_PlayMotion(t, 2, 48.0f);
            GiantBee_StartAction(t, 1, 4);
        }
        break;
    }
}

/* Raises or lowers the bee toward its target: below the ceiling when it flies (unkBA7), else clear of the floor and
   of the target.
   Both games. */
static inline void adjust_pursuit_height(Thing *t, Thing *target) {
    BeeTail *v = (BeeTail *)t;

    if (t->unkBA7) {
        if (!(v->upperHeight - 100.0f <= t->pos[1])) {
            t->pos[1] += 10.0f;
        } else if (v->upperHeight - 20.0f < t->pos[1]) {
            t->pos[1] -= 10.0f;
        }
    } else if (t->floorKind != 0xFF) {
        f32 height = target == NULL ? v->lowerHeight : target->pos[1];

        if (!(150.0f + v->lowerHeight <= t->pos[1]) || !(200.0f + height < t->pos[1])) {
            t->pos[1] += 5.0f;
        } else if (250.0f + v->lowerHeight <= t->pos[1]) {
            t->pos[1] -= 5.0f;
        }
    } else if (target) {
        if (!(200.0f + target->pos[1] < t->pos[1])) {
            t->pos[1] += 5.0f;
        } else if (300.0f + target->pos[1] <= t->pos[1]) {
            t->pos[1] -= 5.0f;
        }
    }
}

/* Action 1, step 4: flies after its target, turning toward it and bobbing up and down, until it loses the target or
   its time runs out.
   Both games. */
void GiantBee_ChaseTarget(Thing *t) {
    Thing *target = t->target;
    s16 turn;

    t->noFloor = 1;
    t->posture = 3;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->spin[1] = t->timer0;
        GiantBee_Bob(t, 0, (s8)t->unk_4);
        GiantBee_PlayMotion(t, 2, 48.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        if (t->prevAct[0] != 1 || t->prevAct[1] != 4) {
            t->spin[2] = 0;
            ((BeeTail *)t)->wobbleTimer = 0;
        }
        /* fall through */
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        GiantBee_TurnBy(t, t->targetAngle);
        turn = (s16)func_00346C50(t->pos, target->pos) - t->spin[1];
        GiantBee_SteerTowardPoint(t, turn, target->pos);
        GiantBee_Bob(t, 1, (s8)t->unk_4);
        adjust_pursuit_height(t, target);
        if (!Thing_PickTarget(t, 250)) {
            GiantBee_StartAction(t, 1, 0x10);
        } else if (--t->timer1 <= 0) {
            GiantBee_ChooseAttack(t);
        }
        break;
    }
}

/* Lowers the bee 5 units, not below the floor of the room.
   Both games. */
static inline void descend_to_floor(Thing *t, BeeTail *v) {
    if ((t->pos[1] -= 5.0f) <= v->lowerHeight) {
        t->pos[1] = v->lowerHeight;
    }
}

/* Action 1, step 6: moves forward while sinking, plays its landing motion near the floor, or turns onto a wall it
   meets on the way.
   Both games. */
void GiantBee_Descend(Thing *t) {
    BeeTail *v = (BeeTail *)t;
    Vec3 origin = {0};

    t->posture = 3;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->accel[0] = 0.0f;
        t->accel[1] = -5.0f;
        t->accel[2] = 5.0f;
        GiantBee_PlayMotion(t, 2, 48.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->rootMove[2] = t->accel[2];
        descend_to_floor(t, v);
        if (t->pos[1] <= D_00239E64 + v->lowerHeight) {
            t->act[2]++;
            GiantBee_PlayMotion(t, 4, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else if (GiantBee_FindWallAhead(
                       t, &v->refVec, &v->contact, 0, D_00239E60)) {
            t->rot[1] = func_00346C50(&v->refVec.x, &origin.x);
            GiantBee_StartAction(t, 1, 6);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->posture = 0;
            GiantBee_StartAction(t, 1, 0);
        }
        if (t->motionTracks[0].frame < 18.0f) {
            t->rootMove[2] = t->accel[2];
        }
        descend_to_floor(t, v);
        break;
    }
}

/* Plays motion 5, then puts the bee on a wall (clinging to it) and starts action 1, step 0.
   Both games. */
void GiantBee_EmergeOntoWallStep(Thing *t) {
    t->posture = 3;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantBee_PlayMotion(t, 5, 0.0f);
        t->unkC70 = *D_006F4C98[0]->src;
        t->unk1AC = t->unkC70;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->posture = 1;
            t->unkC82 = 1;
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            GiantBee_PlayMotion(t, 0, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(((BeeTail *)t)->alignQuat,
                                                                         &((BeeTail *)t)->refVec.x, t->posture);
            t->tellOthers = 7;
            return;
        }
        t->unkC70 = *D_006F4C98[0]->src;
        t->unk1AC = t->unkC70;
        break;
    }
}

/* Action 1, step 8: walks on the spot while turning to one side (which side is set by its timer) until its wait
   ends, then picks another idle action.
   Both games. */
void GiantBee_TurnInPlaceStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->timer0 != 0) {
            t->unk9A = 0x100;
        } else {
            t->unk9A = -0x100;
        }
        GiantBee_PlayMotion(t, 1, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        t->rot[1] += t->unk9A;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            GiantBee_ChooseIdle(t);
        }
        break;
    }
}

/* Holds its pose where it hangs, unhittable, until its wait ends and a target is in reach; then waits ten frames
   for each unit of its set's wait setting and picks an idle action.
   Both games. */
void GiantBee_WaitUnhittableStep(Thing *t) {
    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        GiantBee_PlayMotion(t, 2, 48.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->timer1 = 0;
            if (Thing_PickTarget(t, 0xFA) != 0) {
                t->act[2]++;
                t->timer1 = t->params[5] * 0xA;
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            GiantBee_ChooseIdle(t);
        }
        break;
    }
}

/* Plays its standing motion and counts down its wait; once the wait is over and a target is in reach, picks how to
   go for it.
   Both games. */
void GiantBee_StandStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantBee_PlayMotion(t, 0, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0 && Thing_PickTarget(t, 0xFA) != 0) {
            GiantBee_StartApproach(t);
        }
        break;
    }
}

/* Action 1, step 13: flies up or down, 8 units a frame, to 150 units above the height of the point the bees of type
   1 hover near, then plays one more motion and picks its next idle action.
   Both games. */
void GiantBee_FlyToPointHeightStep(Thing *t) {
    f32 a;
    f32 b;

    t->moveFlags |= 5;
    t->noFloor = 1;
    t->posture = 3;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (!(200.0f + t->pos[1] < D_006FC1EC[0])) {
            t->unkD0 = -8.0f;
        } else {
            t->unkD0 = 8.0f;
        }
        GiantBee_PlayMotion(t, 8, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->pos[1] = t->pos[1] + t->unkD0;
        if (t->unkD0 < 0.0f) {
            a = t->pos[1];
            b = 150.0f + D_006FC1EC[0];
        } else {
            a = 150.0f + D_006FC1EC[0];
            b = t->pos[1];
        }
        if (a <= b) {
            t->act[2]++;
            GiantBee_PlayMotion(t, 0x17, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GiantBee_ChooseIdle(t);
        }
        break;
    }
}

/* Action 1, step 14: hovers near the point this type of bee stays by: turns toward it, keeps 200 to 250 units above
   its height, and when the wait runs out chooses its next attack.
   Both games. */
void GiantBee_HoverNearPointStep(Thing *t) {
    s16 yaw;

    t->noFloor = 1;
    t->posture = 3;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unk9A = *(s16 *)t->unkC;
        GiantBee_Bob(t, 0, t->unk4);
        GiantBee_PlayMotion(t, 2, 48.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        Thing_PickTarget(t, 0xFA);
        yaw = func_346C50(t->pos, D_006FC1E8);
        GiantBee_TurnBy(t, yaw - t->rot[1]);
        GiantBee_SteerTowardPoint(t, yaw - t->unk9A, D_006FC1E8);
        if (250.0f + D_006FC1EC[0] < t->pos[1]) {
            t->pos[1] -= 5.0f;
        } else if (!(200.0f + D_006FC1EC[0] <= t->pos[1])) {
            t->pos[1] += 5.0f;
        }
        if (--t->timer1 <= 0) {
            GiantBee_ChooseAttack(t);
        }
        break;
    }
}

/* Action 2, attacking: runs the attack step the bee is in.
   Both games. */
void GiantBee_Attack(Thing *t) {
    D_0023B050[t->act[1]](t);
}

/* Action 3, being hurt: sets bit 0x10 of its enemy set's dead byte (meaning not known) and runs the hurt step it is
   in.
   Both games. */
void GiantBee_Hurt(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
#ifdef VERSION_F2
    jtbl_006FC180[t->act[1]](t);
#else
    D_006FC180[t->act[1]](t);
#endif
}

/* Plays its fall motion and then its landing motion, then goes to action 3, step 6.
   Both games. */
void GiantBee_FallAndLandStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantBee_PlayMotion(t, 0x12, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            GiantBee_StartAction(t, 3, 6);
        }
        break;
    }
}

/* An exact second copy of the fall-and-land step, reached from another entry of the original's step tables.
   Both games. */
void GiantBee_FallAndLandStepCopy(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantBee_PlayMotion(t, 0x12, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            GiantBee_StartAction(t, 3, 6);
        }
        break;
    }
}

/* Flinches in the air without sinking below the floor of the room, then flies on (action 1, step 4).
   Both games. */
void GiantBee_FlinchInAirStep(Thing *t) {
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantBee_PlayMotion(t, 0xE, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            GiantBee_StartAction(t, 1, 4);
        }
        if (!(FIELD(t, f32, VER(0xD28, 0xD40)) <= t->pos[1])) {
            t->pos[1] = FIELD(t, f32, VER(0xD28, 0xD40));
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            GiantBee_StartAction(t, 1, 4);
        }
        break;
    }
}

/* Staggers with one motion, then flies on (action 1, step 4).
   Both games. */
void GiantBee_StaggerStep(Thing *t) {
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantBee_PlayMotion(t, 0x15, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            GiantBee_StartAction(t, 1, 4);
        }
        break;
    }
}

/* Action 4, being down: makes the bee unhittable and runs the step it is in.
   Both games. */
void GiantBee_Down(Thing *t) {
    t->moveFlags |= 4;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= VER(1, 0x201);
    jtbl_006FC1B0[t->act[1]](t);
}

/* Fades the bee out: holds one motion for 20 frames, then darkens it by 8 a frame until it is gone and hides it.
   Both games. */
void GiantBee_FadeAwayStep(Thing *t) {
    u8 level;

    t->moveFlags = 4;
    t->enemyFlags |= 0x209;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = 0x14;
        Enemy_ForgetTargets(t);
        GiantBee_PlayMotion(t, 0x14, 0.0f);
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
            t->color[0] = 0xFF;
        } else {
            t->color[0] -= 8;
        }
        level = t->color[0];
        t->color[2] = level;
        t->color[1] = level;
        t->color[3] = level;
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 3:
        t->visible = 0;
        break;
    case 5:
        t->act[2] = 3;
        GiantBee_PlayMotion(t, 0x14, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    }
}

/* Fades the bee out, waits hidden until the room's respawn record can place it again, then brings it back at full
   health at the place and in the step that record gives.
   Both games. */
void GiantBee_Respawn(Thing *t) {
    RelocRecord *r;
    u8 shade;

    t->moveFlags = 4;
    t->enemyFlags |= 0x209;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = 20;
        Enemy_ForgetTargets(t);
        GiantBee_PlayMotion(t, 0x14, 0.0f);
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
            t->color[0] = 0xFF;
        } else {
            t->color[0] -= 8;
        }
        shade = t->color[0];
        t->color[2] = shade;
        t->color[1] = shade;
        t->color[3] = shade;
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 3:
        t->moveFlags |= 1;
        t->visible = 0;
        if (gEnemySetTimer[t->set] == 0xFF) {
            r = (RelocRecord *)lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(
                t->room, gRoomVariant[t->room], t->params[9]);
            if (r != NULL) {
                gEnemySets[t->set].dead = 0;
                gEnemySets[t->set].unk43a = r->unk1;
                if (gOptionsScenario[0] != 0x29 || gOptionsRoom[0] != 0x3E) {
                    t->pos[0] = r->pos[0];
                    t->pos[1] = r->pos[1];
                    t->pos[2] = r->pos[2];
                    t->rot[1] = r->yaw;
                }
                t->hp = t->maxHp;
                t->noFloor = 1;
                GiantBee_StartAction(t, 0xA, r->state);
            }
        }
        break;
    case 5:
        t->act[2] = 3;
        t->visible = 0;
        GiantBee_PlayMotion(t, 0x14, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    }
}

/* Action 5, step 2: hides the bee until its enemy set's `released` flag is set, then moves it to action 1, step 9 with
   the set's seconds to wait.
   Both games. */
void GiantBee_WaitToAppearStep(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 1;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->visible = 0;
        t->posture = 3;
        if (gEnemySets[t->set].released != 0) {
            t->act[0] = 1;
            t->act[1] = 9;
            t->act[2] = 0;
            t->act[3] = 0;
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            FIELD(t, s8, VER(0xC2B, 0xC48)) = 0;
            Nav_GetNodePos(t->goalPos, (u8)flGetHierarchySI(t->pos, -1));
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
        }
        break;
    }
}

/* Action 10 (set by the respawn step): runs the step the bee is in.
   Both games. */
void GiantBee_Respawned(Thing *t) {
    D_0023B068[t->act[1]](t);
}

/* Shows the bee in white, 400 units above the height of the point the bees of type 1 hover near, and puts it in
   action 1, step 13.
   Both games. */
void GiantBee_ReturnFromAboveStep(Thing *t) {
    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    t->visible = 1;
    t->posture = 3;
    t->color[1] = 0xFF;
    t->color[2] = 0xFF;
    t->color[0] = 0xFF;
    t->color[3] = 0xFF;
    t->pos[1] = 400.0f + D_006FC1EC[0];
    t->act[0] = 1;
    t->act[1] = 0xD;
    t->act[2] = 0;
    t->act[3] = 0;
}

/* Remembers the action it was in and chooses its next idle action, the way its type does.
   Both games. */
void GiantBee_ChooseIdle(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    D_0023B070[t->unk4](t);
}

/* Chooses its next idle step (from walls and ceilings always step 0; otherwise at random step 0, 1 or 8), starts
   action 1 there and sets its timers.
   Both games. */
void GiantBee_PickNextMove(Thing *t) {
    if (t->posture == 1 || t->posture == 2) {
        t->nextStep = 0;
    } else if (random_number(1) & 1) {
        t->nextStep = 0;
    } else if (random_number(1) & 3) {
        t->nextStep = 1;
    } else {
        t->nextStep = 8;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    GiantBee_SetStepTimers(t);
    t->tellOthers = 1;
}

/* Starts action 1, step 14 (hovering near its point) and sets its timers.
   Both games. */
void GiantBee_StartHover(Thing *t) {
    t->nextStep = 0xE;
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    GiantBee_SetStepTimers(t);
    t->tellOthers = 1;
}

/* Starts a motion without blending when it is not playing yet, then runs the animation for the frame.
   Both games. */
void GiantBee_PlayMotionNoBlend(Thing *t, s32 motion, f32 start) {
    if (t->motion != motion) {
#ifdef VERSION_F2
        Enemy_StartMotionLayers(t, motion, start, 0.0f);
#else
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, 0.0f);
#endif
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Turns the bee aside when its path would leave the range between floor and ceiling or meet a wall.
   Both games. */
void GiantBee_SteerOffSurface(Thing *t) {
    BeeTail *v = (BeeTail *)t;
    s32 kind;
    Vec3 target;
    Vec3 hit;
    Vec3 normal;
    Vec3 from;
    Vec3 to;
    f32 length;
    f32 reach;
    f32 offset = 20.0f;
    s16 turn = 0;

    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return;
    }
    reach = 2.0f * (74.0f * t->scale[2]);
    Vec3_Scale(&target.x, t->vel, reach / length);
    func_003404F0(&target.x, &target.x, t->pos);

    from.x = t->pos[0] - v->refVec.x * offset;
    from.y = t->pos[1];
    from.z = t->pos[2] - v->refVec.z * offset;
    to.x = target.x - v->refVec.x * offset;
    to.y = target.y;
    to.z = target.z - v->refVec.z * offset;
    if (VER_LABEL(D_00239CD0, D_2492C0) + target.y < v->lowerHeight) {
        target = *(Vec3 *)t->pos;
        target.y -= reach;
        turn = 1;
    } else if (!(target.y <= v->upperHeight)) {
        target = *(Vec3 *)t->pos;
        target.y += reach;
        turn = 1;
    } else if (Grid_ShortenSegment(
                   t->pos, &target.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind) &&
               (u8)kind != 2 && (kind & 0x100000)) {
        Vec3_Scale(&target.x, &normal.x, -reach);
        func_003404F0(&target.x, &target.x, t->pos);
        turn = 1;
    } else if (Grid_ShortenSegment(
                   &to.x, &from.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind) &&
               (u8)kind != 2 && (kind & 0x100000)) {
        Vec3_Scale(&target.x, &normal.x, reach);
        func_003404F0(&target.x, &target.x, t->pos);
        turn = 1;
    }
    if (turn) {
        t->rot[1] += S16_ClampAbs(GiantBee_GetYawToPoint(t, &target.x) - t->rot[1], t->turnSpeed2);
    }
}

/* Remembers what the bee was doing and starts action 1, step 7 (turning onto another surface).
   Both games. */
static inline void save_surface_turn(Thing *t) {
    BeeTail *v = (BeeTail *)t;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    v->savedMotion = t->motion;
    t->act[3] = t->act[1];
    t->act[1] = 7;
}

/* As save_surface_turn, at the given sub-step.
   Both games. */
static inline void start_surface_turn(Thing *t, s32 step) {
    save_surface_turn(t);
    t->act[2] = step;
}

/* Follows the surface the bee clings to round a corner, or goes back to the last place that held it.
   Both games. */
void GiantBee_FollowSurfaceEdge(Thing *t) {
    BeeTail *v = (BeeTail *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 innerEnd;
    Vec3 start;
    Vec3 innerStart;
    Vec3 step;
    Vec3 origin = {0};
    f32 matrix[16];
    f32 q[4];
    f32 length;
    f32 radius = 74.0f;
    f32 inset = 20.0f;
    s16 angle;
    u8 side;

    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return;
    }
    end = *(Vec3 *)t->vel;
    Vec3_Scale(&step.x, &end.x, 73.0f / length);
    end.x += step.x + (t->pos[0] + v->refVec.x);
    end.y += step.y + (t->pos[1] + v->refVec.y);
    end.z += step.z + (t->pos[2] + v->refVec.z);
    if (end.y < v->lowerHeight) {
        start_surface_turn(t, 2);
        t->rot[1] = func_00346C50(&origin.x, &v->refVec.x);
        t->pos[1] = v->lowerHeight + radius;
        GiantBee_CommitMovement(t);
        t->tellOthers = 7;
        return;
    }
    if (!(end.y <= v->upperHeight)) {
        start_surface_turn(t, 3);
        t->rot[1] = func_00346C50(&v->refVec.x, &origin.x);
        t->pos[1] = v->upperHeight - radius;
        GiantBee_CommitMovement(t);
        t->tellOthers = 7;
        return;
    }
    innerEnd.x = end.x - v->refVec.x * inset;
    innerEnd.y = end.y - v->refVec.y * inset;
    innerEnd.z = end.z - v->refVec.z * inset;
    func_003404F0(&start.x, t->prevPos, &v->refVec.x);
    innerStart.x = start.x - v->refVec.x * inset;
    innerStart.y = start.y - v->refVec.y * inset;
    innerStart.z = start.z - v->refVec.z * inset;

    /* Trace the front edge, then across the surface and back along its inner edge. */
    if (Grid_ShortenSegment(
            &start.x, &end.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind)) {
        if ((u8)kind != 2 && (kind & 0x100000)) {
            start_surface_turn(t, 0);
            side = 2;
            goto align;
        }
    }
    if (Grid_ShortenSegment(
            &end.x, &innerEnd.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind)) {
        if ((u8)kind != 2 && (kind & 0x100000)) {
            side = 1;
            goto align;
        }
    }
    if (Grid_ShortenSegment(
            &innerEnd.x, &innerStart.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind)) {
        if ((u8)kind != 2 && (kind & 0x100000)) {
            start_surface_turn(t, 1);
            side = 3;
            goto align;
        }
    }
    *(Vec3 *)t->pos = *(Vec3 *)t->prevPos;
    Enemy_ForgetTargets(t);
    GiantBee_StartAction(t, 1, 0);
    return;

align:
    if (side == 1) {
        Vec3_Sub(&v->contact.x, &hit.x, &step.x);
        v->refVec = normal;
        build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->alignQuat, &v->refVec.x, (s8)t->posture);
        return;
    }
    if (side == 2) {
        t->rot[1] = func_00346C50(&normal.x, &origin.x);
        t->pos[0] = hit.x + normal.x * radius;
        t->pos[1] = hit.y + normal.y * radius;
        t->pos[2] = hit.z + normal.z * radius;
    } else if (side == 3) {
        t->rot[1] = func_00346C50(&origin.x, &normal.x);
        t->pos[0] = hit.x - (innerEnd.x - end.x) - normal.x * radius;
        t->pos[1] = hit.y - (innerEnd.y - end.y) - normal.y * radius;
        t->pos[2] = hit.z - (innerEnd.z - end.z) - normal.z * radius;
    }
    GiantBee_CommitMovement(t);
    build_direction_pair_quaternion_from_normalized_sum_candidate(&v->refVec.x, &normal.x, q);
    flQuatCnv(q, matrix);
    if (matrix[8] == 1.0f) {
        matrix[8] = D_00239E30;
    }
    angle = (s16)(0.5f + 65536.0f * flArcSin(matrix[8]) / kTwoPi);
    t->rot[1] += (s16)(angle & 0xFFFF);
    v->contact = hit;
    v->refVec = normal;
    t->tellOthers = 7;
}

/* Puts the bee on the wall it touched: turns it to face along it (turned half way round when it hangs on a ceiling and
   the wall runs across its normal), stands it off the wall by its radius and takes the wall's normal as its own.
   Both games. */
static inline void turn_onto_wall(Thing *t, Vec3 *hit, Vec3 *normal, Vec3 *origin) {
    BeeTail *v = (BeeTail *)t;
    s32 reverse;
    f32 radius = 74.0f;

    save_surface_turn(t);
    reverse = 0;
    if (!t->posture) {
        t->act[2] = 2;
    } else {
        t->act[2] = 3;
    }
    if (t->posture == 2) {
        if (flvecInnerProduct(&v->refVec.x, &normal->x) == 0.0f) {
            t->rot[1] = func_00346C50(&normal->x, &origin->x);
            reverse = 1;
        } else {
            t->rot[1] = func_00346C50(&origin->x, &normal->x);
        }
    } else {
        t->rot[1] = func_00346C50(&normal->x, &origin->x);
    }
    t->moveFlags |= 1;
    t->pos[0] = hit->x + normal->x * radius;
    t->pos[1] = hit->y + normal->y * radius;
    t->pos[2] = hit->z + normal->z * radius;
    GiantBee_CommitMovement(t);
    if (reverse) {
        t->rot[1] += 0x8000;
    }
    t->tellOthers = 7;
    v->contact = *hit;
    v->refVec = *normal;
}

/* Looks a short way ahead along its path and turns the bee onto a wall it meets there.
   Both games. */
void GiantBee_TurnOntoWall(Thing *t) {
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 step;
    Vec3 origin = {0};
    f32 length;

    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return;
    }
    Vec3_Scale(&step.x, t->vel, 73.0f / length);
    func_003404F0(&end.x, &step.x, t->pos);
    if (Grid_ShortenSegment(
            t->pos, &end.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind) &&
        (u8)kind != 2 && (kind & 0x100000)) {
        turn_onto_wall(t, &hit, &normal, &origin);
    }
}

/* Looks for a wall around the bee with four sideways probes and returns the turn toward the nearest one, with the
   wall's normal and the point where the probe hit when asked.
   Both games. */
s32 GiantBee_FindWall(Thing *t, f32 *normal, f32 *point) {
    s32 kind;
    Vec3 face;
    Vec3 nearest;
    WallProbes probes = D_006FC250;
    Vec3 origin = {0}; /* Both games clear this vector before the loop and never read it. */
    Vec3 hits[4];
    f32 shortest = 10000;
    f32 distance;
    s8 i;
    s8 closest = -1;
    s32 turn = 0;

    for (i = 0; i < 4; i++) {
        Vec3 *hit;

        func_003404F0(&probes.offsets[i].x, &probes.offsets[i].x, t->pos);
        hit = &hits[i];
        if (Grid_ShortenSegment(
                t->pos, &probes.offsets[i].x, &hit->x, &face.x, 0x20FFFF, 0, &kind) &&
            (u8)kind != 2 && (kind & 0x100000)) {
            distance = flvecCalcDistance(t->pos, &hit->x);
            if (distance < shortest) {
                closest = i;
                shortest = distance;
                nearest = face;
            }
        }
    }
    if (closest >= 0) {
        Vec3 *hit = &hits[closest];

        turn = (s16)((s16)func_00346C50(t->pos, &hit->x) - t->rot[1]);
        if (normal) {
            *(Vec3 *)normal = nearest;
        }
        if (point) {
            *(Vec3 *)point = *hit;
        }
    }
    return turn;
}

/* Turns the matrix m by the bee's yaw and then by its alignment to the surface it holds on to.
   Both games. */
static inline void surface_rotation(Thing *t, f32 *m, f32 *q) {
    BeeTail *v = (BeeTail *)t;

    flmatInit(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    flQuatCnv(v->alignQuat, q);
    flmatMul33_2(m, q);
}

/* match: the identity wrapper keeps the compiler's operand order of the vertical and depth position adds.
   Both games. */
static inline f32 IdF32(f32 v) {
    return v;
}

/* Moves the bee by the root motion of its animation, turned by m and scaled as the bee is.
   Both games. */
static inline void apply_root_motion(Thing *t, f32 *m, f32 *scale) {
    if (!(t->moveFlags & 8)) {
        flmatMakeScale(scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul33_2(m, scale);
    }
    t->moveFlags &= ~8;
    flvecApplyMat33(t->vel, t->rootMove, m);
    t->vel[0] *= t->moveScale;
    t->vel[1] *= t->moveScale;
    t->vel[2] *= t->moveScale;
    t->pos[0] += t->vel[0];
    t->pos[1] = IdF32(t->pos[1] + t->vel[1]);
    t->pos[2] = IdF32(t->pos[2] + t->vel[2]);
}

/* Moves the bee by the movement its motion gives this frame, tilted to the wall or ceiling it clings to.
   Both games. */
void GiantBee_MoveByMotion(Thing *t) {
    f32 m[16];
    f32 scale[16];
    f32 q[16];
    s32 mode = t->posture;

    if (!mode) {
        flmatInit(m);
        func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    } else if (t->act[0] == 1 && (t->act[1] == 7 || t->act[1] == 6)) {
        flmatCopy(m, t->mtx);
    } else if (mode == 1) {
        surface_rotation(t, m, q);
    } else if (mode == 2) {
        surface_rotation(t, m, q);
    } else {
        flmatInit(m);
        func_00340310(0, t->rot[1], 0, (Mat44 *)m);
    }
    apply_root_motion(t, m, scale);
}

/* Returns the heading from the bee to a point: in the world when the bee is on the floor, otherwise in the frame
   turned to the surface it clings to.
   Both games. */
s16 GiantBee_GetYawToPoint(Thing *t, f32 *target) {
    BeeTail *v = (BeeTail *)t;
    Vec3 rel;
    Vec3 origin = {0};
    Vec3 b = D_006FC280;
    Vec3 a = D_006FC290;
    f32 m[16];
    f32 q2[4];
    f32 q1[4];
    f32 q0[4];
    s16 r;

    switch (t->posture) {
    case 0:
        r = func_00346C50(t->pos, target);
        break;
    case 1:
        build_direction_pair_quaternion_from_normalized_sum_candidate(&v->refVec.x, &b.x, q0);
        flQuatCnv(q0, m);
        PointToPoint(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    case 2:
        build_direction_pair_quaternion_from_normalized_sum_candidate(&a.x, &v->refVec.x, q2);
        build_direction_pair_quaternion_from_normalized_sum_candidate(&v->refVec.x, &b.x, q1);
        flQuatMul(q2, q1, q0);
        flQuatCnv(q0, m);
        PointToPoint(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    }
    return r;
}

#ifdef VERSION_F2
#undef D_0073CCBC
u32 D_0073CCBC = 0xC5480000U;
#endif

#ifdef VERSION_F2
f32 D_006FC1E8[1] = { 4504.0f };
#endif
