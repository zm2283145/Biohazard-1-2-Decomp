/* FILE 1 ONLY | game > enemies > dog > dog_update_f1.c */
/* Cerberus, the zombie dog (enemy type 2), File 1: the dog's update for a frame (Dog_Update) and the floor tests it
   uses. */

#include "common.h"
#include "enemy_knock.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "object.h"
#include "effect.h"
#include "item.h"
#include "enemy.h"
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
    u8 padCC[VER(0xCD8, 0xCD8) - VER(0xCC, 0xCC)];
    u8 slots[0x10];          /* 0xCD8 */
} Dog;

extern void (*D_006DA8A0[])(Thing *t); /* its actions */

void Dog_StartStepTimers(Thing *t);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 mask);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);
void Enemy_DecayKnockDown(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
f32 func_003400C0(s32 angle);
f32 func_00340100(s32 angle);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void Enemy_RunKnockbacks();
void Thing_UpdateTargetRelation(Thing *t, void *target);

void Dog_Attack();
void Dog_RunDownAction();
void Dog_RunHiddenAction();
void Dog_RunHurtAction();
void Dog_RunMoveAction();
void Dog_Setup();

/* Actions. */
void (*D_006DA8A0[6])(Enemy *t) = {
    (void (*)(Enemy *t))Dog_Setup, (void (*)(Enemy *t))Dog_RunMoveAction, (void (*)(Enemy *t))Dog_Attack,
    (void (*)(Enemy *t))Dog_RunHurtAction, (void (*)(Enemy *t))Dog_RunDownAction,
    (void (*)(Enemy *t))Dog_RunHiddenAction,
};

KnockDef D_006DA968[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

/* Runs the dog for one frame: remembers where it was, answers a hit, runs its action, moves it by its motion and tells
   the other players when its action changed.
   File 1 only. */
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
    t->enemyFlags &= ~0x100;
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

/* Looks at the floor 60 units ahead in the direction the dog moves: 2 when that floor or the one it stands on is of
   kind 1, 1 when it is more than 5 higher or lower, else 0.
   File 1 only. */
s8 Dog_ClassifyFloorAhead(Thing *t) {
    Dog *dog = (Dog *)t;
    u8 kind;
    f32 ahead[3];
    f32 dir[3];
    f32 len;
    f32 floorHeight;
    f32 diff;
    f32 height;

    if ((len = flvecCalcLength(dog->vel)) <= 0.0f) {
        return 0;
    }
    floorHeight = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
    Vec3_Scale(dir, dog->vel, 60.0f / len);
    func_003404F0(ahead, dir, t->pos);
    ahead[1] = Coll_GetFloorHeight(ahead, &kind, 0xFF);
    height = ahead[1];
    if (kind == 1 || t->floorKind == 1) {
        return 2;
    }
    diff = height > floorHeight ? height - floorHeight : floorHeight - height;
    return diff > 5.0f;
}

/* Tells whether the floor 60 units off in the target's direction is more than 20 below the dog.
   File 1 only. */
s8 Dog_IsDropAheadTowardTarget(Thing *t) {
    f32 probe[3];
    u8 kind;
    s32 angle;

    angle = (s16)Enemy_GetRawPlayerAngle(t, ((Thing *)t->target)->kind);
    if (t->prevAct[0] == 3 && t->prevAct[1] == 4) {
        angle = (s16)(angle + 0x4000);
    } else if (t->act[0] == 2 && t->act[1] == 2) {
        angle = (s16)(angle + 0x4000);
    }
    probe[0] = t->pos[0] + 60.0f * func_003400C0(angle);
    probe[1] = t->pos[1];
    probe[2] = t->pos[2] + 60.0f * func_00340100(angle);
    probe[1] = Coll_GetFloorHeight(probe, &kind, 0xFF);
    if (probe[1] < t->pos[1] - 20.0f) {
        return 1;
    }
    return 0;
}
