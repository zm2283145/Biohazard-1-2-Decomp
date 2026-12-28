/* FILE 1 ONLY | game > enemies > leechman > leechman_steps_f1.c */
/* Leechman (type 27), File 1 only: the steps and actions of the leechman. File 2's parts list holds no leechman, so
 * this code is built for File 1 alone. Not proven: whether File 2 has no leechman or the build lacks it.
 *
 * Its actions (D_006D6F20, called by Leechman_Update) are 0 Init, 1 moving, 2 attacking, 3 hurt, 4 down and 5 hidden.
 * One function runs each action and calls the step in act[1] from a table:
 *   Action 1: 0 IdleStep, 1 ListenStep, 2 TurnWhileIdleStep, 3 WalkAlongRouteStep, 4 WaitStep, 6 TurnInPlaceStep,
 *     7 LungeStep, 10 TakeItemStep, 12 LeaveRoomStep, 15 GlideStep (steps 5, 8, 9, 11, 13 and 14 are not decompiled).
 *   Action 2 (Leechman_Attack): 1 GrabAttackStep (steps 0, 2 and 3 are not decompiled).
 *   Action 3 (Leechman_Hurt): 0 Flinch.
 *   Action 4 (Leechman_Down): 0 LieDownStep, 1 GetUpStep, 2 LieStillStep, 3 GetUpAfterLieStillStep, 4 HoldTurnedStep,
 *     5 PlayTurnedMotionStep, 6 HoldTurnedOtherWayStep, 7 PlayTurnedOtherWayMotionStep.
 *   Action 5 (Leechman_Hidden): 0 StayHidden, 2 WaitToEmergeStep, 3 EmergeAtSpawnPoint, 4 HideForAWhileStep.
 * It can leave its room and come out again in another one, at one of the points D_006FC040 has for it. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "zonerec.h"
#include "effect.h"
#include "relation.h"
#include "options.h"
#include "room.h"
#include "talkcond.h"
#include "hit_shapes.h"

extern u8 gFrameStep;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void Leechman_PlayMotion(Thing *t, s32 motion, f32 start);
void Leechman_ChooseAction(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
void Leechman_ChooseIdleStep(Thing *t);
u8 Leechman_FindTargetOrItem(Thing *t);
void Leechman_NoticeTarget(Thing *t);
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
void remove_type3200_and_route_operation_four_candidate(u8 a);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s32 motion, f32 start,
                                                                              f32 blend);
extern void (*jtbl_006D6F90[])(Thing *t);
extern void (*jtbl_23A890)(Thing *t);
void Leechman_StartAction(Thing *t, s32 a, s32 b);

void Enemy_ForgetTargets(Thing *t);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
extern void (*jtbl_006D6F80[])(Thing *t);
extern void (*jtbl_006D6FB0[])(Thing *t);
extern DrawObjFull gPlayers[];
extern u32 D_0023BE14;
extern f32 *D_006FC040[];

/* The members of the phase counters' task and of the enemy it belongs to that object.h does not name yet. */
typedef struct PhaseView {
    u8 pad0[0x28];
    struct PhaseView *unk28;
    u8 pad2C[VER(0xD24, 0xD24) - VER(0x2C, 0x2C)];
    f32 unkD24;
    f32 unkD28;
} PhaseView;

void Leechman_EmergeAtSpawnPoint();
void Leechman_EnterAtPlace();
void Leechman_GetUpAfterLieStillStep();
void Leechman_GetUpStep();
void Leechman_GrabAttackStep();
void Leechman_GrabMotion15();
void Leechman_GrabMotion19();
void Leechman_HideForAWhileStep();
void Leechman_HoldTurnedOtherWayStep();
void Leechman_HoldTurnedStep();
void Leechman_LieDownStep(Enemy *t);
void Leechman_LieStillStep(Enemy *t);
void Leechman_PlayTurnedMotionStep();
void Leechman_PlayTurnedOtherWayMotionStep();
void Leechman_StayHidden(Enemy *t);
void Leechman_SwipeTarget();
void Leechman_WaitToEmergeStep();

