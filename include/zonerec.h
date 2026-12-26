#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > zonerec.h */
#ifndef ZONEREC_H
#define ZONEREC_H

#include "common.h"

/* A zone of the room's list gZoneList, as the script ops that walk it by prev (from the last zone) see it. Aot is
   the same record (collision and door views); this one holds the fields the ops use. */
typedef struct ZoneRec {
    u8 unk0[0x28];
    struct ZoneRec *prev;   /* 0x28 */
    u8 unk2C[4];
    u8 kind;                /* 0x30 */
    u8 unk31[0xB];
    u8 enabled;             /* 0x3C */
    u8 unk3D[3];
    s32 id;                 /* 0x40 */
    union {
        s32 id2;            /* the second id (most kinds) */
        s16 res[4];         /* kind 0x80: a mode and three halfwords */
    } at44;                 /* 0x44 (8 bytes) */
    u8 unk4C[4];
    s32 unk50;              /* 0x50: (kind 2) read as a word; kind 5 writes its low halfword */
    u8 unk54[2];
    u16 unk56;              /* 0x56 */
    u8 unk58;               /* 0x58 */
    u8 unk59[0x62 - 0x59];
    s16 unk62;              /* 0x62 */
    u8 unk64[2];
    s16 unk66;              /* 0x66 */
    s32 unk68;              /* 0x68 */
    s32 unk6C;              /* 0x6C */
    u8 unk70[2];
    u8 unk72;               /* 0x72 */
    u8 unk73[0x84 - 0x73];
    s16 unk84;              /* 0x84 */
    s16 unk86;              /* 0x86 */
    u8 unk88;               /* 0x88 */
} ZoneRec;

extern s16 gFreeZoneCount;      /* 0x80: the list is empty */
extern ZoneRec *gZoneList; /* the list's last zone */

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > zonerec.h */
#ifndef ZONEREC_H
#define ZONEREC_H

#include "common.h"

/* A zone of the room's list gZoneList, as the script ops that walk it by prev (from the last zone) see it. Aot is
   the same record (collision and door views); this one holds the fields the ops use. */
typedef struct ZoneRec {
    u8 unk0[0x28];
    struct ZoneRec *prev;   /* 0x28 */
    u8 unk2C[4];
    u8 kind;                /* 0x30 */
    u8 unk31[0xB];
    u8 enabled;             /* 0x3C */
    u8 unk3D[3];
    s32 id;                 /* 0x40 */
    union {
        s32 id2;            /* the second id (most kinds) */
        s16 res[4];         /* kind 0x80: a mode and three halfwords */
    } at44;                 /* 0x44 (8 bytes) */
    u8 unk4C[4];
    s32 unk50;              /* 0x50: (kind 2) read as a word; kind 5 writes its low halfword */
    u8 unk54[2];
    u16 unk56;              /* 0x56 */
    u8 unk58;               /* 0x58 */
    u8 unk59[0x62 - 0x59];
    s16 unk62;              /* 0x62 */
    u8 unk64[2];
    s16 unk66;              /* 0x66 */
    s32 unk68;              /* 0x68 */
    s32 unk6C;              /* 0x6C */
    u8 unk70[2];
    u8 unk72;               /* 0x72 */
    u8 unk73[0x84 - 0x73];
    s16 unk84;              /* 0x84 */
    s16 unk86;              /* 0x86 */
    u8 unk88;               /* 0x88 */
} ZoneRec;

extern s16 gFreeZoneCount;      /* 0x80: the list is empty */
extern ZoneRec *gZoneList; /* the list's last zone */

#endif

#else
#ifndef ZONEREC_H
#define ZONEREC_H

#include "common.h"

/* A zone of the room's list gZoneList, as the script ops that walk it by prev (from the last zone) see it. aots.c's
   Aot is the same record (collision and door views); this one holds the fields the ops use. */
typedef struct ZoneRec {
    u8 unk0[0x28];
    struct ZoneRec *prev;   /* 0x28 */
    u8 unk2C[4];
    u8 kind;                /* 0x30 */
    u8 unk31[0xB];
    u8 enabled;             /* 0x3C */
    u8 unk3D[3];
    s32 id;                 /* 0x40 */
    union {
        s32 id2;            /* the second id (most kinds) */
        s16 res[4];         /* kind 0x80: a mode and three halfwords */
    } at44;                 /* 0x44 (8 bytes) */
    u8 unk4C[4];
    s32 unk50;              /* 0x50: (kind 2) read as a word; kind 5 writes its low halfword */
    u8 unk54[2];
    u16 unk56;              /* 0x56 */
    u8 unk58;               /* 0x58 */
    u8 unk59[0x62 - 0x59];
    s16 unk62;              /* 0x62 */
    u8 unk64[2];
    s16 unk66;              /* 0x66 */
    s32 unk68;              /* 0x68 */
    s32 unk6C;              /* 0x6C */
    u8 unk70[2];
    u8 unk72;               /* 0x72 */
    u8 unk73[0x84 - 0x73];
    s16 unk84;              /* 0x84 */
    s16 unk86;              /* 0x86 */
    u8 unk88;               /* 0x88 */
} ZoneRec;

extern s16 gFreeZoneCount;      /* 0x80: the list is empty */
extern ZoneRec *gZoneList; /* the list's last zone */

#endif

#endif
