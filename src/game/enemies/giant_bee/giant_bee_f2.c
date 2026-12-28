/* FILE 2 ONLY | game > enemies > giant bee > giant_bee_f2.c */
/* Giant bee (type 6), File 2: GiantBee_Hidden (action 5, hidden; it calls the step from D_0073CC90) and the steps that
 * go with it; GiantBee_Move (action 1) is in giant_bee_move_f2.c. The steps of all actions are listed in
 * giant_bee.c. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "gamedecl.h"
#include "object.h"
#include "enemy_ai.h"

/* The bee's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xD18];
    f32 normal[3];           /* 0xD18: the wall's normal */
    f32 point[3];            /* 0xD24: the point on the wall */
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to the surface it holds on to */
    u8 padD40[0xD60 - 0xD40];
    f32 floor81Y;            /* 0xD60: the height of the kind 0x81 floor below it */
} GiantBee;

extern u8 gFrameStep; /* frames per game frame */
extern EnemySet gEnemySets[];
extern f32 D_2492F8;

void GiantBee_NoteWaterBelow(Thing *t);
void GiantBee_PlaySplashSound(Thing *t);
extern void (*D_0073CC90[])(Thing *t); /* the steps of action 5 */

void GiantBee_StartApproach(Thing *t);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

void GiantBee_AppearOnWallNowStep();
void GiantBee_AppearOnWallStep(Enemy *t);
void GiantBee_StayHidden(Enemy *t);
void GiantBee_WaitToAppearStep();

/* Hidden. */
void (*gGiantBeeHiddenStepsF2[5])(Enemy *t) = {
    (void (*)(Enemy *t))GiantBee_StayHidden, (void (*)(Enemy *t))GiantBee_StayHidden,
    (void (*)(Enemy *t))GiantBee_WaitToAppearStep, (void (*)(Enemy *t))GiantBee_AppearOnWallNowStep,
    (void (*)(Enemy *t))GiantBee_AppearOnWallStep,
};

/* Action 1, step 12: lets itself down, 10 a frame, until its wait is over and it sees a target. Then plays motion 0x17
   and goes for the target, or picks an idle action when that is gone.
   File 2 only. */
void GiantBee_DescendAndWatchStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantBee_PlayMotion(t, 0, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        t->pos[1] -= 10.0f;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            if (Thing_PickTarget(t, 250)) {
                t->act[2]++;
                GiantBee_PlayMotion(t, 0x17, 0.0f);
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (Thing_PickTarget(t, 250)) {
                GiantBee_StartApproach(t);
            } else {
                GiantBee_ChooseIdle(t);
            }
        }
        break;
    }
}

/* The giant bee sinks to the floor and lands, or waits briefly when there is no floor below it; File 2 also notes
   the floor it lands on, for the landing sound.
   File 2 only. */
void GiantBee_SinkToFloor(Thing *t) {
    BeeTail *v = (BeeTail *)t;

    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantBee_PlayMotion(t, 0x10, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->motionTracks[0].frame < 18.0f)) {
            if (t->floorKind == 0xFF) {
                t->act[2] = 4;
                t->timer1 = 2;
            } else {
                t->act[2]++;
            }
            GiantBee_NoteWaterBelow(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(D_2492F8 + v->lowerHeight < t->pos[1])) {
            t->act[2]++;
            t->pos[1] = D_2492F8 + v->lowerHeight;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
        }
        GiantBee_PlaySplashSound(t);
        break;
    case 3:
        t->noFloor = 0;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GiantBee_StartAction(t, 4, 1);
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++;
            GiantBee_PlayMotion(t, 0xE, 16.0f);
        }
        GiantBee_PlaySplashSound(t);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GiantBee_StartAction(t, 1, 4);
        }
        break;
    }
}

/* Remembers the height of the water below a falling bee, and whether there is any, for the landing sound.
   File 2 only. */
void GiantBee_NoteWaterBelow(Thing *t) {
    u8 kind;
    Vec3 pos;

    *(s16 *)t->unkC = 0;
    pos = *(Vec3 *)t->pos;
    pos.y += 500.0f;
    ((GiantBee *)t)->floor81Y = Coll_GetFloorHeight(&pos.x, &kind, 0x81);
    if (kind == 0x81) {
        *(s16 *)t->unkC = 1;
    }
}

/* Plays a sound once when the falling bee reaches the water level found by GiantBee_NoteWaterBelow.
   File 2 only. */
void GiantBee_PlaySplashSound(Thing *t) {
    if (*(s16 *)t->unkC != 0 && t->pos[1] <= ((GiantBee *)t)->floor81Y) {
        request_spatial_actor_sound_bank12((DrawObjFull *)t, 0xD, 0);
        *(s16 *)t->unkC = 0;
    }
}

/* Action 3, step 9: dies on the floor: plays motions 0x12, 0x13 and 0x16, then goes to action 4, step 0, or step 2 when
   unk43[1] of its enemy set is 1 (meaning not known).
   File 2 only. */
