#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > zone.h */
#ifndef ZONE_H
#define ZONE_H

#include "common.h"

/* The room's trigger zones (a list from gZoneList, next at 0x28; gFreeZoneCount 0x80: none). */
typedef struct Zone {
    s32 corner[4][2];   /* 0x00: x, z */
    s32 top;            /* 0x20 */
    s32 bottom;         /* 0x24 */
    struct Zone *next;  /* 0x28 */
    u8 unk2C[4];
    u8 kind;            /* 0x30 */
    u8 unk31;           /* 0x31: who may set it off */
    u8 unk32;           /* 0x32: priority (the lowest wins) */
    u8 unk33;
    void *who;          /* 0x34: who stepped in */
    u8 unk38[4];
    u8 on;              /* 0x3C */
    u8 unk3D;           /* 0x3D */
    u8 unk3E;           /* 0x3E: the kind of who */
    u8 unk3F;
    union {
        s32 *def;       /* 0x40: (kind 0x85) def[0x10] its switch (D_00470090 + 0x4730) */
        s32 id;         /* (kind 5) */
    } u;
    union {
        s32 unk44;          /* 0x44: (kind 3) sub-kind; (kind 4, 13) id */
        struct {
            u8 id;      /* 0x44: object on the room's grid */
            u8 arg;     /* 0x45: action argument */
        } push;
    };
    s32 unk48;          /* 0x48: (for 2) the item it wants in hand */
    s32 unk4C;          /* 0x4C: (kind 11) 1: run script routine unk48 */
    u16 unk50;          /* 0x50 */
    u16 unk52;          /* 0x52: (kind 5) */
    u16 unk54;          /* 0x54: (kind 5) */
    u8 unk56[0x59 - 0x56];
    u8 unk59;           /* 0x59: which of unk5A are set */
    u16 unk5A[8];       /* 0x5A */
    s16 unk6A;          /* 0x6A: (kind 5) */
    s32 unk6C;          /* 0x6C: (kind 5: an s16) */
    u8 unk70;
    u8 unk71;           /* 0x71: (kinds 0, 2) set by script op Scr_SetZoneSwitchValue */
    u8 unk72;           /* 0x72 */
    u8 unk73;
    s32 unk74;          /* 0x74: (kind 5) */
} Zone;

extern Zone *gZoneList;
extern s16 gFreeZoneCount;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > zone.h */
#ifndef ZONE_H
#define ZONE_H

#include "common.h"

/* The room's trigger zones (a list from gZoneList, next at 0x28; gFreeZoneCount 0x80: none). */
typedef struct Zone {
    s32 corner[4][2];   /* 0x00: x, z */
    s32 top;            /* 0x20 */
    s32 bottom;         /* 0x24 */
    struct Zone *next;  /* 0x28 */
    u8 unk2C[4];
    u8 kind;            /* 0x30 */
    u8 unk31;           /* 0x31: who may set it off */
    u8 unk32;           /* 0x32: priority (the lowest wins) */
    u8 unk33;
    void *who;          /* 0x34: who stepped in */
    u8 unk38[4];
    u8 on;              /* 0x3C */
    u8 unk3D;           /* 0x3D */
    u8 unk3E;           /* 0x3E: the kind of who */
    u8 unk3F;
    union {
        s32 *def;       /* 0x40: (kind 0x85) def[0x10] its switch (D_00470090 + 0x4730) */
        s32 id;         /* (kind 5) */
    } u;
    union {
        s32 unk44;          /* 0x44: (kind 3) sub-kind; (kind 4, 13) id */
        struct {
            u8 id;      /* 0x44: object on the room's grid */
            u8 arg;     /* 0x45: action argument */
        } push;
    };
    s32 unk48;          /* 0x48: (for 2) the item it wants in hand */
    s32 unk4C;          /* 0x4C: (kind 11) 1: run script routine unk48 */
    u16 unk50;          /* 0x50 */
    u16 unk52;          /* 0x52: (kind 5) */
    u16 unk54;          /* 0x54: (kind 5) */
    u8 unk56[0x59 - 0x56];
    u8 unk59;           /* 0x59: which of unk5A are set */
    u16 unk5A[8];       /* 0x5A */
    s16 unk6A;          /* 0x6A: (kind 5) */
    s32 unk6C;          /* 0x6C: (kind 5: an s16) */
    u8 unk70;
    u8 unk71;           /* 0x71: (kinds 0, 2) set by script op Scr_SetActorState */
    u8 unk72;           /* 0x72 */
    u8 unk73;
    s32 unk74;          /* 0x74: (kind 5) */
} Zone;

extern Zone *gZoneList;
extern s16 gFreeZoneCount;

#endif

#else
#ifndef ZONE_H
#define ZONE_H

#include "common.h"

/* The room's trigger zones (a list from gZoneList, next at 0x28; gFreeZoneCount 0x80: none). */
typedef struct Zone {
    s32 corner[4][2];   /* 0x00: x, z */
    s32 top;            /* 0x20 */
    s32 bottom;         /* 0x24 */
    struct Zone *next;  /* 0x28 */
    u8 unk2C[4];
    u8 kind;            /* 0x30 */
    u8 unk31;           /* 0x31: who may set it off */
    u8 unk32;           /* 0x32: priority (the lowest wins) */
    u8 unk33;
    void *who;          /* 0x34: who stepped in */
    u8 unk38[4];
    u8 on;              /* 0x3C */
    u8 unk3D;           /* 0x3D */
    u8 unk3E;           /* 0x3E: the kind of who */
    u8 unk3F;
    union {
        s32 *def;       /* 0x40: (kind 0x85) def[0x10] its switch (D_00470090 + 0x4730) */
        s32 id;         /* (kind 5) */
    } u;
    union {
        s32 unk44;          /* 0x44: (kind 3) sub-kind; (kind 4, 13) id */
        struct {
            u8 id;      /* 0x44: object on the room's grid */
            u8 arg;     /* 0x45: action argument */
        } push;
    };
    s32 unk48;          /* 0x48: (for 2) the item it wants in hand */
    s32 unk4C;          /* 0x4C: (kind 11) 1: run script routine unk48 */
    u16 unk50;          /* 0x50 */
    u16 unk52;          /* 0x52: (kind 5) */
    u16 unk54;          /* 0x54: (kind 5) */
    u8 unk56[0x59 - 0x56];
    u8 unk59;           /* 0x59: which of unk5A are set */
    u16 unk5A[8];       /* 0x5A */
    s16 unk6A;          /* 0x6A: (kind 5) */
    s32 unk6C;          /* 0x6C: (kind 5: an s16) */
    u8 unk70;
    u8 unk71;           /* 0x71: (kinds 0, 2) set by script op Scr_SetActorState */
    u8 unk72;           /* 0x72 */
    u8 unk73;
    s32 unk74;          /* 0x74: (kind 5) */
} Zone;

extern Zone *gZoneList;
extern s16 gFreeZoneCount;

#endif

#endif
