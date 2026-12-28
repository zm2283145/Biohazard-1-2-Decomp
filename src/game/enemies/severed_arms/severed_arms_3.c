/* BOTH GAMES | game > enemies > severed arms > severed_arms_3.c */
/* GAME.BIN: a script flag test, the waiting and idle steps of several enemy kinds and how they pick a target. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "script.h"
#include "actord.h"
#include "gamedecl.h"
#include "knockback.h"
#include "enemy_ai.h"

/* File 2 has this function at 0x6CBA10 under its address name. */
#ifdef VERSION_F2
#define func_006BBBD0 func_006CBA10
#endif

/* The room's start state of an actor: a nonzero byte selects the first step directly. */
typedef struct {
    u8 pad0[VER(0xC2B, 0xC48)];
    u8 startStep; /* 0xC2B */
} StartView;


extern void *D_0023B268;
extern u8 D_0023BFD8[8];
extern u8 D_0023BFDC[8];
void func_006BBBD0(Thing *t);
void SeveredArms_SetMotion(Thing *t, s32 motion);
void *memset(void *p, s32 c, u32 n);

void SeveredArms_Hurt();
void SeveredArms_Init(Enemy *t);
void SeveredArms_Reset();
void dispatch_actor_6edec0_primary_two_only();
void func_006BBAA0();
void tick_actor_6edec0_primary_one_tracking();

/* Actions. */
void (*D_006FFED0[6])(Enemy *t) = {
    (void (*)(Enemy *t))SeveredArms_Init, (void (*)(Enemy *t))tick_actor_6edec0_primary_one_tracking,
    (void (*)(Enemy *t))dispatch_actor_6edec0_primary_two_only, (void (*)(Enemy *t))SeveredArms_Hurt,
    (void (*)(Enemy *t))func_006BBAA0, (void (*)(Enemy *t))SeveredArms_Reset,
};

KnockDef D_006FFEE8[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -8000, -3750, 6 },
};

#ifdef VERSION_F2
typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F2;
#else
typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F1;
#endif

#ifdef VERSION_F2
CategoryMot12F2 D_00740D30[11] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 102, 102 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 110, 110 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 111, 111 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 112, 112 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 113, 113 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 114, 114 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 115, 115 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 120, 120 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 121, 121 },
};
#else
CategoryMot12F1 D_006FFF30[11] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 102, 102 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 110, 110 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 111, 111 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 112, 112 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 113, 113 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 114, 114 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 115, 115 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 120, 120 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 121, 121 },
};
#endif

typedef struct {
    f32 off[3];
    f32 radius;
    s32 bone;
} ActorHitSphere;

ActorHitSphere D_006FFF00[] = {
    { { 0.0f, 30.0f, 30.0f }, 30.0f, 3 },
    { { 0.0f,  0.0f,  0.0f }, -1.0f, 0 },
};

/* Runs the severed arms for one frame: they answer a hit, run their action, move by their motion and tell the other
   players when their action changed.
   Both games. */
void SeveredArms_Update(Thing *t) {
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->unkC82 = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    Thing_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    if (t->hitPending && SeveredArms_TakeHit(t, 0)) {
        func_006BBBD0(t);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
    }
    t->unkC29 = t->posture;
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->enemyFlags &= ~8;
    D_006FFED0[t->act[0]](t);
    t->moveFlags |= 0x25;
    t->noFloor = 1;
    if (!t->unkC82) {
        Char_RotatedDisplacement((DrawObjFull *)t);
    }
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006FFEE8, (Knock *)t->unkD1C);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
}

/* Sets up an enemy when its room is entered: rebuilds its matrix, clears its fields and enters the
   state its record and the room's scenario select.
   Both games. */
void SeveredArms_Init(Thing *t) {
    StartView *sv = (StartView *)t;
    u8 set;
    s32 start;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    t->noFloor = 1;
    t->enemyFlags |= 0x201;
    t->node = 0xFF;
    t->nextNode = 0xFF;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->shadowDef = 0;
    t->hitShape = D_0023B268;
    t->unk551 = 0;
    t->lookBone = 0;
    t->unkD2C = 0;
    t->unkD40 = 0;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    set = t->set;
    if (gOptionsRoom[0] != gEnemySets[set].room) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        return;
    }
    if (gEnemySets[set].dead & 3) {
        SeveredArms_SetMotion(t, D_0023BFD8[t->unkB9E]);
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 0;
        t->act[3] = 0;
        t->hp = 0;
        t->visible = 0;
    } else {
        start = sv->startStep;
        if (start != 0) {
            SeveredArms_SetMotion(t, D_0023BFDC[start & 0xFF]);
            t->act[0] = 5;
            t->act[1] = sv->startStep;
            t->act[2] = 0;
            t->act[3] = 0;
            t->visible = 0;
            return;
        }
        SeveredArms_SetMotion(t, 0);
        t->posture = 0;
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        func_006BBBD0(t);
    }
    t->tellOthers = 1;
}