void GiantBee_DieOnFloorStep(Thing *t) {
    t->moveFlags |= 4;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 1;
    t->unkC82 = 1;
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
            t->act[2]++;
            GiantBee_PlayMotion(t, 0x16, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (gEnemySets[t->set].unk43[1] == 1) {
                GiantBee_StartAction(t, 4, 2);
                break;
            }
            GiantBee_StartAction(t, 4, 0);
        }
        break;
    }
}

/* Action 4, step 1: gets up with motion 0x15, then picks an idle action.
   File 2 only. */
void GiantBee_GetUpStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantBee_PlayMotion(t, 0x15, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GiantBee_ChooseIdle(t);
        }
        break;
    }
}

/* Action 5, hidden until its set releases it: runs the step it is in, then sets bit 0x100 of its enemy flags
   (meaning not known).
   File 2 only. */
void GiantBee_Hidden(Thing *t) {
    D_0073CC90[t->act[1]](t);
    t->enemyFlags |= 0x100;
}

/* Action 5, steps 0 and 1. Hides the enemy and takes it out of play.
   File 2 only. */
void GiantBee_StayHidden(Thing *t) {
    t->visible = 0;
    t->moveFlags = 0x1F;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
}

/* Action 5, step 4: hidden until its set may start and the set's wait is over. Then it appears on the nearest wall and
   goes to action 1, step 12, or to step 0 when there is no wall.
   File 2 only. */
void GiantBee_AppearOnWallStep(Thing *t) {
    GiantBee *bee = (GiantBee *)t;
    s16 left;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 1;
        t->visible = 0;
    case 1:
        t->visible = 0;
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
        }
        break;
    case 2:
        t->visible = 0;
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left <= 0) {
            t->visible = 1;
            if (GiantBee_FindWall(t, bee->normal,
                                                                                        bee->point) != 0) {
                t->act[0] = 1;
                t->act[1] = 0xC;
                t->act[2] = 0;
                t->act[3] = 0;
                build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, (s8)t->posture);
                func_003404F0(t->pos, bee->point, bee->normal);
            } else {
                t->act[0] = 1;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                t->posture = 0;
            }
            FIELD(t, u8, 0xC48) = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    }
}

/* Starts the way to its target: action 1, step 3 from a wall, otherwise step 2; idles instead when the target holds
   too little of its interest.
   File 2 only. */
void GiantBee_StartApproach(Thing *t) {
    if (t->target != NULL) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        if (t->interest[(u8)t->unkC25][t->targetIndex] < 250) {
            GiantBee_ChooseIdle(t);
            return;
        }
        if (t->posture == 1) {
            t->nextStep = 3;
        } else {
            t->nextStep = 2;
        }
        t->act[0] = 1;
        t->act[1] = t->nextStep;
        t->act[2] = 0;
        t->act[3] = 0;
        GiantBee_SetStepTimers(t);
        t->tellOthers = 1;
    }
}

/* Chooses what to do once its target is in reach: keep moving, or attack in one of two ways; File 2 judges the
   target by its flags alone.
   File 2 only. */
void GiantBee_PickAttackOrMove(Thing *t) {
    DrawObjFull *target = t->target;
    s8 response;

    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250) {
        t->act[0] = 1;
        t->act[1] = 0x10;
    } else {
        response = select_interaction_response_code_from_actor_policy_and_contact_candidate(t, 0x10000, 24, 400.0f);
        switch (response) {
        case 3:
        case 4:
            if (target->status & 0x8DC8) {
                t->act[0] = 1;
                t->act[1] = 4;
            } else {
                t->act[0] = 2;
                if (random_number(1) & 1) {
                    t->act[1] = 0;
                } else {
                    t->act[1] = 1;
                }
            }
            break;
        case 1:
        case 2:
        default:
            if (t->prevAct[0] == 1 && t->prevAct[1] == 4) {
                t->act[0] = 1;
                t->act[1] = 0xF;
            } else {
                t->act[0] = 1;
                t->act[1] = 4;
            }
            break;
        }
    }
    GiantBee_SetStepTimers(t);
    t->tellOthers = 1;
}

/* Does nothing: all that is left of it is a read of the bee's step.
   File 2 only. */
/* match: volatile keeps the unused load; an empty switch or if on the step compiles to nothing. */
static void GiantBee_ReadStepOnly(Thing *t) {
    if (t->target != NULL) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}

/* Builds its tilt from the surface it holds on to and moves it for this frame. While it changes surface (action 1, step
   7) its matrix takes its new place first.
   File 2 only. */
void GiantBee_ApplyTiltAndMove(Thing *t) {
    GiantBee *bee = (GiantBee *)t;

    if (t->act[0] == 1 && t->act[1] == 7) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, t->posture);
    GiantBee_CommitMovement(t);
}
