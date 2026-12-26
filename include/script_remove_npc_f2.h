#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > script_remove_npc_f2.h */
#ifndef SCRIPT_REMOVE_NPC_F2_H
#define SCRIPT_REMOVE_NPC_F2_H

#include "common.h"

/* An area and the bit to set. */
typedef struct {
    u8 area;
    u8 unk1[3];
    u8 bit;
} PlaceMarkArgs;

/* The game, as far as the bits of its areas. */
typedef struct {
    u8 unk0[0xCE];
    u8 bits[8];
} GamePlaceMarks;

/* The record of an NPC, as far as its number. */
typedef struct {
    u8 unk0[4];
    u16 id;             /* 0x04 */
    u8 unk6[0x72];
} NpcRecordId;

extern GamePlaceMarks gGame;
extern u8 gRoomNpcIds[];
extern NpcRecordId gNpcRecords[];

s32 func_00663960();
void unregister_first_room_actor_matching();

void Game_SetPlaceMark(PlaceMarkArgs *args);
s32 Script_RemoveNpc(u32 *op);

#endif
#endif
