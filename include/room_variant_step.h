#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > room_variant_step.h */
#ifndef ROOM_VARIANT_STEP_H
#define ROOM_VARIANT_STEP_H

/* Shared view, data declarations, and prototypes for Crow_Update in
   rooms_2.c. */

#include "common.h"
#include "thing.h"
#include "enemy_knock.h"
#include "object.h"

typedef struct ActorHead ActorHead;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} VarVec3;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} VarRot4;

typedef struct {
    u8 pad0[5];
    u8 subFlag;
    u8 pad6[2];
    u8 act0;
    u8 pad9[0x24 - 9];
    ActorHead *target;
    u8 pad28[0x32 - 0x28];
    u8 noHit;
    u8 pad33[5];
    VarVec3 pos;
    VarVec3 prevPos;
    u8 pad50[0x90 - 0x50];
    VarRot4 rot;
    u8 pad98[8];
    VarRot4 prevRot;
    u8 padA8[0x13F - 0xA8];
    u8 hitPending;
    u8 pad140[0x544 - 0x140];
    s16 hp;
    u8 pad546[4];
    u16 moveFlags;
    u8 pad54C[0xBA3 - 0x54C];
    u8 roomByte;
    u8 padBA4[0xC29 - 0xBA4];
    u8 savedRoomByte;
    u8 padC2A[0xC36 - 0xC2A];
    s8 syncCode;
    u8 padC37[0xC82 - 0xC37];
    u8 skipMove;
    u8 padC83[0xC94 - 0xC83];
    u32 varFlags;
    u8 padC98[0xCD8 - 0xC98];
    Knock nodeWork[2];
    u8 padD00[16];
    f32 floorY;
} VariantEActor;

extern void (*D_006D7F90[])(Thing *t);
extern KnockDef D_006D7F78[];

void Enemy_UpdateTargetRelation(Thing *t, ActorHead *target);
void Enemy_DecayKnockDown(Thing *t);
s32 Crow_TakeHit(Thing *t);
void Crow_StartStepTimers(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 se);
s32 Coll_IsLineBlocked(const f32 *from, const f32 *to, s32 kind, s32 skip);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Crow_ShowModelParts(Thing *t);
void Char_RotatedDisplacement(DrawObjFull *o);
void Enemy_AddToHittableList(Thing *t);
void Enemy_RunKnockbacks(Thing *t, KnockDef *defs, Knock *ks);
void apply_variant_e_deltas(DrawObjFull *o);
void Crow_Update(Thing *actor);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > room_variant_step.h */
#ifndef ROOM_VARIANT_STEP_H
#define ROOM_VARIANT_STEP_H

/* Shared view, data declarations, and prototypes for Crow_Update in
   rooms_2.c. */

#include "common.h"
#include "thing.h"
#include "enemy_knock.h"
#include "object.h"

typedef struct ActorHead ActorHead;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} VarVec3;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} VarRot4;

typedef struct {
    u8 pad0[5];
    u8 subFlag;
    u8 pad6[2];
    u8 act0;
    u8 pad9[0x24 - 9];
    ActorHead *target;
    u8 pad28[0x32 - 0x28];
    u8 noHit;
    u8 pad33[5];
    VarVec3 pos;
    VarVec3 prevPos;
    u8 pad50[0x90 - 0x50];
    VarRot4 rot;
    u8 pad98[8];
    VarRot4 prevRot;
    u8 padA8[0x13F - 0xA8];
    u8 hitPending;
    u8 pad140[0x544 - 0x140];
    s16 hp;
    u8 pad546[4];
    u16 moveFlags;
    u8 pad54C[0xBA3 - 0x54C];
    u8 roomByte;
    u8 padBA4[0xC29 - 0xBA4];
    u8 savedRoomByte;
    u8 padC2A[0xC36 - 0xC2A];
    s8 syncCode;
    u8 padC37[0xC82 - 0xC37];
    u8 skipMove;
    u8 padC83[0xC94 - 0xC83];
    u32 varFlags;
    u8 padC98[0xCD8 - 0xC98];
    Knock nodeWork[2];
    u8 padD00[16];
    f32 floorY;
} VariantEActor;

extern void (*D_006D7F90[])(Thing *t);
extern KnockDef D_006D7F78[];

void Thing_UpdateTargetRelation(Thing *t, ActorHead *target);
void Enemy_DecayKnockDown(Thing *t);
s32 Crow_TakeHit(Thing *t);
void Crow_StartStepTimers(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 se);
s32 Coll_IsLineBlocked(const f32 *from, const f32 *to, s32 kind, s32 skip);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Crow_ShowModelParts(Thing *t);
void Char_RotatedDisplacement(DrawObjFull *o);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void Enemy_RunKnockbacks(Thing *t, KnockDef *defs, Knock *ks);
void apply_variant_e_deltas(DrawObjFull *o);
void Crow_Update(Thing *actor);

#endif

#else
#ifndef ROOM_VARIANT_STEP_H
#define ROOM_VARIANT_STEP_H

/* Shared view, data declarations, and prototypes for Room_StepVariantEActor in rooms_2.c. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy_knock.h"
#include "object.h"

typedef struct ObjHead ObjHead;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} VarVec3;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} VarRot4;

typedef struct {
    u8 pad0[5];
    u8 subFlag;
    u8 pad6[2];
    u8 act0;
    u8 pad9[0x24 - 9];
    ObjHead *target;
    u8 pad28[0x32 - 0x28];
    u8 noHit;
    u8 pad33[5];
    VarVec3 pos;
    VarVec3 prevPos;
    u8 pad50[0x90 - 0x50];
    VarRot4 rot;
    u8 pad98[8];
    VarRot4 prevRot;
    u8 padA8[0x13F - 0xA8];
    u8 hitPending;
    u8 pad140[0x544 - 0x140];
    s16 hp;
    u8 pad546[4];
    u16 moveFlags;
    u8 pad54C[VER(0xBA3, 0xBA3) - VER(0x54C, 0x54C)];
    u8 roomByte;
    u8 padBA4[0xC29 - 0xBA4];
    u8 savedRoomByte;
    u8 padC2A[0xC36 - 0xC2A];
    s8 syncCode;
    u8 padC37[0xC82 - 0xC37];
    u8 skipMove;
    u8 padC83[0xC94 - 0xC83];
    u32 varFlags;
    u8 padC98[0xCD8 - 0xC98];
    Knock nodeWork[2];
    u8 padD00[16];
    f32 floorY;
} VariantEActor;

extern void (*D_006D7F90[])(Thing *t);
extern KnockDef D_006D7F78[];

void Thing_UpdateTargetRelation(Thing *t, ObjHead *target);
void Enemy_DecayKnockDown(Thing *t);
s32 Crow_TakeHit(Thing *t);
void Crow_StartStepTimers(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 se);
s32 Coll_IsLineBlocked(const f32 *from, const f32 *to, s32 kind, s32 skip);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Crow_ShowModelParts(Thing *t);
void Char_RotatedDisplacement(DrawObjFull *o);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void Enemy_RunKnockbacks(Thing *t, KnockDef *defs, Knock *ks);
void apply_variant_e_deltas(DrawObjFull *o);
void Room_StepVariantEActor(Thing *actor);

#endif

#endif