/* Attacks. */
void (*jtbl_006D6F80[4])(Enemy *t) = {
    (void (*)(Enemy *t))Leechman_SwipeTarget, (void (*)(Enemy *t))Leechman_GrabAttackStep,
    (void (*)(Enemy *t))Leechman_GrabMotion15, (void (*)(Enemy *t))Leechman_GrabMotion19,
};

/* Down. */
void (*jtbl_006D6F90[8])(Enemy *t) = {
    (void (*)(Enemy *t))Leechman_LieDownStep, (void (*)(Enemy *t))Leechman_GetUpStep,
    (void (*)(Enemy *t))Leechman_LieStillStep, (void (*)(Enemy *t))Leechman_GetUpAfterLieStillStep,
    (void (*)(Enemy *t))Leechman_HoldTurnedStep, (void (*)(Enemy *t))Leechman_PlayTurnedMotionStep,
    (void (*)(Enemy *t))Leechman_HoldTurnedOtherWayStep, (void (*)(Enemy *t))Leechman_PlayTurnedOtherWayMotionStep,
};

/* Hidden. */
void (*jtbl_006D6FB0[5])(Enemy *t) = {
    (void (*)(Enemy *t))Leechman_StayHidden, (void (*)(Enemy *t))Leechman_EnterAtPlace,
    (void (*)(Enemy *t))Leechman_WaitToEmergeStep, (void (*)(Enemy *t))Leechman_EmergeAtSpawnPoint,
    (void (*)(Enemy *t))Leechman_HideForAWhileStep,
};

Vec3 D_006FBDE8[] = { { 5870.0f, 0.0f, 3080.0f } };

Vec3 D_006FBE00[] = {
    { 6177.0f, 0.0f, 2361.0f },
    { 6896.0f, 0.0f, 2907.0f },
};

Vec3 D_006FBE18[] = { { 6716.0f, 0.0f, 2257.0f } };

Vec3 D_006FBE28[] = { { 6199.0f, 0.0f, 1682.0f } };

Vec3 D_006FBE38[] = { { 6950.0f, 0.0f, 3668.0f } };

Vec3 D_006FBE48[] = { { 6439.0f, 800.0f, 2306.0f } };

Vec3 D_006FBE60[] = {
    { 7044.0f, 800.0f, 2084.0f },
    { 6447.0f, 800.0f, 2760.0f },
    { 6192.0f, 800.0f, 2088.0f },
};

Vec3 D_006FBE88[] = { { 6750.0f, 800.0f, 2989.0f } };

Vec3 D_006FBEA0[] = {
    { 5800.0f, 800.0f, 1750.0f },
    { 5699.0f, 800.0f, 2595.0f },
};

Vec3 D_006FBEC0[] = {
    { 6850.0f, 0.0f, 4250.0f },
    { 6130.0f, 0.0f, 3940.0f },
};

Vec3 D_006FBEE0[] = {
    { 5900.0f, 0.0f, 3500.0f },
    { 6470.0f, 0.0f, 3200.0f },
};

Vec3 D_006FBEF8[] = { { 5800.0f, 400.0f, 1750.0f } };

Vec3 D_006FBF10[] = {
    { 7044.0f, 400.0f, 2084.0f },
    { 6447.0f, 400.0f, 2760.0f },
    { 6192.0f, 400.0f, 2088.0f },
};

Vec3 D_006FBF38[] = { { 6750.0f, 400.0f, 2990.0f } };

Vec3 D_006FBF50[] = {
    { 6200.0f, -400.0f, 1600.0f },
    { 6200.0f, -400.0f, 2900.0f },
};

Vec3 D_006FBF70[] = {
    { 7050.0f, -400.0f, 2250.0f },
    { 6750.0f, -400.0f, 1950.0f },
};

Vec3 D_006FBF88[] = { { 5950.0f, -400.0f, 1510.0f } };

Vec3 D_006FBFA0[] = {
    { 6850.0f, -400.0f, 4150.0f },
    { 7200.0f, -400.0f, 4700.0f },
    { 6200.0f, -400.0f, 3200.0f },
};

Vec3 D_006FBFD0[] = {
    { 6200.0f, -800.0f, 1600.0f },
    { 6200.0f, -800.0f, 2900.0f },
};

