/* FILE 2 ONLY | game > enemies > dog > dog_update_f2.c */
/* Cerberus, the zombie dog (enemy type 2), File 2: the dog's update for a frame (Dog_Update), its moving action
   (Dog_RunMoveActionF2) and the hurt steps File 2 has of its own. */

#include "common.h"
#include "enemy_knock.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "dog.h"
#include "enemy_update.h"

/* Four angles, copied at once. */
typedef struct {
    s16 v[4];
} Rot4;

/* The dog's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xC0];
    f32 vel[3];              /* 0xC0: how far it moved this frame */
    u8 padCC[0xCF0 - 0xCC];
    u8 slots[0x10];          /* 0xCF0 */
} Dog;

extern void (*D_006DA8A0[])(Thing *t); /* its actions */
extern void (*D_0071C590[])(Thing *t); /* the steps of action 1 */

void activate_actor_animation_track_banks(Thing *t);
void Dog_StartStepTimers(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);
void Enemy_DecayKnockDown(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void Enemy_RunKnockbacks();
void Dog_ChooseAfterHitF2(Thing *t);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void *memset(void *p, s32 c, u32 n);
void Dog_StartDown(Thing *t);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);
s32 Thing_PickTarget(Thing *t, s32 a);
void Thing_UpdateTargetRelation(Thing *t, void *target);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

void func_0058B7E0();
void func_0058B9D0();
void func_0058C570();
void func_0058CFA0();
void func_0058D130();

void (*D_007186C0[8])(Enemy *) = {
    (void (*)(Enemy *))func_0058B7E0,
    (void (*)(Enemy *))func_0058B9D0,
    (void (*)(Enemy *))func_0058C570,
    (void (*)(Enemy *))func_0058CFA0,
    (void (*)(Enemy *))func_0058D130,
    NULL,
    NULL,
    NULL,
};

extern unsigned char func_005DAD30[];
extern unsigned char func_005DBEC0[];
void Dog_RunDownActionF2();
void Dog_RunHiddenActionF2();
void Dog_RunHurtActionF2();
void Dog_RunMoveActionF2(Enemy *t);

/* Actions. */
void (*D_006DA8A0[6])(Enemy *t) = {
    (void (*)(Enemy *t))func_005DAD30, (void (*)(Enemy *t))Dog_RunMoveActionF2, (void (*)(Enemy *t))func_005DBEC0,
    (void (*)(Enemy *t))Dog_RunHurtActionF2, (void (*)(Enemy *t))Dog_RunDownActionF2,
    (void (*)(Enemy *t))Dog_RunHiddenActionF2,
};

u8 D_00718718[12] __attribute__((aligned(8))) = {
    0xD0, 7, 0xDC, 5, 6, 0, 0x30, 0xF8, 0x24, 0xFA, 6, 0,
};

KnockDef D_006DA968[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

void Dog_GlideToSentPose();
void Dog_IdleWaitStepF2();
void Dog_MoveStep3();
void Dog_MoveStep6();
void Dog_SearchIdleStepF2();
void func_005DB170();
void func_005DB3C0();
void func_005DB5B0();
void func_005DBB40();

/* Movement. */
void (*gDogMoveSteps[9])(Enemy *t) = {
    (void (*)(Enemy *t))Dog_SearchIdleStepF2, (void (*)(Enemy *t))func_005DB170, (void (*)(Enemy *t))Dog_MoveStep3,
    (void (*)(Enemy *t))func_005DB3C0, (void (*)(Enemy *t))func_005DB5B0, (void (*)(Enemy *t))Dog_MoveStep6,
    (void (*)(Enemy *t))Dog_IdleWaitStepF2, (void (*)(Enemy *t))func_005DBB40,
    (void (*)(Enemy *t))Dog_GlideToSentPose,
};

/* Runs the dog for one frame: remembers where it was, answers a hit, runs its action, moves it by its motion and tells
   the other players when its action changed.
   File 2 only. */
void Dog_Update(Thing *t) {
    Dog *dog = (Dog *)t;
    s32 result;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->unkC82 = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->pickup = t->targetIndex;
    t->enemyFlags &= ~0x2100;
    Thing_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0) {
        result = Dog_TakeHit(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                Dog_StartStepTimers(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    D_006DA8A0[t->act[0]](t);
    if (t->unkC82 == 0) {
        Dog_MoveByMotionStep(t);
    } else {
        memset(dog->vel, 0, sizeof(dog->vel));
    }
    Dog_PitchToSlope(t);
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006DA968, dog->slots);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
}

/* File 2's version of Dog_RunMoveAction: the target is picked in steps 3 to 7.
   File 2 only. */
void Dog_RunMoveActionF2(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x11);
    if (t->act[1] >= 3 && t->act[1] <= 7) {
        Thing_PickTarget(t, 250);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        { extern void *D_00249CB0[]; t->shadowDef = D_00249CB0[0]; }
#else
        t->shadowDef = *(void **)0x249CB0;
#endif
    }
    D_0071C590[t->act[1]](t);
    if (t->act[1] >= 0 && t->act[1] < 3) {
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->unkC37);
    }
}

/* File 2's version of Dog_RecoilStep: plays motion 0x1B, then picks what follows with Dog_ChooseAfterHitF2.
   File 2 only. */
void Dog_RecoilStepF2(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Dog_ChangeMotion(t, 0x1B, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Dog_ChooseAfterHitF2(t);
        }
        break;
    }
}

/* File 2's version of Dog_FallDownStep: plays motion 0x1C, then goes to action 4.
   File 2 only. */
void Dog_FallDownStepF2(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Dog_ChangeMotion(t, 0x1C, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Dog_StartDown(t);
        }
        break;
    }
}

/* Picks the next action when the target is within 200 units; from further away it goes to action 1, step 2.
   File 2 only. */
void Dog_ChooseByDistance(Thing *t) {
    if (t->targetDist < 200.0f) {
        Dog_ChooseNextAction(t);
    } else {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        t->act[0] = 1;
        t->act[1] = 2;
        t->act[2] = 0;
        t->act[3] = 0;
        Dog_StartStepTimers(t);
        t->tellOthers = 1;
    }
}

typedef struct {
    u8 thing[0xC0];
    f32 vel[3];
    u8 padCC[0xCF0 - 0xCC];
    u8 slots[0x10];
} DogF2Slots;

void Char_RotatedDisplacement(DrawObjFull *a);
extern void (*D_007186C0[])(Thing *);
extern u8 D_00718718[];
void func_0058B640(Thing *t);
void func_0058D640(Thing *t);
s32 func_0058D7B0(Thing *t);
void func_0058DAC0(Thing *t);

/* Dog_Update's copy for another enemy (its hit, timers and step tables are its own: func_0058D7B0, func_0058D640,
   D_007186C0): no slope pitch, a call to func_0058DAC0 before its action, and while it lies (posture not 0) it is
   kept still and cannot be hit.
   File 2 only. */
void func_0058B640(Thing *t) {
    DogF2Slots *dog = (DogF2Slots *)t;
    s32 result;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->unkC82 = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x2100;
    Thing_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0) {
        result = func_0058D7B0(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                func_0058D640(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    func_0058DAC0(t);
    D_007186C0[t->act[0]](t);
    if (t->unkC82 == 0) {
        Char_RotatedDisplacement((DrawObjFull *)t);
    }
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_00718718, dog->slots);
    if (t->posture != 0) {
        t->moveFlags |= 4;
        t->noHitTimer = 0xFF;
        t->enemyFlags |= 0x201;
    }
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
}
