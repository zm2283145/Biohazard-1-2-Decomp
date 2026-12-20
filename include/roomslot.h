#ifndef ROOMSLOT_H
#define ROOMSLOT_H

#include "common.h"
#include "item.h"

/* The things placed on a room's grid (GAME.BIN: roomsets.c and the files split off it). */

typedef struct {
    s8 rect[4][4];      /* per turn: x0, y0, x1, y1 */
    s8 width;
    s8 height;          /* 0x11: in cells (50 units) */
    s8 depth;
    u8 pad13;
} PlaceShape;           /* 0x14 */

/* Something placed in a room that takes up cells of its grid. */
typedef struct {
    s8 used;
    u8 room;            /* 0x01 */
    union {
        u8 unk2[0x2];
        struct {
            u8 unk_2;                /* 0x2 / 0x2 */
            u8 unk3[1];
        };
    };
    u16 kind;           /* 0x04: gRoomObjTypes entry */
    u8 unk6[2];
    f32 pos[3];         /* 0x08 */
    u16 dir;            /* 0x14: its turn (& 3) */
#ifndef VERSION_F2       /* File 2 has x to h two bytes earlier */
    u8 unk16[2];
#endif
    s8 x;               /* 0x18 / 0x16 */
    s8 y;               /* 0x19 / 0x17 */
    u8 sides;           /* 0x1A / 0x18: which sides it is reached from (by turn) */
    s8 unk1B;           /* 0x1B: (> 0) it cannot be moved (test_room_grid_object_allowed_direction...) */
    s8 push;            /* 0x1C: how long it has been pushed */
    u8 move;            /* 0x1D: the way it is pushed (1 +y, 2 +x, 4 -y, 8 -x) */
    u8 unk1E;
    s8 w;               /* 0x1F / 0x1D */
    s8 d;               /* 0x20: (own size) its height */
    s8 h;               /* 0x21 / 0x1F */
#ifdef VERSION_F2
    s32 flags;          /* 0x20 */
    u8 pad24[8];
    ItemObj *obj;       /* 0x2C */
    s32 unk2C;          /* 0x30 */
    s32 unk30;          /* 0x34 */
    s32 unk34;          /* 0x38 */
    s32 unk38;          /* 0x3C */
#else
    u8 unk22[2];
    s32 flags;          /* 0x24: 1 placed, 4 own size (w, h) */
    ItemObj *obj;       /* 0x28: its thing */
    s32 unk2C;          /* 0x2C: its area (an Aot) */
    s32 unk30;          /* 0x30: its side areas */
    s32 unk34;
    s32 unk38;          /* 0x38: the area on top of it */
#endif
} RoomExtraSlot;        /* 0x3C / 0x40 */

/* The four corners' directions, as (x, z). */
typedef struct {
    f32 v[4][2];
} SlotDirs;

#ifdef VERSION_F2
s32 world_position_to_grid_cell(s32 *out, f32 *pos);
s8 Grid_FindOccupant(s8 x, s8 y);
#endif

extern SlotDirs D_006E5800;

void RoomObj_GetPos(f32 *out, RoomExtraSlot *s);

#endif
