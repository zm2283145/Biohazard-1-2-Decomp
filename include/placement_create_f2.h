#ifdef UPSTREAM_F2_PORT
/* FILE 2 ONLY | include > placement_create_f2.h */
#ifndef PLACEMENT_CREATE_F2_H
#define PLACEMENT_CREATE_F2_H

#include "common.h"
#include "enemy.h"
#include "thing.h"

extern u16 D_490C10[]; /* the enemy types that go from room to room */
extern u8 D_00720030[]; /* per room: how many enemy sets it has */
extern u8 D_007200B0[]; /* per room: the first */

Thing *Enemy_Alloc(s32 back);
void Enemy_LoadAssets(u8 n, u8 slot, u8 type, u8 def, s32 shared);
void Enemy_HideByType(Thing *t);
void Enemy_SetUpFromSet(Thing *t, EnemySet *e);
void Enemy_LoadTargetPriorities(Thing *t);
void load_enemy_type_sounds(u8 *types);
s8 Enemy_IsTypeAllowed(s32 id);
s32 Actor_InViewRoomGroup(u8 *actor);
void func_00341EB0();

#endif

#else
/* FILE 2 ONLY | include > placement_create_f2.h */
#ifndef PLACEMENT_CREATE_F2_H
#define PLACEMENT_CREATE_F2_H

/* File 2: creating the enemies of the room the players have entered. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "collection_f2.h"
#include "enemy_placement.h"
#include "hit_shapes.h"

extern s8 D_24B1D4;
extern s16 D_00719150[];
extern void *D_00719220[];
extern Slot1468 D_0042A2C0[];
extern u32 D_006D6150[];
extern u8 D_0048C030[];
extern u8 D_0048E620[][0x3EC];
extern EnemyMotions D_0048FDB0[];
typedef struct { u8 pad[0x10B4]; u32 setFlags[8]; } WorldSetFlagsF2;
s32 test_scene_record_in_active_group(EnemySet *e);
s32 test_thing_def_flag_nonzero(Thing *t);
s8 read_thing_variant_signed(Thing *t);
s32 Character_LoadDataBlock(DrawObjFull *o, s8 table, s32 index);
void func_00347580(Thing *t, s32 a);
void *memset(void *p, s32 c, u32 n);


#include "common.h"
#include "enemy.h"
#include "thing.h"

extern u16 D_490C10[]; /* the enemy types that go from room to room */
extern u8 D_00766630[]; /* per room: how many enemy sets it has */
extern u8 D_007200B0[]; /* per room: the first */

Thing *Enemy_Alloc(s32 back);
void Enemy_LoadAssets(u8 n, u8 slot, u8 type, u8 def, s32 shared);
void Enemy_HideByType(Thing *t);
void Enemy_SetUpFromSet(Thing *t, EnemySet *e);
void func_00697200(Thing *t);
void load_enemy_type_sounds(u8 *types);
s8 Enemy_IsTypeAllowed(s32 id);
s32 func_1B2E80(u8 *actor);
void func_00341EB0();



/* Whether the event flag an enemy set waits for is set.
   File 2 only. */

#endif

#endif
