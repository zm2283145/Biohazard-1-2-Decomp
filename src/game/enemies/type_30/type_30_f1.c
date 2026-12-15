/* FILE 1 ONLY | game > enemies > type 30 > type_30_f1.c */
/* Enemy type 30, not identified. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

/* Four angles copied as one value. */
typedef struct {
    s16 v[4];
} Rot4;

extern void (*D_006DACB0[])(Thing *t);
extern u8 D_006DAD40[];

void build_rotated_actor_displacement_candidate_0062CA30(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);
void decrement_actor_c2e_timer(Thing *t);
void func_00577870(Thing *t, void *defs, void *ks);
void func_005DD730(Thing *t);
s32 func_005DD8A0(Thing *t);
void Thing_UpdateTargetRelation(Thing *t, void *target);

/* The enemy's frame: keeps its old position and angles, looks at its target, answers a hit, runs the function of its
   current action, moves it and tells the others what it did. */
void tick_enemy_updated_by_action(Thing *t) {
    s32 result;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x14;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x100;
    Thing_UpdateTargetRelation(t, t->target);
    decrement_actor_c2e_timer(t);
    if (t->unk13F != 0) {
        result = func_005DD8A0(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                func_005DD730(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    t->unkC29 = t->unkBA3;
    D_006DACB0[t->act[0]](t);
    if (t->unkC82 == 0) {
        build_rotated_actor_displacement_candidate_0062CA30(t);
    }
    func_00577870(t, D_006DAD40, t->unkCD8);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}

/* Picks act[3], the variant of the current action and step: at random for action 1 step 6 and action 4 steps 3 and 7,
   by the distance to its target for action 2 step 0, or bytes 0xD0C and 0xD0D packed into one for action 2 step 1. */
void seed_actor_variant(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 6:
            t->act[3] = random_number(1) & 1;
            break;
        }
    } else if (t->act[0] == 2) {
        if (t->act[1] == 0) {
            if (t->unkBD4 < 100.0f) {
                t->act[3] = 0;
            } else if (t->unkBD4 < 200.0f) {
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
