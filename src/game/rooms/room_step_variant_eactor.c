/* BOTH GAMES | game > rooms > room_step_variant_eactor.c */
/* Rooms. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "shot.h"
#include "talkcond.h"
#include "room_variant_step.h"

#ifndef VERSION_F2
void Crow_Attack();
void Crow_Down();
void Crow_Init();
void Crow_RunHurtAction();
void Crow_RunMoveAction();
void Crow_Waiting();
#endif

#ifndef VERSION_F2
/* Actions. */
void (*D_006D7F90[6])(Enemy *t) = {
    (void (*)(Enemy *t))Crow_Init, (void (*)(Enemy *t))Crow_RunMoveAction, (void (*)(Enemy *t))Crow_Attack,
    (void (*)(Enemy *t))Crow_RunHurtAction, (void (*)(Enemy *t))Crow_Down, (void (*)(Enemy *t))Crow_Waiting,
};
#endif

#ifndef VERSION_F2
KnockDef D_006D7F78[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};
#endif

/* Sends the item record's type to the actor command that handles it: 0x193 to the b6 snapshot, 0x3201 to the b8 one; returns 1 for those two.
   match: the two commands are declared with the item index as a second argument, which the original's caller leaves in a1. */

/* Runs a crow/variant-E enemy's per-frame hit, floor-height, action table, displacement, and sync steps.
   File 1 only. */
void Room_StepVariantEActor(Thing *actor) {
    VariantEActor *o = (VariantEActor *)actor;
    u8 attr;
    f32 down[3];

    o->prevPos = o->pos;
    o->prevRot = o->rot;
    o->moveFlags = 0;
    o->skipMove = 0;
    o->noHit = 0;
    o->syncCode = 0;
    if (o->subFlag != 0) {
        o->moveFlags |= 0x21;
    }
    Thing_UpdateTargetRelation(actor, o->target);
    Enemy_DecayKnockDown(actor);
    if (o->hitPending != 0 && Crow_TakeHit(actor) != 0) {
        Crow_StartStepTimers(actor);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(actor, 2);
    }
    o->savedRoomByte = o->roomByte;
    down[1] = -1000.0f;
    down[0] = 0.0f;
    down[2] = 0.0f;
    func_003404F0(down, down, &o->pos.x);
    if (Coll_IsLineBlocked(&o->pos.x, down, 0xFF, 0x81) == 1) {
        o->floorY = Coll_GetFloorHeight(&o->pos.x, &attr, 0xFF);
    }
    if (o->hp <= 0) {
        o->varFlags |= 0x201;
    } else {
        o->varFlags &= ~1;
        o->varFlags &= ~0x200;
    }
    o->varFlags &= ~8;
    o->varFlags |= 0x40;
    D_006D7F90[o->act0](actor);
    Crow_ShowModelParts(actor);
    if (o->skipMove == 0) {
        Char_RotatedDisplacement((DrawObjFull *)actor);
    }
    enqueue_work_pointer_with_tags2_7(actor);
    Enemy_RunKnockbacks(actor, D_006D7F78, o->nodeWork);
    apply_variant_e_deltas((DrawObjFull *)actor);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(actor, o->syncCode);
}
