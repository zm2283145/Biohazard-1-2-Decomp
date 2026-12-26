/* FILE 2 ONLY | include > cell_kind_and_room_parts_f2.h */
#ifndef CELL_KIND_AND_ROOM_PARTS_F2_H
#define CELL_KIND_AND_ROOM_PARTS_F2_H

#include "common.h"
#include "item.h"
#include "options.h"
#include "effect.h"

/* A cell of the item menu, as far as what it holds. */
typedef struct {
    u8 present;         /* 0x00 */
    u8 id;              /* 0x01 */
    u8 unk2[0x46];
    s32 flags;          /* 0x48 */
    u8 unk4C[0x4C];
} MenuCell;

/* The menu screen: two sides of twelve cells. */
typedef struct {
    u8 unk0[5];
    u8 sel;             /* 0x05 */
    u8 unk6[0x1A];
    MenuCell cell[4][12];/* 0x98 */
} MenuScreenCells;

/* The menu screen, from the storage box on. */
typedef struct {
    u8 unk0[0x1D38];
    MenuCell storage[1];
} MenuScreenStorage;

/* A floor of the map file, as far as its parts. */
typedef struct {
    u8 unk0[0x42];
    u8 nparts;          /* 0x42 */
    u8 unk43;
    s32 parts;          /* 0x44 */
    u8 unk48[0x14];
} MapFloorParts;

/* A room of the map file, as far as its number. */
typedef struct {
    u8 unk0;
    u8 id;              /* 0x01 */
    u8 unk2[0x56];
} MapRoomNumber;

/* The map screen, as far as its rooms and floors. */
typedef struct {
    u8 unk0[0x74];
    MapRoomNumber *rooms;   /* 0x74 */
    MapFloorParts *floors; /* 0x78 */
} MapScreenRooms;

extern DrawObjFull gPlayers[];
extern u8 gGamePlayerNo[];
extern u8 *D_0024B22C;
extern s8 D_00723F98[];
extern MapScreenRooms gMapScreen;
extern s32 D_00720AB8[];
extern s32 gMapFile[];

s32 get_session_mode_byte(void);
ItemInfo *ItemSlot_GetInfo(u8 i);
s32 scenario_silences_map_close();

s32 ItemMenu_GetCellListKind(s32 idx, s32 storage);
void list_room_map_parts(s32 room, s32 *parts);

#endif
