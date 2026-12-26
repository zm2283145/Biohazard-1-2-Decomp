/* BOTH GAMES | include > engine_starting_up_types.h */
#ifndef ENGINE_STARTING_UP_TYPES_H
#define ENGINE_STARTING_UP_TYPES_H

#include "common.h"

/* Two columns of one table of {first texture, count} pairs, each read through its own symbol. */
typedef struct {
    s32 v;
    s32 pad;
} TexRange;

/* Loaded textures: 256 slots of {texture, id, ...}. */
struct TexSlot {
    s32 tex;            /* texture handle */
    s32 id;
    s16 w, h;
    s16 bpp;
    s16 refs;
};

typedef struct {
    u8 unk0[0x14];
    s32 size;           /* 0x14: bytes to check (0: none) */
} DnasData;

typedef struct {
    f32 v0[3], v1[3];
} AxisLine;             /* 0x18 */

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[2];
    u16 anims[0x640];   /* 0x4 */
} RosterMotions;        /* 0xC84 */

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[2];
    u16 anims[0x1F4];   /* 0x4 */
} RosterMotions2;       /* 0x3EC */

/* Heap marks: up to 8 nested save points of the main heap, each with how much was taken since. */
typedef struct {
    u32 *mark;
    s32 size;
} HeapMark;

typedef struct {
    char build[10];     /* "YYMMDDhh" */
    char version[10];   /* "1000" */
    s32 unk14;
} BuildInfo;

typedef struct {
    u32 a3065D8;
    u32 a3065DC;
    u32 a3065E0;
    u8 pad3065E4[0xc];
    u32 a3065F0;
    u32 a3065F4;
    u32 a3065F8;
    u32 a3065FC;
    u32 a306600;
    u32 a306604;
    u32 a306608;
    u32 a30660C;
    u32 a306610;
    u32 a306614;
    u32 a306618;
    u32 a30661C;
    u32 a306620;
    u32 a306624;
    u32 a306628;
    u32 a30662C;
    u32 a306630;
    u32 a306634;
    u32 a306638;
    u32 a30663C;
    u32 a306640;
} GameAreas;

/* The build-id delimiters " :\t\n" (see func_001B98A0). */
typedef struct {
    char s[5];
} Delims;

typedef struct {
    s32 target;
    u8 pad[0x14];
} AdxStreamTarget;

/* The ADX streams: 0 BGM, 1 and 2 sound effects. */
typedef struct {
    s8 paused;     /* 0x00: 1 while the stream is paused */
    s8 nch;        /* 0x01 */
    s8 wait;       /* 0x02: started paused, waiting for the go */
    s8 started;    /* 0x03 */
    s32 vol;       /* 0x04 */
    s32 target;    /* 0x08 */
    f32 speed;     /* 0x0C: volume fade per frame */
    f32 fvol;      /* 0x10 */
    s32 limit;     /* 0x14: the fade stops here */
} AdxStream;

/* A second view of gAdxStreams's volumes, read through their own symbol. */
typedef struct {
    s32 vol;
    u8 pad[0x14];
} AdxStreamVol;

typedef struct {
    u8 data[0x10C0];
} VoicePt;

typedef struct {
    s8 a;               /* 0x00 */
    s8 b;
    s8 c;
    s8 d;
    u16 type;           /* 0x04 */
    s8 mode;            /* 0x06 */
    u8 unk7;
    f32 pos[3];         /* 0x08 */
    s16 unk14;
    s16 unk16;
    u8 unk18[2];
    s16 unk1A;          /* 0x1A */
    u8 unk1C[2];
    s8 unk1E;
    s8 unk1F;
    u8 unk20[2];
    u16 flags2;         /* 0x22: flags (0x10: File 2 copies it into unk7) */
    u8 unk24[4];
    s32 unk28;          /* 0x28 */
    u8 unk2C[4];
    s32 unk30;          /* 0x30 */
    s8 unk34;
    u8 unk35[0x54 - 0x35];
    s16 unk54;          /* 0x54 */
    s16 unk56;
    s8 unk58;
    u8 unk59[3];
    s32 unk5C[4];       /* 0x5C */
    s32 unk6C;
    u8 unk70[8];
} NpcSet;               /* 0x78 */

/* DRIVE.DAT: packed IOP modules */
typedef struct {
    s32 offset;
    s32 size;
} DriveEntry;

/* sceCdCLOCK: the console's real-time clock, BCD */
typedef struct {
    u8 stat;
    u8 second;
    u8 minute;
    u8 hour;
    u8 pad;
    u8 day;
    u8 month;
    u8 year;
} sceCdCLOCK;

#endif
