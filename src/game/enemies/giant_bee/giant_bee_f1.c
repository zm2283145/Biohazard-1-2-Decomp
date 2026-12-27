/* FILE 1 ONLY | game > enemies > giant bee > giant_bee_f1.c */
/* Giant bee (type 6), File 1: GiantBee_Move (action 1, moving; it calls the step from D_006FC130), GiantBee_Hidden
 * (action 5, hidden; it calls the step from D_006FC1C0) and the steps that go with them. The steps of all actions are
 * listed in giant_bee.c. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "gamedecl.h"
#include "enemy_ai.h"

/* The bee's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[VER(0xD00, 0xD00)];
    f32 normal[3];           /* 0xD00: the wall's normal */
    f32 point[3];            /* 0xD0C: the point on the wall */
    f32 tilt[4];             /* 0xD18: the quaternion that turns it to the surface it holds on to */
    f32 floorY;              /* 0xD28: the height of the floor below it */
} GiantBee;

extern f32 D_00239E5C;
extern u8 gFrameStep; /* frames per game frame */
extern void (*D_006FC130[])(Thing *); /* the steps of action 1 */
extern void (*D_006FC1C0[])(Thing *); /* the steps of action 5 */
extern EnemySet gEnemySets[];

void GiantBee_StartApproach(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void Char_BounceHeadingOffWall(Thing *t, f32 *v);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 range, s32 a, f32 far);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

void GiantBee_AppearOnWallNowStep(Enemy *t);
void GiantBee_AppearOnWallStep(Enemy *t);
void GiantBee_ChangeSurfaceStep();
void GiantBee_ChaseTarget();
void GiantBee_Descend();
void GiantBee_DescendAndWatchStep(Enemy *t);
void GiantBee_EmergeOntoWallStep();
void GiantBee_FlyToPointHeightStep();
void GiantBee_GlideStopAndGo();
void GiantBee_HoverNearPointStep();
void GiantBee_IdleStep();
void GiantBee_StandStep();
void GiantBee_StayHidden(Enemy *t);
void GiantBee_SwoopAndBob();
void GiantBee_TakeOffFromWallStep();
void GiantBee_TakeOffStep();
void GiantBee_TurnInPlaceStep();
void GiantBee_WaitToAppearStep();
void GiantBee_WaitUnhittableStep();
void GiantBee_WalkAboutStep();
void GiantBee_WanderInAir();

/* Moving. */
void (*D_006FC130[17])(Enemy *) = {
    (void (*)(Enemy *))GiantBee_IdleStep, (void (*)(Enemy *))GiantBee_WalkAboutStep,
    (void (*)(Enemy *))GiantBee_TakeOffStep, (void (*)(Enemy *))GiantBee_TakeOffFromWallStep,
    (void (*)(Enemy *))GiantBee_ChaseTarget, (void (*)(Enemy *))GiantBee_Descend,
    (void (*)(Enemy *))GiantBee_EmergeOntoWallStep, (void (*)(Enemy *))GiantBee_ChangeSurfaceStep,
    (void (*)(Enemy *))GiantBee_TurnInPlaceStep, (void (*)(Enemy *))GiantBee_WaitUnhittableStep,
    (void (*)(Enemy *))GiantBee_StandStep, (void (*)(Enemy *))GiantBee_WanderInAir,
    (void (*)(Enemy *))GiantBee_DescendAndWatchStep, (void (*)(Enemy *))GiantBee_FlyToPointHeightStep,
    (void (*)(Enemy *))GiantBee_HoverNearPointStep, (void (*)(Enemy *))GiantBee_SwoopAndBob,
    (void (*)(Enemy *))GiantBee_GlideStopAndGo,
};

/* Hidden. */
void (*D_006FC1C0[5])(Enemy *) = {
    (void (*)(Enemy *))GiantBee_StayHidden, (void (*)(Enemy *))GiantBee_StayHidden,
    (void (*)(Enemy *))GiantBee_WaitToAppearStep, (void (*)(Enemy *))GiantBee_AppearOnWallNowStep,
    (void (*)(Enemy *))GiantBee_AppearOnWallStep,
};

/* Action 1, moving about: updates how interested the bee is in each player, then runs the step it is in.
   File 1 only. */
void GiantBee_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x18);
    D_006FC130[t->act[1]](t);
}

/* Action 1, step 12: lets itself down, 10 a frame, until its wait is over and it sees a target. Then plays motion 0x17
   and goes for the target, or picks an idle action when that is gone.
   File 1 only. */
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

/* The giant bee sinks to the floor and lands, or waits briefly when there is no floor below it.
   File 1 only. */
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
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(D_00239E5C + v->lowerHeight < t->pos[1])) {
            t->act[2]++;
            t->pos[1] = D_00239E5C + v->lowerHeight;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
        }
        if (!(v->lowerHeight < t->pos[1])) {
            t->pos[1] = v->lowerHeight;
        }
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
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GiantBee_ChooseIdle(t);
        }
        break;
    }
}