Vec3 D_006FBFE8[] = { { 5700.0f, -800.0f, 1550.0f } };

Vec3 D_006FBFF8[] = { { 5750.0f, -800.0f, 2300.1f } };

/* Leechman_Init clears both entries for room 27 when offline.
   D_006FC02B and D_006FC0AC are the count and pointer at that index. */
s8 gRoomLeechmanPointCounts[33] = {
    0, 0, 1, 0, 2, 1, 1, 1,
    1, 3, 1, 2, 2, 0, 2, 0,
    1, 0, 0, 0, 0, 0, 3, 0,
    1, 2, 2, 1, 3, 0, 2, 1,
    1,
};

f32 *D_006FC040[33] = {
    NULL, NULL, &D_006FBDE8[0].x, NULL,
    &D_006FBE00[0].x, &D_006FBE18[0].x, &D_006FBE28[0].x, &D_006FBE38[0].x,
    &D_006FBE48[0].x, &D_006FBE60[0].x, &D_006FBE88[0].x, &D_006FBEA0[0].x,
    &D_006FBEC0[0].x, NULL, &D_006FBEE0[0].x, NULL,
    &D_006FBEF8[0].x, NULL, NULL, NULL,
    NULL, NULL, &D_006FBF10[0].x, NULL,
    &D_006FBF38[0].x, &D_006FBF50[0].x, &D_006FBF70[0].x, &D_006FBF88[0].x,
    &D_006FBFA0[0].x, NULL, &D_006FBFD0[0].x, &D_006FBFE8[0].x,
    &D_006FBFF8[0].x,
};

/* Plays its first idle motion, then chooses its next idle step when the motion ends or a target appears.
   File 1 only. */
void Leechman_ListenStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 1, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Leechman_ChooseIdleStep(t);
        } else if (Leechman_FindTargetOrItem(t)) {
            Leechman_NoticeTarget(t);
        }
        break;
    }
}

/* Waits in idle; when its wait ends it chooses between attacking, approaching and waiting again.
   File 1 only. */
void Leechman_WaitStep(Thing *t) {
    FIELD(t, s16, VER(0xD2E, 0xD46))++;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->timer1 < 0) {
            Leechman_ChooseAction(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 0xA:
        t->act[2]++;
        Leechman_PlayMotion(t, 0xB, 0.0f);
        break;
    case 0xB:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
}

/* Turns on the spot, 1.5 degrees a frame, while its turning motion plays; when the motion ends it chooses its next
   move.
   File 1 only. */
void Leechman_TurnInPlaceStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 4, 0.0f);
        activate_actor_animation_track_banks(t);
        t->unk9A = gFrameStep * 0x111;
        break;
    case 1:
        t->rot[1] += t->unk9A;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Leechman_ChooseAction(t);
        }
        break;
    }
}

/* Plays one motion (probably an attack) and, when it ends, chooses between attacking, approaching and waiting.
   File 1 only. */
void Leechman_LungeStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 9, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Leechman_ChooseAction(t);
        }
        break;
    }
}

/* Plays one motion and takes the nearest item lying around, then chooses an idle step when the motion ends.
   File 1 only. */
void Leechman_TakeItemStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 0x25, 0.0f);
        /* match: the first access written as an integer address, so the later read does not share its address */
        *(u8 *)((s32)t + VER(0xC38, 0xC56)) = ItemObj_FindNearestPickup(t->pos, &FIELD(t, f32, VER(0xD00, 0xD18)));
        remove_type3200_and_route_operation_four_candidate(t->pickup);
        if (is_session_offline() == 1) {
            t->weight = get_actor_weight(t);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Leechman_ChooseIdleStep(t);
        }
        break;
    }
}

/* Action 2, attacking: sets its unkC37 byte to 1 (meaning not known), shows the leechman on its first step and runs the
   attack step it is in.
   File 1 only. */
void Leechman_Attack(Thing *t) {
    t->unkC37 = 1;
    if (t->act[2] == 0) {
        t->visible = 1;
    }
    jtbl_006D6F80[t->act[1]](t);
}

