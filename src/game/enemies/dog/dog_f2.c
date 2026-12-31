/* FILE 2 ONLY | game > enemies > dog > dog_f2.c */
/* Cerberus, the zombie dog (enemy type 2), File 2: its own versions of the action dispatchers, hurt, down and hidden
   steps, and the idle step choice and path test. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "vu0.h"
#include "options.h"
#include "rwork.h"
#include "enemy.h"
#include "gamecond.h"
#include "item.h"
#include "savedtarget.h"
#include "actor_f2.h"

extern EnemySet gEnemySets[];
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
extern s32 D_00249CB0[];
#define DOG_SHADOW_DEF D_00249CB0[0]
#else
#define DOG_SHADOW_DEF (*(s32 *)0x249CB0)
#endif
extern void (*jtbl_0071C5D0[])(ActorD *a);
extern void (*jtbl_0071C5F0[])(ActorD *a);
extern void (*jtbl_0071C610[])(ActorD *a);
s32 get_first_room_owner(u16 slot);
s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorD *a, s32 action);
void Dog_ChooseAfterHitF2();
void Dog_StartAction(ActorD *a, s32 x, s32 y);
void Dog_StartDown(ActorD *a);
void Dog_ChangeMotion(ActorD *a, s32 motion, f32 start);

/* The record an actor's link at 0x11C points to. */
typedef struct LinkTarget {
    u8 pad0[3];
    s8 kind; /* 0x03 */
} LinkTarget;
u16 Enemy_GetBearingToPlayer();
void Dog_StartStepTimers(ActorD *a);

/* A relocation record: a heading and a position in whole units. */
typedef struct RelocDesc {
    u8 pad0[2];
    u16 yaw; /* 0x02 */
    s32 x; /* 0x04 */
    s32 y; /* 0x08 */
    s32 z; /* 0x0C */
} RelocDesc;
extern u8 gEnemySetTimer[];
RelocDesc *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 room, u16 variant, s32 slot);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

void Dog_FadeAwayStepF2();
void Dog_FallDownStepF2();
void Dog_FlinchF2(ActorD *a);
void Dog_GetUpStepF2();
void Dog_HiddenReturnStepF2(ActorD *a);
void Dog_LieDownAndTwitchF2();
void Dog_LieDownStepF2();
void Dog_PlayFallMotion(ActorD *a);
void Dog_PlayHurtMotionF2(ActorD *a);
void Dog_RecoilStepF2();
void Dog_StepBallisticRecoilF2();
void Dog_TurnBackToAttackerStepF2(ActorD *a);
void Dog_WaitForSignalStepF2(ActorD *a);
void Dog_WaitOutDelayStep();
void Dog_WakeUpStep();
void func_005DDB90();

/* After a hit. */
void (*gDogHurtStepsF2[5])(ActorD *a) = {
    (void (*)(ActorD *a))Dog_FlinchF2, (void (*)(ActorD *a))Dog_TurnBackToAttackerStepF2,
    (void (*)(ActorD *a))Dog_RecoilStepF2, (void (*)(ActorD *a))Dog_FallDownStepF2,
    (void (*)(ActorD *a))Dog_StepBallisticRecoilF2,
};

/* Down. */
void (*gDogDownStepsF2[6])(ActorD *a) = {
    (void (*)(ActorD *a))Dog_PlayHurtMotionF2, (void (*)(ActorD *a))Dog_LieDownAndTwitchF2,
    (void (*)(ActorD *a))Dog_GetUpStepF2, (void (*)(ActorD *a))Dog_PlayFallMotion,
    (void (*)(ActorD *a))Dog_LieDownStepF2, (void (*)(ActorD *a))Dog_FadeAwayStepF2,
};

/* Hidden. */
void (*gDogHiddenStepsF2[5])(ActorD *a) = {
    (void (*)(ActorD *a))Dog_WaitForSignalStepF2, (void (*)(ActorD *a))Dog_WakeUpStep,
    (void (*)(ActorD *a))Dog_WaitOutDelayStep, (void (*)(ActorD *a))func_005DDB90,
    (void (*)(ActorD *a))Dog_HiddenReturnStepF2,
};

/* File 2's version of Dog_RunHurtAction: also marks the dog when it has no health left.
   File 2 only. */
void Dog_RunHurtActionF2(ActorD *a) {
    if (a->hp <= 0) {
        a->noHitTimer = 0xFF;
    }
    gEnemySets[a->unkBB0].dead |= 0x10;
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->shadowDef = DOG_SHADOW_DEF;
    }
    jtbl_0071C5D0[a->act[1]](a);
}

/* File 2's version of Dog_Flinch: plays a motion chosen by the variant, waits for it to end, then goes to the
   follow-up action.
   File 2 only. */
void Dog_FlinchF2(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        Dog_ChangeMotion(a, a->act[3] + 0x17, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            Dog_ChooseAfterHitF2(a);
        }
        break;
    }
}

/* File 2's version of Dog_ThrowBackStep: step 0 starts motion 0x1A and turns the dog to the back of the one who hit
   it; step 1 plays the animation and makes the exit when it ends.
   File 2 only. */
void Dog_TurnBackToAttackerStepF2(ActorD *a) {
    LinkTarget *target = a->unk11C;

    if (target != NULL) {
        switch (a->act[2]) {
        case 0:
            a->act[2]++;
            Dog_ChangeMotion(a, 0x1A, 0.0f);
            a->rot[1] = Enemy_GetBearingToPlayer(a, target->kind);
            return;
        case 1:
            if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
                Dog_StartDown(a);
            }
            break;
        }
    }
}