/* Action 3, step 7: is hit on a wall: lets go of it (motion 0x11), drops to the floor and lands (motion 0x13), then
   goes to action 4: step 1 alive, else step 0, or step 2 when unk43[1] of its enemy set is 1 (meaning not known).
   File 1 only. */
void GiantBee_FallFromWallStep(Thing *t) {
    GiantBee *bee = (GiantBee *)t;

    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 3;
        GiantBee_PlayMotion(t, 0x11, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            GiantBee_PlayMotion(t, 0x10, 18.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(D_00239E5C + bee->floorY < t->pos[1])) {
            t->act[2]++;
            t->pos[1] = D_00239E5C + bee->floorY;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
        }
        if (!(bee->floorY < t->pos[1])) {
            t->pos[1] = bee->floorY;
        }
        break;
    case 3:
        t->noFloor = 0;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantBee_StartAction(t, 4, 1);
                break;
            }
            if (gEnemySets[t->set].unk43[1] == 1) {
                GiantBee_StartAction(t, 4, 2);
                break;
            }
            GiantBee_StartAction(t, 4, 0);
        }
        break;
    }
}

/* Action 3, step 8: is hit on the ceiling: lets go (motion 4), turns over, drops to the floor and lands (motion 0x13),
   then goes to action 4 as after step 7.
   File 1 only. */
void GiantBee_FallFromCeilingStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantBee_PlayMotion(t, 4, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->noFloor = 1;
            t->posture = 3;
            Char_BounceHeadingOffWall(t, ((GiantBee *)t)->normal);
            t->unkD0 = -5.0f;
            GiantBee_PlayMotion(t, 0x10, 18.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (t->pos[1] <= t->floorY) {
            t->act[2]++;
            t->pos[1] = t->floorY;
            t->posture = 0;
            GiantBee_PlayMotion(t, 0x13, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantBee_StartAction(t, 4, 1);
                break;
            }
            if (gEnemySets[t->set].unk43[1] == 1) {
                GiantBee_StartAction(t, 4, 2);
                break;
            }
            GiantBee_StartAction(t, 4, 0);
        }
        break;
    }
}

/* Action 3, step 9: dies on the floor: plays motions 0x12, 0x13 and 0x16, then goes to action 4, step 0, or step 2 when
   unk43[1] of its enemy set is 1 (meaning not known).
   File 1 only. */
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

/* Action 4, step 1: gets up with one motion, then picks an idle action.
   File 1 only. */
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
   File 1 only. */
void GiantBee_Hidden(Thing *t) {
    D_006FC1C0[t->act[1]](t);
    t->enemyFlags |= 0x100;
}

/* Action 5, steps 0 and 1. Keeps the bee hidden and out of play.
   File 1 only. */
void GiantBee_StayHidden(Thing *t) {
    t->visible = 0;
    t->moveFlags = 0x1F;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 0x8;
}

/* Action 5, step 3: stays hidden until its set releases it, then appears on the nearest wall and goes to action 1,
   step 10; with no wall near, to action 1, step 0.
   File 1 only. */
void GiantBee_AppearOnWallNowStep(Thing *t) {
    GiantBee *bee = (GiantBee *)t;
    s16 delay;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        t->posture = 1;
        if (gEnemySets[t->set].released != 0) {
            t->visible = 1;
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = delay * 60 / gFrameStep;
            if (GiantBee_FindWall(t, bee->normal,
                                                                                        bee->point) != 0) {
                t->act[0] = 1;
                t->act[1] = 0xA;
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
            t->unkC2B = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    }
}

/* Action 5, step 4: stays hidden until its set releases it and the set's wait is over, then appears on the nearest
   wall and goes to action 1, step 12; with no wall near, to action 1, step 0.
   File 1 only. */
void GiantBee_AppearOnWallStep(Thing *t) {
    GiantBee *bee = (GiantBee *)t;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 1;
        t->visible = 0;
        /* fall through */
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
        }
        break;
    case 2:
        if (--t->timer1 <= 0) {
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
            t->unkC2B = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    }
}

/* Starts the way to its target: action 1, step 3 from a wall, otherwise step 2; idles instead when the target holds
   too little of its interest.
   File 1 only. */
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

/* Chooses what to do once its target is in reach: keep moving, or attack in one of two ways; keeps moving when the
   target holds too little of its interest.
   File 1 only. */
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
            if ((target->status & 0x02000178) || target->act[0] == 5) {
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


/* Starts action 3 at the step for a hit it survives, by what the bee clings to and, on the floor or in the air, by
   how hard the hit was.
   File 1 only. */
void GiantBee_StartHitReaction(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->posture) {
    case 0:
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 0;
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            t->act[1] = 2;
            break;
        }
        break;
    case 1:
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 7;
            break;
        case 1:
            t->act[1] = 7;
            break;
        case 2:
            t->act[1] = 7;
            break;
        }
        break;
    case 2:
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 8;
            break;
        case 1:
            t->act[1] = 8;
            break;
        case 2:
            t->act[1] = 8;
            break;
        }
        break;
    case 3:
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 3;
            break;
        case 1:
            t->act[1] = 4;
            break;
        case 2:
            t->act[1] = 5;
            break;
        }
        break;
    }
}
