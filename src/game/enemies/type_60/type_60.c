/* BOTH GAMES | game > enemies > type 60 > type_60.c */
/* Enemy type 60, not identified. */

#include "common.h"
#include "thing.h"
#include "ver.h"
#include "object.h"
#include "script.h"

typedef struct {
    s16 v[4];
} Rot4;

extern void (*D_00708460[])(Thing *);

void Thing_UpdateTargetRelation(Thing *t, void *target);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);

/* The room's start state of an actor: a nonzero byte selects the first step directly. */
typedef struct {
    u8 pad0[VER(0xC2B, 0xC48)];
    u8 startStep; /* 0xC2B */
} StartView;

extern u16 D_003065AC[];
extern u8 D_006FB560[];
extern EnemySet D_0071A030[];
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void func_006CCC80(Thing *t);
void *memset(void *p, s32 c, u32 n);
extern void (*D_0023B390[2])(Thing *t);
extern void (*D_0023B398[2])(Thing *t);
void func_006CCC10(Thing *t, s32 a, s32 b);

/* Saves the actor's previous pose, updates its target relation and runs the handler for its action. */
void tick_actor_6ffca0_saved_pose_primary(Thing *t) {
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkC82 = 0;
    t->unkC36 = 0;
    Thing_UpdateTargetRelation(t, t->target);
    t->unkC29 = t->unkBA3;
    D_00708460[t->act[0]](t);
    t->unkC94 |= 0x20B;
    t->unk54A |= 0x25;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}

/* Sets up an enemy when its room is entered: rebuilds its matrix, clears the shape and motion fields
   and enters the state the room's scenario selects. */
void init_admitted_actor_state(Thing *t) {
    StartView *v = (StartView *)t;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 0;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC2E = 0;
    t->unkC9A = 0xFF;
    t->unkC9B = 0xFF;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk1A8 = 0;
    t->unk1D8 = D_006FB560;
    memset(t->unkBE8, 0, 4);
    memset(t->unkC, 0, 8);
    if (D_003065AC[0] != D_0071A030[t->set].room) {
        t->act[0] = 5;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
        return;
    }
    if (v->startStep != 0) {
        t->act[0] = 5;
        t->act[1] = v->startStep;
        t->act[2] = 0;
        t->act[3] = 0;
        return;
    }
    t->act[0] = 1;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    func_006CCC80(t);
    t->unkC36 = 1;
}

/* Runs the handler for the actor's current substate. */
void func_006CC9C0(Thing *t) {
    D_0023B390[t->act[1]](t);
}

/* Counts the actor's timer down and, when it runs out, enters its next state. */
void func_006CC9E0(Thing *t) {
    if (--t->unkE <= 0) {
        func_006CCC10(t, 2, 0);
    }
}

/* Runs the handler for the actor's current substate. */
void func_006CCBC0(Thing *t) {
    D_0023B398[t->act[1]](t);
}

/* Hides the actor and sets the flags that keep it out of play. */
void func_006CCBE0(Thing *t) {
    t->visible = 0;
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 9;
}
