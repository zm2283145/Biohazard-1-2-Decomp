#ifdef UPSTREAM_F2_PORT
/* FILE 2 ONLY | include > enemy_update_f2.h */
#ifndef ENEMY_UPDATE_F2_H
#define ENEMY_UPDATE_F2_H

#include "common.h"
#include "actor_f2.h"
#include "object.h"
#include "thing.h"

/* File 2's common enemy update and enemy messages: the functions that take an enemy as an ActorD or an ActorF2, or a
   network record, and the ones of other parts that they call. */

/* from common_update_f2.c */
u8 *Enemy_PackInterest(ActorF2 *a, u8 *p, s8 bit, s8 *end, u16 group, u16 count);
u8 *Enemy_UnpackInterest(ActorF2 *a, u8 *p, s8 bit, s8 *end, u16 group, u16 count);

/* from enemy_messages_f2.c */
void Enemy_SetTargetByIdF2(ActorF2 *a, s32 slot);

#endif

#else
#ifndef ENEMY_UPDATE_F2_H
#define ENEMY_UPDATE_F2_H

#include "common.h"
#include "actor_f2.h"
#include "object.h"
#include "thing.h"

/* File 2's common enemy update and enemy messages: the functions that take an enemy as an ActorD or an ActorF2, or a
   network record, and the ones of other parts that they call. */

/* from common_update_f2.c */
u8 *Enemy_PackInterest(ActorF2 *a, u8 *p, s8 bit, s8 *end, u16 group, u16 count);
u8 *Enemy_UnpackInterest(ActorF2 *a, u8 *p, s8 bit, s8 *end, u16 group, u16 count);

/* from enemy_messages_f2.c */
void Enemy_SetTargetByIdF2(ActorF2 *a, s32 slot);

#endif

#endif
