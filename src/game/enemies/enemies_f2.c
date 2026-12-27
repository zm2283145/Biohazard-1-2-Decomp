/* FILE 2 ONLY | game > enemies > enemies_f2.c */
/* Enemies. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "options.h"
#include "actor_f2.h"
#include "model.h"
#include "effect.h"
#include "job.h"

void Licker_ApplyTiltAndMove(Thing *t);
void GiantBee_ApplyTiltAndMove(Thing *t);
void GiantSpider_ApplyTiltAndMove(Thing *t);
void func_00630E60(Thing *t);

void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);
extern void (*D_00726A60[])(Thing *);

extern u8 D_00760632[];

void Zombie_FirstGrabConnect();
void Zombie_FirstGrabPullIn();
void Zombie_GrabHold();
void Zombie_StartGrabPull();
void func_00679730();
void func_00679920();
void func_00679B60();
void func_00679C40();

/* Enemy_RunStepWhileTargetInMotionB0 */
void (*D_00726A60[8])(Enemy *) = {
    (void (*)(Enemy *))Zombie_StartGrabPull, (void (*)(Enemy *))Zombie_FirstGrabConnect,
    (void (*)(Enemy *))Zombie_FirstGrabPullIn, (void (*)(Enemy *))func_00679730, (void (*)(Enemy *))func_00679920,
    (void (*)(Enemy *))Zombie_GrabHold, (void (*)(Enemy *))func_00679B60, (void (*)(Enemy *))func_00679C40,
};

/* Runs the step of its own that an enemy of kind 0, 6, 7 or 0x24 has.
   File 2 only. */
void Enemy_ApplyTiltAndMoveByType(Thing *t) {
    switch (t->kind) {
    case 0:
        Licker_ApplyTiltAndMove(t);
        break;
    case 6:
        GiantBee_ApplyTiltAndMove(t);
        break;
    case 7:
        GiantSpider_ApplyTiltAndMove(t);
        break;
    case 0x24:
        func_00630E60(t);
        break;
    }
}

/* Hides the enemy and sets one of its unnamed state bytes by its kind (unknowns.tsv).
   File 2 only. */
void Enemy_HideByType(Thing *o) {
    if (o != NULL) {
        o->visible = 0;
        switch (o->kind) {
        case 1:
            FIELD(o, u8, 0xC48) = 0x11;
            break;
        case 0x16:
            FIELD(o, u8, 0xC48) = 1;
            break;
        case 0x1B:
            FIELD(o, u8, 0xC48) = 1;
            break;
        case 0x20:
            FIELD(o, u8, 0xC48) = 7;
            break;
        case 0x29:
            FIELD(o, u8, 0xC48) = 2;
            break;
        case 0x2B:
            FIELD(o, u8, 0xC48) = 4;
            break;
        case 0x2D:
            FIELD(o, u8, 0xC48) = 1;
            break;
        }
    }
}

/* Runs the handler of the enemy's current step while its target stays in state 0xB0; when the target leaves that
   state during steps 2 to 5, gives up and goes on to another action.
   File 2 only. */
void Enemy_RunStepWhileTargetInMotionB0(Thing *t) {
    DrawObjFull *target = t->target;

    t->moveFlags = 0x2C;
    t->enemyFlags |= 0x2000;
    if (target->motionKind != 0xB0 && t->act[2] > 1 && t->act[2] < 6) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        t->enemyFlags &= ~0x2000;
    } else {
        D_00726A60[t->act[2]](t);
    }
}

/* Tells whether byte 2 of an enemy set (the enemy type) is one of the eleven kinds listed.
   File 2 only. */
s32 Enemy_IsInListedTypes(u16 idx) {
    s32 r = 0;

    switch (D_00760632[idx * 0x60]) {
    case 4:
    case 0x11:
    case 0x22:
    case 0x25:
    case 0x2E:
    case 0x35:
    case 0x36:
    case 0x39:
    case 0x3A:
    case 0x3C:
    case 0x3D:
        r = 1;
        break;
    }
    return r;
}