/* File 2's version of Dog_RunDownAction: also marks the dog when it has no health left.
   File 2 only. */
void Dog_RunDownActionF2(ActorD *a) {
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->shadowDef = DOG_SHADOW_DEF;
    }
    if (a->hp <= 0) {
        a->noHitTimer = 0xFF;
    }
    jtbl_0071C5F0[a->act[1]](a);
}

/* File 2: plays motion 0x1F with its flags set, waits for the animation to end, then picks the follow-up that its
   health decides.
   File 2 only. */
void Dog_PlayHurtMotionF2(ActorD *a) {
    a->unkCB0 |= 0x201;
    a->moveFlags |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        Dog_ChangeMotion(a, 0x1F, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            Dog_StartDown(a);
        }
        break;
    }
}

/* File 2's copy of Dog_PlayFallMotion: plays the dog's fall motion 0x22 (File 1 plays 0x26), then goes down with
   Dog_StartDown, which picks the step by its health and its set's flag.
   File 2 only. */
void Dog_PlayFallMotion(ActorD *a) {
    a->unkCB0 |= 0x201;
    a->moveFlags |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        Dog_ChangeMotion(a, 0x22, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            Dog_StartDown(a);
        }
        break;
    }
}

/* File 2's version of Dog_RunHiddenAction: sets the dog's flags and, on the first tick, its full colour.
   File 2 only. */
void Dog_RunHiddenActionF2(ActorD *a) {
    a->noHitTimer = 0xFF;
    a->unkCB0 |= 0x301;
    if (a->act[2] == 0) {
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->shadowDef = DOG_SHADOW_DEF;
    }
    jtbl_0071C610[a->act[1]](a);
}

/* File 2's version of Dog_WaitForSignalStep: step 0 hides the dog; step 1 starts action 5, step 1 once this machine
   owns the room and the flag of its set is raised.
   File 2 only. */
void Dog_WaitForSignalStepF2(ActorD *a) {
    a->moveFlags |= 5;
    a->unkBBC.byte[1] = 1;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 0;
        break;
    case 1:
        if (gGamePlayerNo[0] == get_first_room_owner(a->room)) {
            if (gEnemySets[a->unkBB0].released != 0) {

                a->unkC48 = 2;
                gEnemySets[a->unkBB0].hiddenStep = 2;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32);
                Dog_StartAction(a, 5, 1);
            }
        }
        break;
    }
}

/* File 2's version of Dog_HiddenReturnStep: step 0 hides the dog; step 1, once this machine owns the room and the
   timer of its set is off, finds a place for it in the room and moves it there.
   File 2 only. */
void Dog_HiddenReturnStepF2(ActorD *a) {
    RelocDesc *d;

    a->moveFlags |= 5;
    a->unkBBC.byte[1] = 1;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 0;
        a->unkC4C = 0;
        break;
    case 1:
        if (gGamePlayerNo[0] == get_first_room_owner(a->room) &&
            gEnemySetTimer[a->unkBB0] == 0xFF) {
            d = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(a->room, gOptions.roomVariant,
                                                                                       a->unkBCD);
            if (d != NULL) {
                a->pos[0] = d->x;
                a->pos[1] = d->y;
                a->pos[2] = d->z;
                a->rot[1] = d->yaw;
                a->unkC48 = 4;
                gEnemySets[a->unkBB0].hiddenStep = 4;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32);
                Dog_StartAction(a, 5, 3);
                return;
            }
            a->act[2] = 0xFF;
        }
        break;
    }
}

/* File 2's version of Dog_PickIdleStep: after step 4 of action 1 it goes to step 5, otherwise to step 0 (7 times in
   10; its first stage becomes 10 when it comes from step 1) or step 1.
   File 2 only. */
void Dog_PickIdleStepF2(ActorD *a) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = 1;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->unkBFC == 1 && a->unkBFD == 4) {
        a->act[1] = 5;
        a->act[3] = 0;
    } else if ((u16)((s32)random_number(1) % 10) < 7) {
        a->act[1] = 0;
        if (a->unkBFC == 1 && a->unkBFD == 1) {
            a->act[2] = 10;
        }
    } else {
        a->act[1] = 1;
    }
    Dog_StartStepTimers(a);
    a->unkC54 = 1;
}

/* File 2's version of Dog_PickStepVariant: the variant is 0 or 1 in action 1 and 0 to 2 in action 3.
   File 2 only. */
void Dog_PickStepVariantF2(ActorD *a) {
    if (a->act[0] == 1 && a->act[1] == 0) {
        a->act[3] = random_number(1) & 1;
    } else if (a->act[0] == 3 && a->act[1] == 0) {
        a->act[3] = random_number(1) % 3;
    }
}

/* File 2's version of Dog_IsPathBlocked: tests the segment on grid 0; false for no distance or no direction.
   File 2 only. */
s32 Dog_IsPathBlockedF2(ActorD *a, f32 dist) {
    Vec3 end;
    s32 hit;
    f32 len;

    if (dist == 0.0f) {
        return 0;
    }
    len = flvecCalcLength(a->vel);
    if (len <= 0.0f) {
        return 0;
    }
    Vec3_Scale((f32 *)&end, a->vel, dist / len);
    func_003404F0((f32 *)&end, (f32 *)&end, a->pos);
    return Coll_IsBlockedOnGrid0(a->pos, (f32 *)&end, 0x2FFFF, 0, &hit) != 0;
}