/* Action 3, being hurt: sets bit 0x10 of its enemy set's dead byte and its unkC37 byte to 1 (meanings not known), shows
   the leechman on its first step and runs the hurt step it is in.
   File 1 only. */
void Leechman_Hurt(Thing *t) {
    gEnemySetsDead[t->set * 0x60] |= 0x10;
    t->unkC37 = 1;
    if (t->act[2] == 0) {
        t->visible = 1;
    }
    (&jtbl_23A890)[t->act[1]](t);
}

/* Action 3, step 0: flinches with one of two motions (by the side it was hit on), then goes back to moving: action 1,
   step 4, in its sub-phase 10.
   File 1 only. */
void Leechman_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, (FIELD(t, u8, VER(0xB1F, 0xB1F)) & 1) + 0x17, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Leechman_StartAction(t, 1, 4);
            t->act[2] = 0xA;
        }
        break;
    }
}

/* Action 4, being down: clears its unkC37 byte (meaning not known), shows the leechman on its first step and runs
   the step it is in.
   File 1 only. */
void Leechman_Down(Thing *t) {
    t->unkC37 = 0;
    if (t->act[2] == 0) {
        t->visible = 1;
    }
    jtbl_006D6F90[t->act[1]](t);
}

/* Action 4, step 0: lies down, switching between holding still and moving at random times, until its wait ends;
   then goes to action 4, step 1.
   File 1 only. */
void Leechman_LieDownStep(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 0x1F, 0.0f);
        activate_actor_animation_track_banks(t);
        Enemy_ForgetTargets(t);
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        t->timer3 = (random_number(1) % 30 + 30) / gFrameStep;
        break;
    case 1:
        if (--t->timer1 < 0) {
            Leechman_StartAction(t, 4, 1);
        } else {
            if (--t->timer3 < 0) {
                t->act[2] = 2;
            }
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        if (--t->timer1 < 0) {
            Leechman_StartAction(t, 4, 1);
        } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2] = 1;
            t->timer3 = (random_number(1) % 120 + 60) / gFrameStep;
        }
        break;
    case 5:
        t->act[2] = 1;
        Leechman_PlayMotion(t, 0x1F, 0.0f);
        activate_actor_animation_track_banks(t);
        t->timer3 = (random_number(1) % 30 + 30) / gFrameStep;
        break;
    }
}

/* Lies in one motion, holding it still for a second or so, running it once and holding it again for a few seconds,
   until its timer ends; then goes to action 4, step 3.
   File 1 only. */
void Leechman_LieStillStep(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 0x20, 0.0f);
        activate_actor_animation_track_banks(t);
        Enemy_ForgetTargets(t);
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        t->timer3 = (random_number(1) % 30 + 30) / gFrameStep;
        break;
    case 1:
        if (--t->timer1 < 0) {
            Leechman_StartAction(t, 4, 3);
        } else if (--t->timer3 < 0) {
            t->act[2] = 2;
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        if (--t->timer1 < 0) {
            Leechman_StartAction(t, 4, 3);
        } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2] = 1;
            t->timer3 = (random_number(1) % 120 + 60) / gFrameStep;
        }
        break;
    case 5:
        t->act[2] = 1;
        Leechman_PlayMotion(t, 0x20, 0.0f);
        activate_actor_animation_track_banks(t);
        t->timer3 = (random_number(1) % 30 + 30) / gFrameStep;
        break;
    }
}

/* Action 5, hidden: takes the leechman out of play and runs the step it is in.
   File 1 only. */
void Leechman_Hidden(Thing *t) {
    t->unkC37 = 0;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x301;
    jtbl_006D6FB0[t->act[1]](t);
}

/* Hides the enemy, and on its first frame stops its movement.
   File 1 only. */
void Leechman_StayHidden(Thing *t) {
    t->moveFlags |= 0x1F;
    t->visible = 0;
    t->unkC82 = 1;
    if (t->act[2] == 0) {
        t->act[2]++;
        t->rootMove[2] = 0;
        t->rootMove[1] = 0;
        t->rootMove[0] = 0;
    }
}

/* Goes for its target, or starts action 1, step 7 when the target is in the state the leechman reacts to; does
   nothing without a target.
   File 1 only. */
