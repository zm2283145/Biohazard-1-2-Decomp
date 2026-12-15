/* BOTH GAMES | game > enemies > severed arms > update.c */
/* Severed arms. Dispatch the action and update the joints. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "object.h"

#ifdef VERSION_F2
#define func_006BBBD0 func_006CBA10
#define D_006FD178 D_0073E0E8
#endif

typedef struct {
    s16 v[4];
} Rot4;

extern Vec3 D_006FD178;
extern void (*D_006FFED0[])(Enemy *);
extern u8 D_006FFEE8[];

void Thing_UpdateTargetRelation(Enemy *t, void *target);
void decrement_actor_c2e_timer(Enemy *t);
s32 func_006BBC80(Enemy *t, s32 a);
void func_006BBBD0(Enemy *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Enemy *t, s32 code);
void build_rotated_actor_displacement_candidate_0062CA30(Enemy *t);
void enqueue_work_pointer_with_tags2_7(Enemy *t);
void func_00577870(Enemy *t, void *defs, void *ks);

/* Save the previous pose, handle a hit, then run the current action and update the joints. */
void tick_actor_6edec0_snapshot_response_primary_dispatch_and_joint_slots_candidate(Enemy *t) {
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->noHitTimer = 0;
    t->unkC36 = 0;
    Thing_UpdateTargetRelation(t, t->target);
    decrement_actor_c2e_timer(t);
    if (t->unk13F && func_006BBC80(t, 0)) {
        func_006BBBD0(t);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
    }
    t->unkC29 = t->unkBA3;
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    t->unkC94 &= ~8;
    D_006FFED0[t->act[0]](t);
    t->unk54A |= 0x25;
    t->unkBA5 = 1;
    if (!t->unkC82) {
        build_rotated_actor_displacement_candidate_0062CA30(t);
    }
    enqueue_work_pointer_with_tags2_7(t);
    func_00577870(t, D_006FFEE8, t->unkD1C);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}
