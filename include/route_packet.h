#ifdef UPSTREAM_F2_PORT
#ifndef ROUTE_PACKET_H
#define ROUTE_PACKET_H

/* Shared declarations for enemy-set route arrival packets and door-slot initialization in rooms_3.c. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "model.h"

typedef struct {
    u8 unk0[62];
    s16 msgAux;
} RouteSetAux;

typedef struct {
    u8 unk0;
    u8 model;
    u8 unk2;
    u8 active;
    u8 visible;
    u8 unk5;
    u8 doorModel;
    u8 prog;
    u8 step;
    u8 flags9;
    u8 motion;
    u8 unkB[21];
    Mat44 pose;
} DoorSlotEntry;

typedef struct {
    u8 unk0[VER(0x4730, 0x4F40)];
    DoorSlotEntry entries[16];
} DoorSlotWork;

typedef struct {
    u8 unk0[48];
    u8 kind;
    u8 unk31[19];
    u8 model2;
    u8 unk45[7];
    u8 model0;
    u8 unk4D[11];
    u8 var2;
    u8 unk59[7];
    u8 var0;
} DoorRec;

extern u8 gNetMsg[];
extern u8 gEnemyPool[][VER(3472, 3504)];

s32 is_session_submode_1_or_2(void);
u8 *encode_float_xyz(f32 *pos, u8 *out, s8 unused, s8 *flag);
#ifdef UPSTREAM_F2_PORT
void func_001AF000(s32 kind, void *buf, s32 a, s32 size);
#else
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
#endif
void EnemySet_ApplyToEnemy(Enemy *entity, EnemySet *rec);
void func_0057D4E0(Enemy *entity, EnemySet *rec);
void Npc_SendRouteArrivePacket(EnemySet *rec, s32 node, s32 place, s16 aux);
void start_door_slot_program_from_zone(u8 slot);

#endif

#else
#ifndef ROUTE_PACKET_H
#define ROUTE_PACKET_H

/* Shared declarations for enemy-set route arrival packets and door-slot initialization in rooms_3.c. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "model.h"

typedef struct {
    u8 unk0[62];
    s16 msgAux;
} RouteSetAux;

typedef struct {
    u8 unk0;
    u8 model;
    u8 unk2;
    u8 active;
    u8 visible;
    u8 unk5;
    u8 doorModel;
    u8 prog;
    u8 step;
    u8 flags9;
    u8 motion;
    u8 unkB[21];
    Mat44 pose;
} DoorSlotEntry;

typedef struct {
    u8 unk0[VER(0x4730, 0x4F40)];
    DoorSlotEntry entries[16];
} DoorSlotWork;

typedef struct {
    u8 unk0[48];
    u8 kind;
    u8 unk31[19];
    u8 model2;
    u8 unk45[7];
    u8 model0;
    u8 unk4D[11];
    u8 var2;
    u8 unk59[7];
    u8 var0;
} DoorRec;

extern u8 gNetMsg[];
extern u8 gEnemyPool[][VER(3472, 3504)];

s32 is_session_submode_1_or_2(void);
u8 *encode_float_xyz(f32 *pos, u8 *out, s8 unused, s8 *flag);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
void EnemySet_ApplyToEnemy(Enemy *entity, EnemySet *rec);
void func_0057D4E0(Enemy *entity, EnemySet *rec);
void Npc_SendRouteArrivePacket(EnemySet *rec, s32 node, s32 place, s16 aux);
void start_door_slot_program_from_zone(u8 slot);

#endif

#endif
