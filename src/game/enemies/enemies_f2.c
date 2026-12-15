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

void func_005FFA60(Thing *t);
void func_006ABD90(Thing *t);
void func_006B1770(Thing *t);
void func_00630E60(Thing *t);

void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);
extern void (*D_00726A60[])(Thing *);

extern u8 D_00760632[];

/* Runs the step of its own that an enemy of kind 0, 6, 7 or 0x24 has. */
void func_0057C900(Thing *t) {
    switch (t->kind) {
    case 0:
        func_005FFA60(t);
        break;
    case 6:
        func_006ABD90(t);
        break;
    case 7:
        func_006B1770(t);
        break;
    case 0x24:
        func_00630E60(t);
        break;
    }
}

/* Hides the enemy and sets byte 0xC48 by its kind. */
void func_0057D430(Thing *o) {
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

/* Runs the D_00726A60 handler for the enemy's current step while its target stays in state 0xB0; when the target leaves
   that state during steps 2 to 5, gives up and goes on to another action. */
void func_00679440(Thing *t) {
    DrawObjFull *target = t->target;

    t->unk54A = 0x2C;
    t->unkC94 |= 0x2000;
    if (target->unk54F != 0xB0 && t->act[2] > 1 && t->act[2] < 6) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        t->unkC94 &= ~0x2000;
    } else {
        D_00726A60[t->act[2]](t);
    }
}

/* Tells whether byte 2 of an enemy set (the enemy type) is one of the eleven kinds listed. */
s32 func_007140B0(u16 idx) {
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
