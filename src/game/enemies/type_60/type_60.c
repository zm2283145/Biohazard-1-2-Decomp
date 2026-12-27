/* BOTH GAMES | game > enemies > type 60 > type_60.c */
/* Enemy type 60, not identified. */

#include "common.h"
#include "thing.h"
#include "ver.h"
#include "object.h"
#include "script.h"
#include "actor_hit_sphere.h"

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

/* The initial sphere has zero radius. */
ActorHitSphere D_006FB560[2] = {
    { { 0.0f, 0.0f, 0.0f },  0.0f, 0 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

extern u16 gOptionsRoom[];
extern EnemySet gEnemySets[];
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void Enemy60_SetStepTimers(Thing *t);
void *memset(void *p, s32 c, u32 n);
extern void (*D_0023B390[2])(Thing *t);
extern void (*D_0023B398[2])(Thing *t);
void Enemy60_StartAction(Thing *t, s32 a, s32 b);

#ifndef VERSION_F2
void Enemy60_RunStep();
void Enemy60_UnusedActionFour();
void Enemy60_UnusedActionThree();
#endif
void Enemy60_Move(Enemy *t);
void func_006CCBC0(Enemy *t);
void init_admitted_actor_state(Enemy *t);
#ifdef VERSION_F2
void func_006D6AD0();
void func_006D6CB0();
void func_006D6CC0();
#endif

#ifdef VERSION_F2
void (*D_00708460[6])(Enemy *) = {
    (void (*)(Enemy *))init_admitted_actor_state, (void (*)(Enemy *))Enemy60_Move, (void (*)(Enemy *))func_006D6AD0,
    (void (*)(Enemy *))func_006D6CB0, (void (*)(Enemy *))func_006D6CC0, (void (*)(Enemy *))func_006CCBC0,
};
#else
void (*D_00708460[6])(Enemy *) = {
    (void (*)(Enemy *))init_admitted_actor_state, (void (*)(Enemy *))Enemy60_Move, (void (*)(Enemy *))Enemy60_RunStep,
    (void (*)(Enemy *))Enemy60_UnusedActionThree, (void (*)(Enemy *))Enemy60_UnusedActionFour,
    (void (*)(Enemy *))func_006CCBC0,
};
#endif

/* Saves the actor's previous pose, updates its target relation and runs the handler for its action.
   Both games. */
void tick_actor_6ffca0_saved_pose_primary(Thing *t) {
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x10;
    t->unkC82 = 0;
    t->tellOthers = 0;
    Thing_UpdateTargetRelation(t, t->target);
    t->unkC29 = t->posture;
    D_00708460[t->act[0]](t);
    t->enemyFlags |= 0x20B;
    t->moveFlags |= 0x25;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
}

/* Sets up an enemy when its room is entered: rebuilds its matrix, clears the shape and motion fields
   and enters the state the room's scenario selects.
   Both games. */
void init_admitted_actor_state(Thing *t) {
    StartView *v = (StartView *)t;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 0;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    t->node = 0xFF;
    t->nextNode = 0xFF;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->shadowDef = 0;
    t->hitShape = D_006FB560;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    if (gOptionsRoom[0] != gEnemySets[t->set].room) {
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
    Enemy60_SetStepTimers(t);
    t->tellOthers = 1;
}

/* Runs the handler for the actor's current substate.
   Both games. */
void Enemy60_Move(Thing *t) {
    D_0023B390[t->act[1]](t);
}

/* Counts the actor's timer down and, when it runs out, enters its next state.
   Both games. */
void Enemy60_CountDownStep(Thing *t) {
    if (--t->timer1 <= 0) {
        Enemy60_StartAction(t, 2, 0);
    }
}

/* Runs the handler for the actor's current substate.
   Both games. */
void func_006CCBC0(Thing *t) {
    D_0023B398[t->act[1]](t);
}

/* Hides the actor and sets the flags that keep it out of play.
   Both games. */
void Enemy60_HideStep(Thing *t) {
    t->visible = 0;
    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 9;
}
