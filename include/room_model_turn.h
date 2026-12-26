#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > room_model_turn.h */
#ifndef ROOM_MODEL_TURN_H
#define ROOM_MODEL_TURN_H

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone_interaction.h"

/* The room script buffer holds the model slot list just after the script. */
typedef struct {
    u8 pad0[0x8004];
    u8 *models;
} RoomModelScript;

#ifdef VERSION_F2
extern u16 D_004776E0[0x80][0x20];
#else
extern u16 gRoomCounters[0x80][0x18];
#endif

extern Character gPlayers[];
extern u32 gEventFlags[];

void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void Player_StartYawModelTask(u8 *o, u8 model, u8 b);
void Job_Clear(Job *j);
void Claim_TakeOrRelease(s32 slot, s32 set, s16 time, u8 owner);
void Actor_QueueReaction(DrawObjFull *o, u8 code);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > room_model_turn.h */
#ifndef ROOM_MODEL_TURN_H
#define ROOM_MODEL_TURN_H

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone_interaction.h"

/* The room script buffer holds the model slot list just after the script. */
typedef struct {
    u8 pad0[0x8004];
    u8 *models;
} RoomModelScript;

#ifdef VERSION_F2
extern u16 D_004776E0[0x80][0x20];
#else
extern u16 gRoomCounters[0x80][0x18];
#endif

extern Character gPlayers[];
extern u32 gEventFlags[];

void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void Player_StartYawModelTask(u8 *o, u8 model, u8 b);
void Job_Clear(Job *j);
void claim_timed_slot(s32 slot, s32 set, s16 time, u8 owner);
void Actor_QueueReaction(DrawObjFull *o, u8 code);

#endif

#else
#ifndef ROOM_MODEL_TURN_H
#define ROOM_MODEL_TURN_H

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone_interaction.h"

/* The room script buffer holds the model slot list just after the script. */
typedef struct {
    u8 pad0[0x8004];
    u8 *models;
} RoomModelScript;

#ifdef VERSION_F2
extern u16 D_004776E0[0x80][0x20];
#else
extern u16 gRoomCounters[0x80][0x18];
#endif

extern Character gPlayers[];
extern u32 gEventFlags[];

void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void Player_StartYawModelTask(u8 *o, u8 model, u8 b);
void Job_Clear(Job *j);
void claim_timed_slot(s32 slot, s32 set, s16 time, u8 owner);
void Actor_QueueReaction(DrawObjFull *o, u8 code);

#endif

#endif
