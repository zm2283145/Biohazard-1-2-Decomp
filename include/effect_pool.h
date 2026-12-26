#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > effect_pool.h */
/* The effect pool and the effects that live in it: prototypes shared by the files of src/game/effects. */
#ifndef EFFECT_POOL_H
#define EFFECT_POOL_H

#include "common.h"
#include "effect.h"

Obj250L *Effect_Alloc(Obj250L *at, u8 list, s8 where);
void Effect_FreeAllInList(u8 list);
void Effect_LinkAfter(Obj250L *at, Obj250L *p, u8 list);
void Effect_LinkAtHead(Obj250L *p, u8 list);
void Effect_LinkAtTail(Obj250L *p, u8 list);
void Effect_LinkBefore(Obj250L *at, Obj250L *p, u8 list);
void Effect_QueueList0F2(void);
void Effect_QueueList1(void);
f32 Effect_ShowIfRoomAllows(Obj250L *e);
void Effect_UpdateFalling(Obj250L *e);
void Effect_UpdateList(u8 list);
void Effect_UpdateOnCharacterJoint(Obj250L *e);
void Effect_UpdateParts(Obj250L *e);
void func_005B99B0(Obj250L *e);
void Effect_SetDefaultTint(Obj250L *e);
void func_00627AC0(Obj250L *e, s16 model);
void Effect_ResetScaleAndColour(Obj250L *e, s16 model);
void Effect_SelectVariant(Obj250L *p, u16 id, s16 variant);
void Effect_UpdateThenFadeOut(Obj250L *e);

#endif

#else
/* The effect pool and the effects that live in it: prototypes shared by the files of src/game/effects. */
#ifndef EFFECT_POOL_H
#define EFFECT_POOL_H

#include "common.h"
#include "effect.h"

Obj250L *Effect_Alloc(Obj250L *at, u8 list, s8 where);
void Effect_FreeAllInList(u8 list);
void Effect_LinkAfter(Obj250L *at, Obj250L *p, u8 list);
void Effect_LinkAtHead(Obj250L *p, u8 list);
void Effect_LinkAtTail(Obj250L *p, u8 list);
void Effect_LinkBefore(Obj250L *at, Obj250L *p, u8 list);
void Effect_QueueList0F2(void);
void Effect_QueueList1(void);
f32 Effect_ShowIfRoomAllows(Obj250L *e);
void Effect_UpdateFalling(Obj250L *e);
void Effect_UpdateList(u8 list);
void Effect_UpdateOnCharacterJoint(Obj250L *e);
void Effect_UpdateParts(Obj250L *e);
void func_005B99B0(Obj250L *e);
void Effect_SetDefaultTint(Obj250L *e);
void func_00627AC0(Obj250L *e, s16 model);
void Effect_ResetScaleAndColour(Obj250L *e, s16 model);
void Effect_SelectVariant(Obj250L *p, u16 id, s16 variant);
void Effect_UpdateThenFadeOut(Obj250L *e);

#endif

#endif
