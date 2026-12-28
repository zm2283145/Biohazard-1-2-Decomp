/* BOTH GAMES | game > enemies > dog > dog_action_dispatchers.c */
/* Cerberus, the zombie dog (enemy type 2): the functions that run its hurt, down, hidden and attack actions
   (Dog_RunHurtAction, Dog_RunDownAction, Dog_RunHiddenAction, Dog_Attack) and some of the steps they run. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "dog.h"
#include "enemy_update.h"
#include "model.h"
#include "vu0.h"

extern u8 gEnemySetsDead[];
extern void (*jtbl_006DA910[])(Thing *t);
extern void (*jtbl_006DA930[])(Thing *t);
extern void (*jtbl_006DA950[])(Thing *t);

#ifndef VERSION_F2
void Dog_AmbushRestStep();
void Dog_BiteHeldTarget();
void Dog_DownStep3();
void Dog_DownStep4();
void Dog_DropInStep();
void Dog_FadeAwayStep();
void Dog_FallDownStep();
void Dog_Flinch(Enemy *t);
void Dog_GetUpStep();
void Dog_HiddenReturnStep();
void Dog_LieDownAndTwitch();
void Dog_LungeAndGrabStep();
void Dog_PlayFallMotion(Enemy *t);
void Dog_RecoilStep();
void Dog_StepBallisticRecoil();
void Dog_ThrowBackStep();
void Dog_TumbleOffLedgeStep();
void Dog_WaitForSignalStep(Enemy *t);
void Dog_WaitOutDelayStep();
void Dog_WakeUpStep(Enemy *t);
#endif

#ifndef VERSION_F2
/* Attacking. */
void (*jtbl_006DA900[3])(Enemy *t) = {
    (void (*)(Enemy *t))Dog_LeapAttackStep, (void (*)(Enemy *t))Dog_LungeAndGrabStep,
    (void (*)(Enemy *t))Dog_BiteHeldTarget,
};

/* After a hit. */
void (*jtbl_006DA910[6])(Enemy *t) = {
    (void (*)(Enemy *t))Dog_Flinch, (void (*)(Enemy *t))Dog_ThrowBackStep, (void (*)(Enemy *t))Dog_RecoilStep,
    (void (*)(Enemy *t))Dog_FallDownStep, (void (*)(Enemy *t))Dog_StepBallisticRecoil,
    (void (*)(Enemy *t))Dog_TumbleOffLedgeStep,
};

/* Down. */
void (*jtbl_006DA930[6])(Enemy *t) = {
    (void (*)(Enemy *t))Dog_PlayFallMotion, (void (*)(Enemy *t))Dog_LieDownAndTwitch,
    (void (*)(Enemy *t))Dog_GetUpStep, (void (*)(Enemy *t))Dog_DownStep3, (void (*)(Enemy *t))Dog_DownStep4,
    (void (*)(Enemy *t))Dog_FadeAwayStep,
};

/* Hidden. */
void (*jtbl_006DA950[6])(Enemy *t) = {
    (void (*)(Enemy *t))Dog_WaitForSignalStep, (void (*)(Enemy *t))Dog_WakeUpStep,
    (void (*)(Enemy *t))Dog_WaitOutDelayStep, (void (*)(Enemy *t))Dog_DropInStep,
    (void (*)(Enemy *t))Dog_AmbushRestStep, (void (*)(Enemy *t))Dog_HiddenReturnStep,
};
#endif

#ifndef VERSION_F2
Vec3 D_006DA978 __attribute__((aligned(8))) = { 0.0f, 0.0f, -130.0f };
#endif

/* Action 3 of the dog, hurt: raises the hurt flag of its set, shows it at full colour on the first step and runs the
   step from the table.
   File 1 only. */
void Dog_RunHurtAction(Thing *t) {
    gEnemySetsDead[t->set * 0x60] |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DA910[t->act[1]](t);
}

/* Action 4 of the dog, down: shows it at full colour on the first step and runs the step from the table.
   File 1 only. */
void Dog_RunDownAction(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DA930[t->act[1]](t);
}

/* Action 5 of the dog, hidden: sets its flags, restores its full colour on the first step and runs the step from the
   table.
   File 1 only. */
void Dog_RunHiddenAction(Thing *t) {
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x301;
    if (t->act[2] == 0) {
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DA950[t->act[1]](t);
}
s32 Thing_PickTarget(Thing *t, s32 a);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
s32 get_first_room_owner(u16 room);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
extern u8 D_0071A05A[];
extern u8 gEnemySetsReleased[];

void Dog_StartAction(Thing *t, s32 act, s32 step);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);
void Dog_StartDown(Thing *t);

/* Keeps the dog hidden until its set is released, then, on the machine that owns the room, tells the others and goes
   to action 5, step 1.
   File 1 only. */
