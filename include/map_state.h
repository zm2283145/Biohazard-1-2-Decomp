/* BOTH GAMES | include > map_state.h */
#ifndef MAP_STATE_H
#define MAP_STATE_H

#include "common.h"

/* A floor record of the map file (0x5C bytes). */
typedef struct {
    s8 name[0x20];      /* 0x00: its two names, every byte inverted */
    s8 area[0x20];      /* 0x20 */
    u8 level;           /* 0x40: its level (Map_IsLevelShown says whether it is shown) */
    u8 group;           /* 0x41: floors of a group are stacked by height */
#ifdef VERSION_F2
    u8 nparts;          /* 0x42 */
    u8 unk43;
#else
    s16 nparts;         /* 0x42 */
#endif
    s32 parts;          /* 0x44: in the map file, 6 bytes each (byte 0: its room record) */
    s16 size;           /* 0x48: what the doors' size goes by */
    u8 unk4A[2];
    s16 height;         /* 0x4C: the floor above starts here */
    u8 unk4E[2];
    s16 x;              /* 0x50: where a floor that is on no level (0xFF) is drawn (File 2) */
    s16 y;              /* 0x52 */
    u8 unk54[4];
    f32 scale;          /* 0x58 */
} MapFloor;

/* A part of a floor: a room's picture and where it goes on the floor. */
typedef struct {
    u8 room;            /* 0x00: its room record */
    u8 roomKey;         /* 0x01: what test_room_seen and get_or_mark_marker_group are asked for */
    s16 x;              /* 0x02 */
    s16 y;              /* 0x04 */
} MapPart;

/* A room's record in the map file (0x58 bytes). */
typedef struct {
    union { u8 page; u8 unk0; }; /* 0x00: the 256-pixel page of the texture its picture is on: across, and down in bits 2-7 */
    u8 id;              /* 0x01: the room */
    u8 u;               /* 0x02: its picture's place on the page */
    u8 v;               /* 0x03 */
    u16 w;              /* 0x04: its picture's size */
    u16 h;              /* 0x06 */
    s8 nameJp[0x20];    /* 0x08: its name, every byte inverted */
    s8 name[0x30];      /* 0x28: and in the other languages */
} MapRoom;

/* The map screen's state (gMapScreen, 0xD4 bytes, cleared when the map opens): its texture, its draw packets and
   the sprite being drawn. */
typedef struct {
    s32 unk0;
    u32 width;          /* 0x04: the map texture's (0x100-0x400) */
    u32 height;         /* 0x08 */
    u8 unkC[4];
    s32 stride;         /* 0x10: bytes from one item icon row to the next */
    u32 nclut;          /* 0x14: palettes (3: the plain one and two highlighted) */
    union { u8 *pixels; u8 *unk18; }; /* 0x18: the texture */
    u8 *clut;           /* 0x1C: 16 colours each */
    u8 *pkt[2];         /* 0x20: the two draw packets */
    u8 *pktEnd[2];      /* 0x28 */
    s32 unk30;          /* 0x30 */
    union { u8 *cursor; u8 *unk34; }; /* 0x34: where the next packet goes */
    s32 tbp;            /* 0x38 */
    s32 tbp2;           /* 0x3C: the palettes' */
    s32 used;           /* 0x40: bytes of the map buffer used */
    s32 unk44;          /* 0x44: packet entries */
    s32 npackets;       /* 0x48: sprites drawn */
    u8 unk4C[0x50 - 0x4C];
    u32 spriteW;        /* 0x50: the sprite's size, position (from the screen's corner) and depth */
    u32 spriteH;        /* 0x54 */
    s32 spriteX;        /* 0x58 */
    s32 spriteY;        /* 0x5C */
    u32 spriteZ;        /* 0x60 */
    s32 palette;        /* 0x64 */
    u32 rgba;           /* 0x68 */
    u32 nfloors;        /* 0x6C */
    u32 unk70;          /* 0x70 */
    MapRoom *rooms;     /* 0x74 */
    MapFloor *floors;   /* 0x78 */
    u32 u;              /* 0x7C: the sprite's place and size in the texture */
    u32 v;              /* 0x80 */
    u32 tw;             /* 0x84: log2 of width (8-10) */
    u32 th;             /* 0x88 */
    u32 uw;             /* 0x8C */
    u32 vh;             /* 0x90 */
    u8 unk94[0xD4 - 0x94];
} MapState;

#endif