void Leechman_NoticeTarget(Thing *t) {
    DrawObjFull *target = t->target;

    if (target == NULL) {
        return;
    }
    switch (t->act[1]) {
    case 8:
        return;
    }
    FIELD(t, s16, VER(0xD2E, 0xD46)) = 0;
    if (!(target->status & 2)) {
        Leechman_ChooseAction(t);
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = 1;
    t->act[1] = 7;
    t->act[2] = 0;
    t->act[3] = 0;
    t->tellOthers = 1;
}

/* In action 1, step 2, picks at random which way it turns (0 or 1).
   File 1 only. */
void Leechman_RollTurnSide(DrawObjFull *o) {
    if (o->act[0] == 1) {
        /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
        switch (o->act[1]) {
        case 2:
            o->act[3] = (u16)random_number(1) & 1;
            break;
        }
    }
}

/* Starts the first motion the leechman plays for its current action and step.
   File 1 only. */
void Leechman_SetStartMotion(Thing *t) {
    if (t->act[0] == 4) {
        switch (t->act[1]) {
        case 0:
            Leechman_PlayMotion(t, 0x1F, 0.0f);
            break;
        case 2:
            Leechman_PlayMotion(t, 0x20, 0.0f);
            break;
        case 4:
            Leechman_PlayMotion(t, 0x21, 0.0f);
            break;
        case 6:
            Leechman_PlayMotion(t, 0x22, 0.0f);
            break;
        default:
            Leechman_PlayMotion(t, 0x1F, 0.0f);
            break;
        }
    } else {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0, 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks(t);
}

/* Copies one of the room's points where a leechman can come out; returns 1, or 0 when the room has no such point.
   File 1 only. */
s32 Leechman_GetSpawnPoint(f32 *out, u8 room, s8 index) {
    f32 *src;

    if (index >= 0 && index < gRoomLeechmanPointCounts[room]) {
        src = D_006FC040[room] + index * 3;
        *(Vec3 *)out = *(Vec3 *)src;
        return 1;
    }
    return 0;
}

/* The two bytes the function below keeps. SLES_515.89 has them 8 bytes further on. */
#ifdef VERSION_F1_PAL
typedef struct LeechmanTracker {
    u8 pad0[0xD49];
    u8 seen; /* one bit per player */
    s8 last; /* the player who came last, or -1 */
} LeechmanTracker;
#define LEECH_SEEN(o) ((o)->seen)
#define LEECH_LAST(o) ((o)->last)
#else
#define LEECH_SEEN(o) ((o)->unkD30[1])
#define LEECH_LAST(o) ((o)->fired)
#define LeechmanTracker DrawObjFull
#endif

/* Notes, one bit per player, which active players are in the state the leechman reacts to, and which one entered it
   last.
   File 1 only. */
void Leechman_TrackFlaggedPlayers(LeechmanTracker *o) {
    s32 i;
    DrawObjFull *p = gPlayers;

    for (i = 0; i < *(s8 *)&D_0023BE14; i++, p++) {
        if (p->active != 0) {
            if (p->status & 2) {
                if (!(LEECH_SEEN(o) & (1 << i))) {
                    LEECH_LAST(o) = i;
                }
                LEECH_SEEN(o) |= 1 << i;
            } else {
                if ((s8)LEECH_LAST(o) == i) {
                    *(s8 *)&LEECH_LAST(o) = -1;
                }
                LEECH_SEEN(o) &= ~(1 << i);
            }
        }
    }
}

/* Counts two repeating timers down and publishes each as a fraction of its period.
   File 1 only. */
void Leechman_UpdatePulses(DrawObjFull *o) {
    PhaseView *target = ((PhaseView *)o)->unk28;

    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->act[1] = 0;
        o->timer0 = 0x1C2;
        o->timer1 = 0x5A;
        o->visible = 1;
        break;
    case 1:
        if (--o->timer0 < 0) {
            o->timer0 = 0x1C1;
        }
        if (--o->timer1 < 0) {
            o->timer1 = 0x59;
        }
        target->unkD24 = (f32)o->timer0 / 450.0f;
        target->unkD28 = (f32)o->timer1 / 90.0f;
        break;
    }
}
