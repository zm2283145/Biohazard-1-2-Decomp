/* FILE 1 ONLY | game > enemies > common > gamma_hunter_init_f1.c */
/* What enemies share: distances, picking a target, getting up again. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "ver.h"
#include "effect.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "enemy_splash.h"
#include "sce.h"

/* The start every character shares. */
typedef struct {
    s8 active;
    s8 visible;
    u8 type;            /* 0x2: 0 a player, 1 an NPC */
    s8 index;           /* 0x3: in its pool */
} ObjHead;

typedef struct {
    s16 v[4];
} HunterRot4;

typedef struct {
    u8 pad0[VER(0xCD8, 0xCD8)];
    union {
        Knock hitSlots[2]; /* 0xCD8 */
        struct {
            u8 padCD8[0x10];
            u8 unkCE8;     /* 0xCE8 */
            u8 padCE9[0x13];
            u8 unkCFC;     /* 0xCFC */
        };
    };
    f32 savedPrevY;        /* 0xD00 */
} HunterView;

f32 Enemy_MeasureTargetDistance(Thing *t, ObjHead *target);
s16 Thing_GetTargetAngle(Thing *t, ObjHead *target);

KnockDef D_006D62D8[2] __attribute__((aligned(8))) = {
    { 4000, 2000, 6 },
    { -4000, -2000, 6 },
};

typedef void (*EnemyStep)(Thing *t);

void GammaHunter_Attack();
void GammaHunter_Down();
void GammaHunter_Hurt();
void GammaHunter_Move();

/* Actions. */
EnemyStep D_006D6230[5] = {
    GammaHunter_Init,
    GammaHunter_Move,
    GammaHunter_Attack,
    GammaHunter_Hurt,
    GammaHunter_Down,
};

/* Runs a gamma hunter (type 23) for one frame: refreshes target distance and angle, reacts to hits, steps its action,
   applies root movement, queues it for drawing and syncs action changes online.
   File 1 only. */
void GammaHunter_Update(Thing *t) {
    HunterView *v = (HunterView *)t;
    ObjHead *target;
    s32 result;

    v->savedPrevY = t->prevPos[1];
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(HunterRot4 *)t->prevRot = *(HunterRot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->unkC82 = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x100;
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = Thing_GetTargetAngle(t, target);
    }
    Enemy_DecayKnockDown(t);
    if (t->timer0 > 0) {
        t->timer0--;
    }
    if (t->hitPending != 0) {
        result = GammaHunter_TakeHit(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                GammaHunter_SetStepTimers(t);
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
    GammaHunter_UpdateWaterFloor(t);
    D_006D6230[t->act[0]](t);
    if (t->unkC82 == 0) {
        GammaHunter_ApplyRootMotion(t);
    } else {
        memset(t->vel, 0, sizeof(t->vel));
    }
    enqueue_work_pointer_with_tags2_7(t);
    Enemy_RunKnockbacks(t, D_006D62D8, v->hitSlots);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
    if (is_session_submode_1_or_2() == 1) { /* match: the compare stays with nothing left to skip */
        return;
    }
}

/* Sets up a gamma hunter's collision spheres, shadow, turn speeds and initial or dead pose.
   File 1 only. */
void GammaHunter_Init(Thing *t) {
    HunterView *v = (HunterView *)t;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1;
    t->castsShadow = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->shadowDef = D_0023AB68[0];
    t->hitShape = D_0023AB6C[0];
    t->unkC70 = *D_0023AB70[0];
    *(Vec4f *)t->sphere = t->unkC70;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    t->enemyFlags |= 0x40;
    t->enemyFlags |= 0x201;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 5;
    t->lookBone = 0x11;
    v->unkCE8 = 0;
    v->unkCFC = 0;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    t->turnSpeed = 0xB6;
    t->turnSpeed2 = 0x16C;
    if (gEnemySets[t->set].dead & 3) {
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 5;
        t->act[3] = 0;
        if (t->act[1] != 0 && t->act[1] != 3 && t->act[1] != 6) {
            if (t->inWater != 0) {
                t->act[1] = 0;
            } else {
                t->act[1] = 6;
            }
        }
    } else {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        GammaHunter_SetStepTimers(t);
        t->tellOthers = 1;
    }
    GammaHunter_RestartMotion((DrawObjFull *)t);
    construct_actor_attached_type32_effect_unless_definition_excludes_candidate(t, 2);
}