void Dog_WaitForSignalStep(Thing *t) {
    t->moveFlags |= 5;
    t->noFloor = 1;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        break;
    case 1:
        if (gGame.playerNo == get_first_room_owner(t->scenario)) {
            if (gEnemySetsReleased[t->set * 0x60] != 0) {
                t->unkC2B = 2;
                D_0071A05A[t->set * 0x60] = 2;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
                Dog_StartAction(t, 5, 1);
            }
        }
        break;
    }
}

/* Plays a flinch motion (0x1C plus the variant), then picks the next action by its health.
   File 1 only. */
void Dog_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Dog_ChangeMotion(t, t->act[3] + 0x1C, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Dog_ChooseAfterHit(t);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/dog/dog_f2.c. */
/* Plays the dog's fall motion 0x26 (File 2's copy, in dog_f2.c, plays 0x22), then goes down with Dog_StartDown, which
   picks the step by its health and its set's flag.
   File 1 only. */
void Dog_PlayFallMotion(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Dog_ChangeMotion(t, VER(0x26, 0x22), 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Dog_StartDown(t);
        }
        break;
    }
}

extern u8 gFrameStep;
extern f32 gEnemySpeeds[][3];
extern void (*jtbl_006DA900[])(Thing *t);

/* Action 2 of the dog, attacking: on the first step shows it at full colour, then runs the step from the table.
   File 1 only. */
void Dog_Attack(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DA900[t->act[1]](t);
}

#ifdef VERSION_F1
/* Action 2, step 0: leaps at the target with motion 0x14, rebounds off a hit character or blocking wall in motion
   0xC, lands in motion 0x15, and returns to chasing in action 1, step 5.
   File 1 only. */
void Dog_LeapAttackStep(DogLeapView *t) {
    Vec3 push;
    Thing *target = t->e.target;
    f32 floorY;
    f32 boneY;
    f32 groundY;

    if (target == NULL) {
        return;
    }
    t->e.moveFlags |= 8;
    t->e.noFloor = 1;
    switch (t->e.act[2]) {
    case 0:
        t->e.act[2]++;
        t->hitOff &= ~1;
        Dog_ChangeMotion((Thing *)t, 0x14, 0.0f);
        attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)t, 8, 1);
        break;
    case 1:
        floorY = t->e.floorY;
        boneY = ((FlBone **)((Slot1468 *)t->e.model)->blockTable)[2]->world[3][1];
        if (tick_actor_animation_tracks_candidate((Thing *)t, 1.0f) > 0) {
            t->e.act[2] = 10;
        } else if (boneY - floorY > 122.0f) {
            if (Enemy_HasTouchedCharacter((Thing *)t)) {
                push = D_006DA978;
                t->e.act[2] = 2;
                t->hitOff |= 1;
                flvecRotY(&push.x, kTwoPi * (f32)(s32)(u16)t->e.rot[1] / 65536.0f);
                t->e.pos[0] = target->pos[0] + push.x;
                t->e.pos[1] = boneY;
                t->e.pos[2] = target->pos[2] + push.z;
                t->e.rot[1] += -0x8000;
                t->dropStepY = (f32)gFrameStep * ((122.0f - (t->e.pos[1] - floorY)) / 36.0f);
                if (t->dropStepY > 0.0f) {
                    t->dropStepY = 0.0f;
                }
                t->pushActive = 1;
                t->e.moveFlags |= 4;
                Dog_ChangeMotion((Thing *)t, 0xC, 0.0f);
            } else if (Dog_IsPathBlocked((Thing *)t, 120.0f)) {
                t->e.act[2] = 3;
                t->hitOff |= 1;
                t->e.rot[1] += -0x8000;
                t->e.pos[1] = boneY;
                t->dropStepY = (f32)gFrameStep * ((122.0f - (t->e.pos[1] - floorY)) / 36.0f);
                if (t->dropStepY > 0.0f) {
                    t->dropStepY = 0.0f;
                }
                t->pushActive = 1;
                Dog_ChangeMotion((Thing *)t, 0xC, 0.0f);
            }
        }
        if (t->e.pos[1] < floorY) {
            t->e.pos[1] = floorY;
        }
        break;
    case 2:
        t->e.moveFlags |= 4;
        /* fallthrough */
    case 3:
        t->e.pos[1] += t->dropStepY;
        if (tick_actor_animation_tracks_candidate((Thing *)t, 1.0f) > 0) {
            t->e.act[2] = 4;
        }
        break;
    case 4:
        t->e.act[2]++;
        t->e.pos[1] = t->e.floorY;
        Dog_ChangeMotion((Thing *)t, 0x15, 0.0f);
        break;
    case 5:
        groundY = t->e.floorY;
        if (tick_actor_animation_tracks_candidate((Thing *)t, 1.0f) > 0) {
            t->e.pos[1] = groundY;
            Dog_StartAction((Thing *)t, 1, 5);
        }
        if (t->e.pos[1] < groundY) {
            t->e.pos[1] = groundY;
        }
        break;
    case 10:
        t->e.act[2]++;
        Dog_ChangeMotion((Thing *)t, 0x15, 0.0f);
        break;
    case 11:
        groundY = t->e.floorY;
        if (tick_actor_animation_tracks_candidate((Thing *)t, 1.0f) > 0) {
            t->e.pos[1] = groundY;
            t->hitOff |= 1;
            Dog_StartAction((Thing *)t, 1, 5);
        }
        if (t->e.pos[1] < groundY) {
            t->e.pos[1] = groundY;
        }
        break;
    }
}
#endif

