/* FILE 1 ONLY | game > enemies > type 30 > type_30_f1.c */
/* Enemy type 30, not identified. */

#include "common.h"
#include "enemy_knock.h"
#include "thing.h"
#include "gamedecl.h"

/* Four angles copied as one value. */
typedef struct {
    s16 v[4];
} Rot4;

extern void (*D_006DACB0[])(Thing *t);

void Char_RotatedDisplacement(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);
void Enemy_DecayKnockDown(Thing *t);
void Enemy_RunKnockbacks();
void Enemy30_SetStepTimers(Thing *t);
s32 func_005DD8A0(Thing *t);
void Thing_UpdateTargetRelation(Thing *t, void *target);

KnockDef D_006DAD40[2] = {
    {6000, 3750, 6},
    {-6000, -3750, 6},
};

void Enemy30_Attack();
void Enemy30_ComeBack();
void Enemy30_Die();
void dispatch_actor_60bd20_primary_one_target();
void dispatch_actor_60bd20_primary_three();
void initialize_actor_60bd20();

/* Actions. */
void (*D_006DACB0[6])(Enemy *t) = {
    (void (*)(Enemy *t))initialize_actor_60bd20, (void (*)(Enemy *t))dispatch_actor_60bd20_primary_one_target,
    (void (*)(Enemy *t))Enemy30_Attack, (void (*)(Enemy *t))dispatch_actor_60bd20_primary_three,
    (void (*)(Enemy *t))Enemy30_Die, (void (*)(Enemy *t))Enemy30_ComeBack,
};

/* The enemy's frame: keeps its old position and angles, looks at its target, answers a hit, runs the function of its
   current action, moves it and tells the others what it did.
   File 1 only. */
void tick_enemy_updated_by_action(Thing *t) {
    s32 result;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x14;
    t->noFloor = 0;
    t->unkC82 = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x100;
    Thing_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0) {
        result = func_005DD8A0(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                Enemy30_SetStepTimers(t);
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
    D_006DACB0[t->act[0]](t);
    if (t->unkC82 == 0) {
        Char_RotatedDisplacement(t);
    }
    Enemy_RunKnockbacks(t, D_006DAD40, t->unkCD8);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
}

/* Picks act[3], the variant of the current action and step: at random for action 1 step 6 and action 4 steps 3 and 7,
   by the distance to its target for action 2 step 0, or bytes 0xD0C and 0xD0D packed into one for action 2 step 1.
   File 1 only. */
void seed_actor_variant(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 6:
            t->act[3] = random_number(1) & 1;
            break;
        }
    } else if (t->act[0] == 2) {
        if (t->act[1] == 0) {
            if (t->targetDist < 100.0f) {
                t->act[3] = 0;
            } else if (t->targetDist < 200.0f) {
                t->act[3] = 1;
            } else {
                t->act[3] = 2;
            }
        } else if (t->act[1] == 1) {
            t->act[3] = ((t->pushB.unk2[0] & 0xF) << 4) | (t->pushB.unk2[1] & 0xF);
        }
    } else if (t->act[0] == 4) {
        if (t->act[1] == 3 || t->act[1] == 7) {
            t->act[3] = random_number(1) & 7;
        }
    }
}
