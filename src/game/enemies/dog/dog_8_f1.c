/* FILE 1 ONLY | game > enemies > dog > dog_8_f1.c */
/* Cerberus, the zombie dog (type 2). */

#include "common.h"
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

/* Four angles, copied at once. */
typedef struct {
    s16 v[4];
} Rot4;

/* The dog's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xC0];
    f32 vel[3];              /* 0xC0: how far it moved this frame */
    u8 padCC[0xCD8 - 0xCC];
    u8 slots[0x10];          /* 0xCD8 */
} Dog;

extern void (*D_006DA8A0[])(Thing *t); /* its actions */
extern u8 D_006DA968[];

void accumulate_root_translation(Thing *t);
void clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(Thing *t);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 mask);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);
void decrement_actor_c2e_timer(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
f32 func_3400C0(s32 angle);
f32 func_340100(s32 angle);
void func_3404F0(f32 *out, f32 *a, f32 *b);
void func_3405D0(f32 *out, f32 *v, f32 scale);
void func_00577870(Thing *t, void *defs, void *slots);
s32 func_005D8920(Thing *t);
void func_005D9380(Thing *t);
u16 Thing_GetPlayerDirection(Thing *t, s8 p);
void Thing_UpdateTargetRelation(Thing *t, void *target);

/* Runs the dog for one frame: remembers where it was, answers a hit, runs its action, moves it by its motion and tells
   the other players when its action changed. */
void tick_enemy_with_animated_move(Thing *t) {
    Dog *dog = (Dog *)t;
    s32 result;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC38 = t->unkC26;
    t->unkC94 &= ~0x100;
    Thing_UpdateTargetRelation(t, t->target);
    decrement_actor_c2e_timer(t);
    if (t->unk13F != 0) {
        result = func_005D8920(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(t);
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
    D_006DA8A0[t->act[0]](t);
    if (t->unkC82 == 0) {
        accumulate_root_translation(t);
    } else {
        memset(dog->vel, 0, sizeof(dog->vel));
    }
    func_005D9380(t);
    enqueue_work_pointer_with_tags2_7(t);
    func_00577870(t, D_006DA968, dog->slots);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}

/* Looks at the floor 60 units ahead in the direction the dog moves: 2 when that floor or the one it stands on is of
   kind 1, 1 when it is more than 5 higher or lower, else 0 (also when the dog does not move). */
s8 classify_floor_ahead(Thing *t) {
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
    func_3405D0(dir, dog->vel, 60.0f / len);
    func_3404F0(ahead, dir, t->pos);
    ahead[1] = Coll_GetFloorHeight(ahead, &kind, 0xFF);
    height = ahead[1];
    if (kind == 1 || t->unk174 == 1) {
        return 2;
    }
    diff = height > floorHeight ? height - floorHeight : floorHeight - height;
    return diff > 5.0f;
}

/* Whether the floor 60 units off in the target's direction (a quarter turn from it in action 2 step 2 and after action
   3 step 4) is more than 20 below the dog. */
s8 test_floor_drops_toward_target(Thing *t) {
    f32 probe[3];
    u8 kind;
    s32 angle;

    angle = (s16)Thing_GetPlayerDirection(t, ((Thing *)t->target)->kind);
    if (t->unkBE8[0] == 3 && t->unkBE8[1] == 4) {
        angle = (s16)(angle + 0x4000);
    } else if (t->act[0] == 2 && t->act[1] == 2) {
        angle = (s16)(angle + 0x4000);
    }
    probe[0] = t->pos[0] + 60.0f * func_3400C0(angle);
    probe[1] = t->pos[1];
    probe[2] = t->pos[2] + 60.0f * func_340100(angle);
    probe[1] = Coll_GetFloorHeight(probe, &kind, 0xFF);
    if (probe[1] < t->pos[1] - 20.0f) {
        return 1;
    }
    return 0;
}