/* Action 1, step 0: idles in the motion the variant gives until its wait ends or a target comes into range; steps 5
   and 6 play motion 0x10 first.
   File 1 only. */
void Dog_MoveStep0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Dog_ChangeMotion(t, t->act[3], 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (--t->timer1 <= 0) {
                Dog_PickIdleStep(t);
            }
        } else if (Thing_PickTarget(t, 250)) {
            Dog_StartMoveStep3(t);
        }
        break;
    case 5:
        t->act[2]++;
        Dog_ChangeMotion(t, 0x10, 0.0f);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
    Dog_UpdateHeadTrack(t, 0);
}

s16 S16_ClampAbs(s16 v, s16 limit);

/* Action 1, step 7: moves with motion 7, turning toward the target, until the wait ends or the target is more than 500
   units away.
   File 1 only. */
void Dog_MoveStep7(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            Dog_ChangeMotion(t, 7, 0.0f);
            activate_actor_animation_track_banks(t);
            break;
        case 1:
            if (--t->timer1 < 0) {
                Dog_ChooseNextAction(t);
            } else if (t->targetDist > 500.0f) {
                Dog_ChooseNextAction(t);
            } else {
                t->rot[1] += S16_ClampAbs(t->targetAngle, 0x5B);
            }
            tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]);
            break;
        }
    }
}

/* Action 1, step 12: plays motion 0x13, turning toward the target between frames 6 and 30, and from frame 34 moves to
   the step saved with it.
   File 1 only. */
void Dog_TurnToTargetStep(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            Dog_ChangeMotion(t, 0x13, 0.0f);
            t->unk9A = t->targetAngle / 0x17 * gFrameStep;
            break;
        case 1:
            tick_actor_animation_tracks_candidate(t, 1.0f);
            if (t->layers[0].frame >= 34.0f) {
                if (t->timer0 != 0) {
                    Dog_StartAction(t, 2, t->act[3]);
                } else {
                    Dog_StartAction(t, 1, t->act[3]);
                }
            } else if (t->layers[0].frame > 6.0f && t->layers[0].frame < 30.0f) {
                t->rot[1] += t->unk9A;
            }
            break;
        }
        Dog_UpdateHeadTrack(t, 0);
    }
}
extern f32 gEnemySpeedsColumn1[][3];

/* Action 5, step 1: plays motion 8 (7 in File 2) for as many seconds as its parameter says, then releases the dog:
   tells the other machines and picks its next action.
   Both games. */
void Dog_WakeUpStep(Thing *t) {
    t->moveFlags |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        Dog_ChangeMotion(t, VER(8, 7), 0.0f);
        activate_actor_animation_track_banks(t);
        t->timer1 = t->params[0] * 60 / gFrameStep;
        break;
    case 1:
        if (--t->timer1 < 0) {
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
            D_0071A05A[t->set * 0x60] = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            Dog_ChooseNextAction(t);
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn1[t->speedRow][0]);
        break;
    }
}

/* Action 1, step 9: circles the target with motion 6, a quarter turn to the side the variant gives, until the wait
   ends or the target is more than 800 units away.
   File 1 only. */
void Dog_CircleTargetStep(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            Dog_ChangeMotion(t, 6, 0.0f);
            activate_actor_animation_track_banks(t);
            if (t->act[3] != 0) {
                t->unk9A = 0x4000;
            } else {
                t->unk9A = -0x4000;
            }
            break;
        case 1:
            if (--t->timer1 < 0) {
                Dog_ChooseNextAction(t);
            } else if (t->targetDist > 800.0f) {
                Dog_ChooseNextAction(t);
            } else {
                t->rot[1] += S16_ClampAbs(t->targetAngle + t->unk9A, 0x5B);
            }
            tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]);
            break;
        }
        Dog_UpdateHeadTrack(t, 1);
    }
}
