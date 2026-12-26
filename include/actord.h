#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > actord.h */
#ifndef ACTORD_H
#define ACTORD_H

#include "common.h"
#include "actor.h"

/* A word of flags that some code reads as separate bytes. */
typedef union FlagWord {
    u32 word;
    u8 byte[4];
} FlagWord;

/* Four rotation halfwords copied as one value. */
typedef struct Rot4 {
    s16 v[4];
} Rot4;

/* One actor's slot (0x60 bytes) in the table at gEnemySets: the integer position is at 0x10. */
typedef struct SnapshotRec {
    u8 unk0[0x10];
    s32 pos[3];
    u8 unk1C[0x60 - 0x1C];
} SnapshotRec;

/* An actor (DrawObjFull) as File 2 lays it out, for the game code between 0x5C0000 and 0x640000: members named by
   offset until what they hold is known. */
typedef struct ActorD {
    union {
        Actor actor;                 /* the members every actor has, as one type */
        struct {
    s8 active; /* 0x000 */
    s8 visible; /* 0x001 */
    u8 type; /* 0x002 */
    u8 kind; /* 0x003 */
    u8 unk4; /* 0x004 */
    u8 pad005[0x6 - 0x5];
    u8 index; /* 0x006 */
    u8 pad007[0x8 - 0x7];
    u8 act[4]; /* 0x008: action, its step and sub-steps */
    s16 timer0; /* 0x00C */
    s16 timer1; /* 0x00E */
    s16 timer2; /* 0x010 */
    s16 timer3; /* 0x012 */
    u8 pad014[0x1C - 0x14];
    void *next; /* 0x01C */
    u8 pad020[0x24 - 0x20];
    void *target; /* 0x024: the player or enemy it goes for */
    u8 pad028[0x2B - 0x28];
    u8 unk2B; /* 0x02B */
    struct ActorD * unk2C; /* 0x02C */
    u8 pad030[0x32 - 0x30];
    u8 noHitTimer; /* 0x032 */
    u8 pad033[0x34 - 0x33];
    void *model; /* 0x034 */
    f32 pos[3]; /* 0x038: position */
    f32 prevPos[3]; /* 0x044: position when the frame began */
    Mat44 unk50; /* 0x050 */
    s16 rot[3]; /* 0x090: rotation */
    s16 unk96; /* 0x096 */
    u8 pad098[0x9A - 0x98];
    s16 unk9A; /* 0x09A */
    u8 pad09C[0xA0 - 0x9C];
    s16 prevRot[4]; /* 0x0A0: rotation when the frame began */
    u8 pad0A8[0xB4 - 0xA8];
    f32 unkB4; /* 0x0B4 */
    u8 pad0B8[0xBC - 0xB8];
    f32 unkBC; /* 0x0BC */
    f32 vel[3]; /* 0x0C0 */
    u8 pad0CC[0xF4 - 0xCC];
    u8 partShown[0x20]; /* 0x0F4 */
    u8 pad114[0x115 - 0x114];
    u8 contactFlags; /* 0x115 */
    u8 pad116[0x11C - 0x116];
    void *unk11C; /* 0x11C */
    u8 pad120[0x138 - 0x120];
    s32 damage; /* 0x138 */
    u8 pad13C[0x13E - 0x13C];
    u8 hitMotion; /* 0x13E */
    u8 hitPending; /* 0x13F */
    u8 hitStrength; /* 0x140 */
    u8 hitKind; /* 0x141 */
    u8 pad142[0x148 - 0x142];
    u8 hitterType; /* 0x148 */
    u8 hitterIndex; /* 0x149 */
    u8 hitterOwnerType; /* 0x14A */
    u8 hitterOwnerIndex; /* 0x14B */
    u8 pad14C[0x14E - 0x14C];
    u16 staggerDamage; /* 0x14E */
    u8 pad150[0x16C - 0x150];
    u8 wallFlags; /* 0x16C */
    u8 pad16D[0x170 - 0x16D];
    f32 floorY; /* 0x170 */
    u8 floorKind; /* 0x174 */
    u8 pad175[0x184 - 0x175];
    f32 waterY; /* 0x184 */
    u8 inWater; /* 0x188 */
    u8 pad189[0x190 - 0x189];
    s32 collMask; /* 0x190 */
    s32 collMask2; /* 0x194 */
    u8 drawn; /* 0x198 */
    u8 pad199[0x1A8 - 0x199];
    s32 shadowDef; /* 0x1A8 */
    u8 pad1AC[0x1E2 - 0x1AC];
    u16 room; /* 0x1E2 */
    f32 unk1E4; /* 0x1E4 */
    u8 pad1E8[0x1F2 - 0x1E8];
    u16 unk1F2; /* 0x1F2: the second motion's id */
    u8 pad1F4[0x200 - 0x1F4];
    f32 unk200[3]; /* 0x200 */
    u8 pad20C[0x212 - 0x20C];
    u16 unk212; /* 0x212: the motion's id */
    u8 pad214[0x4E4 - 0x214];
    s32 unk4E4; /* 0x4E4 */
    s32 unk4E8; /* 0x4E8 */
    f32 unk4EC; /* 0x4EC */
    u8 pad4F0[0x520 - 0x4F0];
    s16 motion; /* 0x520 */
    u8 pad522[0x524 - 0x522];
    f32 unk524; /* 0x524 */
    u8 pad528[0x52C - 0x528];
    f32 unk52C; /* 0x52C */
    f32 probeNormal[3]; /* 0x530 */
    u8 pad53C[0x540 - 0x53C];
    s16 hp; /* 0x540 */
    s16 maxHp; /* 0x542 */
    s16 unk544; /* 0x544 */
    u16 moveFlags; /* 0x546 */
    u8 pad548[0x54B - 0x548];
    u8 motionKind; /* 0x54B */
    u8 pad54C[0x54F - 0x54C];
    u8 unk54F; /* 0x54F */
    u8 pad550[0xAB9 - 0x550];
    u8 doorAction; /* 0xAB9 */
    u8 padABA[0xABB - 0xABA];
    u8 doorModel; /* 0xABB */
    f32 standPos[3]; /* 0xABC */
    s32 standHeading; /* 0xAC8 */
    u8 padACC[0xAD0 - 0xACC];
    u8 doorId; /* 0xAD0 */
    u8 padAD1[0xB35 - 0xAD1];
    u8 unkB35; /* 0xB35 */
    u8 padB36[0xB37 - 0xB36];
    u8 unkB37; /* 0xB37 */
    u8 padB38[0xB4C - 0xB38];
    u8 unkB4C; /* 0xB4C */
    u8 unkB4D; /* 0xB4D */
    u8 padB4E[0xBA8 - 0xB4E];
    s32 unkBA8; /* 0xBA8 */
    u8 padBAC[0xBB0 - 0xBAC];
    u8 set; /* 0xBB0: its row of gEnemySets */
    u8 padBB1[0xBB2 - 0xBB1];
    u8 unkBB2; /* 0xBB2 */
    u8 padBB3[0xBB4 - 0xBB3];
    u8 unkBB4; /* 0xBB4 */
    u8 unkBB5; /* 0xBB5 */
    u8 unkBB6; /* 0xBB6 */
    u8 padBB7[0xBB8 - 0xBB7];
    FlagWord unkBB8; /* 0xBB8: status flags; byte 3 at 0xBBB */
    FlagWord unkBBC; /* 0xBBC: status flags; byte 1 at 0xBBD */
    f32 unkBC0; /* 0xBC0 */
    FlagWord unkBC4; /* 0xBC4: byte 1 at 0xBC5, byte 3 at 0xBC7 */
    u16 unkBC8; /* 0xBC8 */
    u8 padBCA[0xBCC - 0xBCA];
    u8 unkBCC; /* 0xBCC */
    u8 unkBCD; /* 0xBCD */
    u8 unkBCE[4]; /* 0xBCE */
    u8 padBD2[0xBD4 - 0xBD2];
    f32 unkBD4; /* 0xBD4 */
    f32 unkBD8; /* 0xBD8 */
    u8 padBDC[0xBE4 - 0xBDC];
    f32 unkBE4; /* 0xBE4 */
    u8 unkBE8; /* 0xBE8 */
    u8 padBE9[0xBEC - 0xBE9];
    f32 targetDist; /* 0xBEC: how far its target is */
    u8 padBF0[0xBF4 - 0xBF0];
    s16 unkBF4; /* 0xBF4 */
    s16 unkBF6; /* 0xBF6 */
    s16 unkBF8; /* 0xBF8 */
    u8 padBFA[0xBFC - 0xBFA];
    u8 unkBFC; /* 0xBFC */
    u8 unkBFD; /* 0xBFD */
    u8 padBFE[0xC00 - 0xBFE];
    s16 unkC00[2][10]; /* 0xC00 */
    s16 unkC28; /* 0xC28 */
    u8 padC2A[0xC41 - 0xC2A];
    u8 unkC41; /* 0xC41 */
    u8 unkC42; /* 0xC42 */
    u8 unkC43; /* 0xC43 */
    u8 padC44[0xC46 - 0xC44];
    u8 unkC46; /* 0xC46 */
    u8 padC47[0xC48 - 0xC47];
    u8 unkC48; /* 0xC48 */
    u8 padC49[0xC4A - 0xC49];
    u8 unkC4A; /* 0xC4A */
    u8 padC4B[0xC4C - 0xC4B];
    u16 unkC4C; /* 0xC4C */
    s16 unkC4E; /* 0xC4E */
    s16 unkC50; /* 0xC50 */
    u8 padC52[0xC54 - 0xC52];
    u8 unkC54; /* 0xC54 */
    u8 unkC55; /* 0xC55 */
    u8 unkC56; /* 0xC56 */
    u8 padC57[0xC58 - 0xC57];
    f32 unkC58; /* 0xC58 */
    f32 unkC5C; /* 0xC5C */
    f32 unkC60[3]; /* 0xC60 */
    u8 padC6C[0xC8C - 0xC6C];
    u8 unkC8C; /* 0xC8C */
    u8 padC8D[0xC8F - 0xC8D];
    u8 unkC8F; /* 0xC8F */
    u8 padC90[0xC92 - 0xC90];
    u8 unkC92; /* 0xC92 */
    u8 padC93[0xC9E - 0xC93];
    u8 unkC9E; /* 0xC9E */
    u8 unkC9F; /* 0xC9F */
    u8 padCA0[0xCA2 - 0xCA0];
    u8 unkCA2; /* 0xCA2 */
    u8 padCA3[0xCA8 - 0xCA3];
    s32 unkCA8; /* 0xCA8 */
    u8 padCAC[0xCB0 - 0xCAC];
    u32 unkCB0; /* 0xCB0 */
    u8 padCB4[0xCB7 - 0xCB4];
    u8 unkCB7; /* 0xCB7 */
    u16 unkCB8; /* 0xCB8 */
    u8 padCBA[0xCBC - 0xCBA];
    u8 unkCBC; /* 0xCBC */
    u8 unkCBD; /* 0xCBD */
    u8 padCBE[0xCC0 - 0xCBE];
    u8 unkCC0; /* 0xCC0 */
    u8 padCC1[0xCC8 - 0xCC1];
    f32 unkCC8[3]; /* 0xCC8 */
    s16 unkCD4; /* 0xCD4 */
    s16 unkCD6; /* 0xCD6 */
    s16 unkCD8; /* 0xCD8 */
    u8 unkCDA; /* 0xCDA */
    u8 unkCDB; /* 0xCDB */
    u8 unkCDC; /* 0xCDC */
    u8 unkCDD; /* 0xCDD */
    s16 unkCDE; /* 0xCDE */
    s16 unkCE0; /* 0xCE0 */
    u8 unkCE2; /* 0xCE2 */
    u8 unkCE3; /* 0xCE3 */
    u8 unkCE4; /* 0xCE4 */
    u8 unkCE5; /* 0xCE5 */
    u8 unkCE6; /* 0xCE6 */
    u8 unkCE7; /* 0xCE7 */
    u8 padCE8[0xCEA - 0xCE8];
    u8 unkCEA; /* 0xCEA */
    u8 padCEB[0xCF0 - 0xCEB];
    u32 unkCF0; /* 0xCF0 */
    u8 padCF4[0xCFF - 0xCF4];
    u8 unkCFF; /* 0xCFF */
    u8 unkD00; /* 0xD00 */
    u8 padD01[0xD0A - 0xD01];
    u8 unkD0A; /* 0xD0A */
    u8 padD0B[0xD14 - 0xD0B];
    u8 unkD14; /* 0xD14 */
    u8 padD15[0xD18 - 0xD15];
    f32 unkD18[3]; /* 0xD18 */
    u8 unkD24; /* 0xD24 */
    u8 unkD25; /* 0xD25 */
    u8 padD26[0xD2C - 0xD26];
    s16 unkD2C; /* 0xD2C */
    u8 padD2E[0xD30 - 0xD2E];
    f32 unkD30[2]; /* 0xD30 */
    u8 padD38[0xD39 - 0xD38];
    u8 unkD39; /* 0xD39 */
    u8 padD3A[0xD3D - 0xD3A];
    u8 unkD3D; /* 0xD3D */
    s16 unkD3E; /* 0xD3E */
    u8 unkD40; /* 0xD40 */
    u8 padD41[0xD44 - 0xD41];
    s16 unkD44; /* 0xD44 */
    u8 padD46[0xD4C - 0xD46];
    s16 unkD4C; /* 0xD4C */
    u8 padD4E[0xD4F - 0xD4E];
    u8 unkD4F; /* 0xD4F */
    u8 padD50[0xD51 - 0xD50];
    s8 unkD51; /* 0xD51 */
    s16 unkD52; /* 0xD52 */
    s16 unkD54; /* 0xD54 */
    s16 unkD56; /* 0xD56 */
    u8 padD58[0xD60 - 0xD58];
    f32 unkD60; /* 0xD60 */
    u8 padD64[0xD66 - 0xD64];
    s16 unkD66; /* 0xD66 */
    u8 padD68[0xD6B - 0xD68];
    u8 unkD6B; /* 0xD6B */
    u8 padD6C[0xD6D - 0xD6C];
    u8 unkD6D; /* 0xD6D */
    u8 padD6E[0xD78 - 0xD6E];
    s16 unkD78; /* 0xD78 */
    u8 padD7A[0xD86 - 0xD7A];
    s8 unkD86; /* 0xD86 */
    u8 padD87[0xD96 - 0xD87];
    u16 unkD96; /* 0xD96 */
    u8 padD98[0xDA6 - 0xD98];
    u8 unkDA6; /* 0xDA6 */
    u8 unkDA7; /* 0xDA7 */
    u8 padDA8[0xDAB - 0xDA8];
    u8 unkDAB; /* 0xDAB */
    u8 padDAC[0xDD2 - 0xDAC];
    s16 unkDD2; /* 0xDD2 */
    u8 padDD4[0xDD7 - 0xDD4];
    s8 unkDD7; /* 0xDD7 */
    u8 padDD8[0xF88 - 0xDD8];
    u32 unkF88; /* 0xF88 */
    u8 padF8C[0xF90 - 0xF8C];
    u32 unkF90; /* 0xF90 */
    u8 padF94[0xFB6 - 0xF94];
    s16 unkFB6; /* 0xFB6 */
    s16 unkFB8; /* 0xFB8 */
    u8 unkFBA; /* 0xFBA */
    u8 unkFBB; /* 0xFBB */
    u8 padFBC[0xFCA - 0xFBC];
    u8 unkFCA; /* 0xFCA */
    u8 padFCB[0xFD1 - 0xFCB];
    u8 unkFD1; /* 0xFD1 */
    u8 padFD2[0xFD3 - 0xFD2];
    u8 unkFD3; /* 0xFD3 */
    u8 unkFD4; /* 0xFD4 */
    u8 padFD5[0xFE8 - 0xFD5];
    u8 unkFE8; /* 0xFE8 */
    u8 padFE9[0xFEE - 0xFE9];
    u8 unkFEE; /* 0xFEE */
    u8 padFEF[0x1050 - 0xFEF];
    s32 unk1050; /* 0x1050 */
    u8 pad1054[0x10C4 - 0x1054];
    s32 unk10C4; /* 0x10C4 */
    s32 unk10C8; /* 0x10C8 */
    u8 pad10CC[0x10D0 - 0x10CC];
    u8 unk10D0; /* 0x10D0 */
    u8 pad10D1[0x1100 - 0x10D1];
        };
    };
} ActorD; /* 0x1100 bytes */

/* File 2's own version of the first-active-player search (File 1: find_first_active_player_index_from_...). */

#endif

#else
#ifdef UPSTREAM_F2_PORT
#include "actor.h"
#ifndef ACTORD_H
#define ACTORD_H

#include "common.h"
#include "ver.h"

/* A word of flags that some code reads as separate bytes. */
typedef union FlagWord {
    u32 word;
    u8 byte[4];
} FlagWord;

/* Four rotation halfwords copied as one value. */
typedef struct Rot4 {
    s16 v[4];
} Rot4;

/* One actor's slot (0x60 bytes) in the table at gEnemySets: the integer position is at 0x10. */
typedef struct SnapshotRec {
    u8 unk0[0x10];
    s32 pos[3];
    u8 unk1C[0x60 - 0x1C];
} SnapshotRec;

/* An actor (DrawObjFull) as File 2 lays it out, for the game code between 0x5C0000 and 0x640000: members named by offset until their meaning is known. */
typedef struct ActorD {
    union {
        Actor actor;
        struct {
    s8 active; /* 0x000 */
    s8 visible; /* 0x001 */
    u8 type; /* 0x002 */
    u8 kind; /* 0x003 */
    u8 unk4; /* 0x004 */
    u8 pad005[0x6 - 0x5];
    u8 index; /* 0x006 */
    u8 pad007[0x8 - 0x7];
    u8 act[4]; /* 0x008: action, its step and sub-steps */
    s16 timer0; /* 0x00C */
    s16 timer1; /* 0x00E */
    s16 timer2; /* 0x010 */
    s16 timer3; /* 0x012 */
    u8 pad014[0x1C - 0x14];
    void *next; /* 0x01C */
    u8 pad020[0x24 - 0x20];
    void *target; /* 0x024: the player or enemy it goes for */
    u8 pad028[0x2B - 0x28];
    u8 unk2B; /* 0x02B */
    struct ActorD * unk2C; /* 0x02C */
    u8 pad030[0x32 - 0x30];
    u8 noHitTimer; /* 0x032 */
    u8 pad033[0x34 - 0x33];
    void *model; /* 0x034 */
    f32 pos[3]; /* 0x038: position */
    f32 prevPos[3]; /* 0x044: position when the frame began */
    Mat44 unk50; /* 0x050 */
    s16 rot[3]; /* 0x090: rotation */
    s16 unk96; /* 0x096 */
    u8 pad098[0x9A - 0x98];
    s16 unk9A; /* 0x09A */
    u8 pad09C[0xA0 - 0x9C];
    s16 prevRot[4]; /* 0x0A0: rotation when the frame began */
    u8 pad0A8[0xB4 - 0xA8];
    f32 unkB4; /* 0x0B4 */
    u8 pad0B8[0xBC - 0xB8];
    f32 unkBC; /* 0x0BC */
    f32 vel[3]; /* 0x0C0 */
    u8 pad0CC[0xF4 - 0xCC];
    u8 partShown[0x20]; /* 0x0F4 */
    u8 pad114[0x115 - 0x114];
    u8 contactFlags; /* 0x115 */
    u8 pad116[0x11C - 0x116];
    void *unk11C; /* 0x11C */
    u8 pad120[0x138 - 0x120];
    s32 damage; /* 0x138 */
    u8 pad13C[0x13E - 0x13C];
    u8 hitMotion; /* 0x13E */
    u8 hitPending; /* 0x13F */
    u8 hitStrength; /* 0x140 */
    u8 hitKind; /* 0x141 */
    u8 pad142[0x148 - 0x142];
    u8 hitterType; /* 0x148 */
    u8 hitterIndex; /* 0x149 */
    u8 hitterOwnerType; /* 0x14A */
    u8 hitterOwnerIndex; /* 0x14B */
    u8 pad14C[0x14E - 0x14C];
    u16 staggerDamage; /* 0x14E */
    u8 pad150[0x16C - 0x150];
    u8 wallFlags; /* 0x16C */
    u8 pad16D[0x170 - 0x16D];
    f32 floorY; /* 0x170 */
    u8 floorKind; /* 0x174 */
    u8 pad175[0x184 - 0x175];
    f32 waterY; /* 0x184 */
    u8 inWater; /* 0x188 */
    u8 pad189[0x190 - 0x189];
    s32 collMask; /* 0x190 */
    s32 collMask2; /* 0x194 */
    u8 drawn; /* 0x198 */
    u8 pad199[0x1A8 - 0x199];
    s32 shadowDef; /* 0x1A8 */
    u8 pad1AC[0x1E2 - 0x1AC];
    u16 room; /* 0x1E2 */
    f32 unk1E4; /* 0x1E4 */
    u8 pad1E8[0x1F2 - 0x1E8];
    u16 unk1F2; /* 0x1F2: the second motion's id */
    u8 pad1F4[0x200 - 0x1F4];
    f32 unk200[3]; /* 0x200 */
    u8 pad20C[0x212 - 0x20C];
    u16 unk212; /* 0x212: the motion's id */
    u8 pad214[0x4E4 - 0x214];
    s32 unk4E4; /* 0x4E4 */
    s32 unk4E8; /* 0x4E8 */
    f32 unk4EC; /* 0x4EC */
    u8 pad4F0[0x520 - 0x4F0];
    s16 motion; /* 0x520 */
    u8 pad522[0x524 - 0x522];
    f32 unk524; /* 0x524 */
    u8 pad528[0x52C - 0x528];
    f32 unk52C; /* 0x52C */
    f32 probeNormal[3]; /* 0x530 */
    u8 pad53C[0x540 - 0x53C];
    s16 hp; /* 0x540 */
    s16 maxHp; /* 0x542 */
    s16 unk544; /* 0x544 */
    u16 moveFlags; /* 0x546 */
    u8 pad548[0x54B - 0x548];
    u8 motionKind; /* 0x54B */
    u8 pad54C[0x54F - 0x54C];
    u8 unk54F; /* 0x54F */
    u8 pad550[0xAB9 - 0x550];
    u8 doorAction; /* 0xAB9 */
    u8 padABA[0xABB - 0xABA];
    u8 doorModel; /* 0xABB */
    f32 standPos[3]; /* 0xABC */
    s32 standHeading; /* 0xAC8 */
    u8 padACC[0xAD0 - 0xACC];
    u8 doorId; /* 0xAD0 */
    u8 padAD1[VER(0xB35, 0xB35) - VER(0xAD1, 0xAD1)];
    u8 unkB35; /* 0xB35 */
    u8 padB36[0xB37 - 0xB36];
    u8 unkB37; /* 0xB37 */
    u8 padB38[0xB4C - 0xB38];
    u8 unkB4C; /* 0xB4C */
    u8 unkB4D; /* 0xB4D */
    u8 padB4E[0xBA8 - 0xB4E];
    s32 unkBA8; /* 0xBA8 */
    u8 padBAC[0xBB0 - 0xBAC];
    u8 unkBB0; /* 0xBB0 */
    u8 padBB1[0xBB2 - 0xBB1];
    u8 unkBB2; /* 0xBB2 */
    u8 padBB3[0xBB4 - 0xBB3];
    u8 unkBB4; /* 0xBB4 */
    u8 unkBB5; /* 0xBB5 */
    u8 unkBB6; /* 0xBB6 */
    u8 padBB7[0xBB8 - 0xBB7];
    FlagWord unkBB8; /* 0xBB8: status flags; byte 3 at 0xBBB */
    FlagWord unkBBC; /* 0xBBC: status flags; byte 1 at 0xBBD */
    f32 unkBC0; /* 0xBC0 */
    FlagWord unkBC4; /* 0xBC4: byte 1 at 0xBC5, byte 3 at 0xBC7 */
    u16 unkBC8; /* 0xBC8 */
    u8 padBCA[0xBCC - 0xBCA];
    u8 unkBCC; /* 0xBCC */
    u8 unkBCD; /* 0xBCD */
    u8 unkBCE[4]; /* 0xBCE */
    u8 padBD2[0xBD4 - 0xBD2];
    f32 unkBD4; /* 0xBD4 */
    f32 unkBD8; /* 0xBD8 */
    u8 padBDC[0xBE4 - 0xBDC];
    f32 unkBE4; /* 0xBE4 */
    u8 unkBE8; /* 0xBE8 */
    u8 padBE9[0xBEC - 0xBE9];
    union { f32 unkBEC; f32 targetDist; }; /* 0xBEC */
    u8 padBF0[0xBF4 - 0xBF0];
    s16 unkBF4; /* 0xBF4 */
    s16 unkBF6; /* 0xBF6 */
    s16 unkBF8; /* 0xBF8 */
    u8 padBFA[0xBFC - 0xBFA];
    u8 unkBFC; /* 0xBFC */
    u8 unkBFD; /* 0xBFD */
    u8 padBFE[0xC00 - 0xBFE];
    s16 unkC00[2][10]; /* 0xC00 */
    s16 unkC28; /* 0xC28 */
    u8 padC2A[0xC41 - 0xC2A];
    u8 unkC41; /* 0xC41 */
    u8 unkC42; /* 0xC42 */
    u8 unkC43; /* 0xC43 */
    u8 padC44[0xC46 - 0xC44];
    u8 unkC46; /* 0xC46 */
    u8 padC47[0xC48 - 0xC47];
    u8 unkC48; /* 0xC48 */
    u8 padC49[0xC4A - 0xC49];
    u8 unkC4A; /* 0xC4A */
    u8 padC4B[0xC4C - 0xC4B];
    u16 unkC4C; /* 0xC4C */
    s16 unkC4E; /* 0xC4E */
    s16 unkC50; /* 0xC50 */
    u8 padC52[0xC54 - 0xC52];
    u8 unkC54; /* 0xC54 */
    u8 unkC55; /* 0xC55 */
    u8 unkC56; /* 0xC56 */
    u8 padC57[0xC58 - 0xC57];
    f32 unkC58; /* 0xC58 */
    f32 unkC5C; /* 0xC5C */
    f32 unkC60[3]; /* 0xC60 */
    u8 padC6C[0xC8C - 0xC6C];
    u8 unkC8C; /* 0xC8C */
    u8 padC8D[0xC8F - 0xC8D];
    u8 unkC8F; /* 0xC8F */
    u8 padC90[0xC92 - 0xC90];
    u8 unkC92; /* 0xC92 */
    u8 padC93[0xC9E - 0xC93];
    u8 unkC9E; /* 0xC9E */
    u8 unkC9F; /* 0xC9F */
    u8 padCA0[0xCA2 - 0xCA0];
    u8 unkCA2; /* 0xCA2 */
    u8 padCA3[0xCA8 - 0xCA3];
    s32 unkCA8; /* 0xCA8 */
    u8 padCAC[0xCB0 - 0xCAC];
    u32 unkCB0; /* 0xCB0 */
    u8 padCB4[0xCB7 - 0xCB4];
    u8 unkCB7; /* 0xCB7 */
    u16 unkCB8; /* 0xCB8 */
    u8 padCBA[0xCBC - 0xCBA];
    u8 unkCBC; /* 0xCBC */
    u8 unkCBD; /* 0xCBD */
    u8 padCBE[0xCC0 - 0xCBE];
    u8 unkCC0; /* 0xCC0 */
    u8 padCC1[0xCC8 - 0xCC1];
    f32 unkCC8[3]; /* 0xCC8 */
    s16 unkCD4; /* 0xCD4 */
    s16 unkCD6; /* 0xCD6 */
    s16 unkCD8; /* 0xCD8 */
    u8 unkCDA; /* 0xCDA */
    u8 unkCDB; /* 0xCDB */
    u8 unkCDC; /* 0xCDC */
    u8 unkCDD; /* 0xCDD */
    s16 unkCDE; /* 0xCDE */
    s16 unkCE0; /* 0xCE0 */
    u8 unkCE2; /* 0xCE2 */
    u8 unkCE3; /* 0xCE3 */
    u8 unkCE4; /* 0xCE4 */
    u8 unkCE5; /* 0xCE5 */
    u8 unkCE6; /* 0xCE6 */
    u8 unkCE7; /* 0xCE7 */
    u8 padCE8[0xCEA - 0xCE8];
    u8 unkCEA; /* 0xCEA */
    u8 padCEB[0xCF0 - 0xCEB];
    u32 unkCF0; /* 0xCF0 */
    u8 padCF4[0xCFF - 0xCF4];
    u8 unkCFF; /* 0xCFF */
    u8 unkD00; /* 0xD00 */
    u8 padD01[0xD0A - 0xD01];
    u8 unkD0A; /* 0xD0A */
    u8 padD0B[0xD14 - 0xD0B];
    u8 unkD14; /* 0xD14 */
    u8 padD15[0xD18 - 0xD15];
    f32 unkD18[3]; /* 0xD18 */
    u8 unkD24; /* 0xD24 */
    u8 unkD25; /* 0xD25 */
    u8 padD26[0xD2C - 0xD26];
    s16 unkD2C; /* 0xD2C */
    u8 padD2E[0xD30 - 0xD2E];
    f32 unkD30[2]; /* 0xD30 */
    u8 padD38[0xD39 - 0xD38];
    u8 unkD39; /* 0xD39 */
    u8 padD3A[0xD3D - 0xD3A];
    u8 unkD3D; /* 0xD3D */
    s16 unkD3E; /* 0xD3E */
    u8 unkD40; /* 0xD40 */
    u8 padD41[0xD44 - 0xD41];
    s16 unkD44; /* 0xD44 */
    u8 padD46[0xD4C - 0xD46];
    s16 unkD4C; /* 0xD4C */
    u8 padD4E[0xD4F - 0xD4E];
    u8 unkD4F; /* 0xD4F */
    u8 padD50[0xD51 - 0xD50];
    s8 unkD51; /* 0xD51 */
    s16 unkD52; /* 0xD52 */
    s16 unkD54; /* 0xD54 */
    s16 unkD56; /* 0xD56 */
    u8 padD58[0xD60 - 0xD58];
    f32 unkD60; /* 0xD60 */
    u8 padD64[0xD66 - 0xD64];
    s16 unkD66; /* 0xD66 */
    u8 padD68[0xD6B - 0xD68];
    u8 unkD6B; /* 0xD6B */
    u8 padD6C[0xD6D - 0xD6C];
    u8 unkD6D; /* 0xD6D */
    u8 padD6E[0xD78 - 0xD6E];
    s16 unkD78; /* 0xD78 */
    u8 padD7A[0xD86 - 0xD7A];
    s8 unkD86; /* 0xD86 */
    u8 padD87[0xD96 - 0xD87];
    u16 unkD96; /* 0xD96 */
    u8 padD98[0xDA6 - 0xD98];
    u8 unkDA6; /* 0xDA6 */
    u8 unkDA7; /* 0xDA7 */
    u8 padDA8[0xDAB - 0xDA8];
    u8 unkDAB; /* 0xDAB */
    u8 padDAC[0xDD2 - 0xDAC];
    s16 unkDD2; /* 0xDD2 */
    u8 padDD4[0xDD7 - 0xDD4];
    s8 unkDD7; /* 0xDD7 */
    u8 padDD8[0xF88 - 0xDD8];
    u32 unkF88; /* 0xF88 */
    u8 padF8C[0xF90 - 0xF8C];
    u32 unkF90; /* 0xF90 */
    u8 padF94[0xFB6 - 0xF94];
    s16 unkFB6; /* 0xFB6 */
    s16 unkFB8; /* 0xFB8 */
    u8 unkFBA; /* 0xFBA */
    u8 unkFBB; /* 0xFBB */
    u8 padFBC[0xFCA - 0xFBC];
    u8 unkFCA; /* 0xFCA */
    u8 padFCB[0xFD1 - 0xFCB];
    u8 unkFD1; /* 0xFD1 */
    u8 padFD2[0xFD3 - 0xFD2];
    u8 unkFD3; /* 0xFD3 */
    u8 unkFD4; /* 0xFD4 */
    u8 padFD5[0xFE8 - 0xFD5];
    u8 unkFE8; /* 0xFE8 */
    u8 padFE9[0xFEE - 0xFE9];
    u8 unkFEE; /* 0xFEE */
    u8 padFEF[0x1050 - 0xFEF];
    s32 unk1050; /* 0x1050 */
    u8 pad1054[0x10C4 - 0x1054];
    s32 unk10C4; /* 0x10C4 */
    s32 unk10C8; /* 0x10C8 */
    u8 pad10CC[0x10D0 - 0x10CC];
    u8 unk10D0; /* 0x10D0 */
    u8 pad10D1[0x1100 - 0x10D1];
        };
    };
} ActorD; /* 0x1100 bytes */

/* File 2's own version of the first-active-player search (File 1: find_first_active_player_index_from_...). */

#endif

#else
#ifndef ACTORD_H
#define ACTORD_H

#include "common.h"
#include "ver.h"

/* A word of flags that some code reads as separate bytes. */
typedef union FlagWord {
    u32 word;
    u8 byte[4];
} FlagWord;

/* Four rotation halfwords copied as one value. */
typedef struct Rot4 {
    s16 v[4];
} Rot4;

/* One actor's slot (0x60 bytes) in the table at gEnemySets: the integer position is at 0x10. */
typedef struct SnapshotRec {
    u8 unk0[0x10];
    s32 pos[3];
    u8 unk1C[0x60 - 0x1C];
} SnapshotRec;

/* An actor (DrawObjFull) as File 2 lays it out, for the game code between 0x5C0000 and 0x640000: members named by offset until their meaning is known. */
typedef struct ActorD {
    s8 active; /* 0x000 */
    s8 visible; /* 0x001 */
    u8 type; /* 0x002 */
    u8 kind; /* 0x003 */
    u8 unk4; /* 0x004 */
    u8 pad005[0x6 - 0x5];
    u8 index; /* 0x006 */
    u8 pad007[0x8 - 0x7];
    u8 act[4]; /* 0x008: action, its step and sub-steps */
    s16 timer0; /* 0x00C */
    s16 timer1; /* 0x00E */
    s16 timer2; /* 0x010 */
    s16 timer3; /* 0x012 */
    u8 pad014[0x1C - 0x14];
    void *next; /* 0x01C */
    u8 pad020[0x24 - 0x20];
    void *target; /* 0x024: the player or enemy it goes for */
    u8 pad028[0x2B - 0x28];
    u8 unk2B; /* 0x02B */
    struct ActorD * unk2C; /* 0x02C */
    u8 pad030[0x32 - 0x30];
    u8 noHitTimer; /* 0x032 */
    u8 pad033[0x34 - 0x33];
    void *model; /* 0x034 */
    f32 pos[3]; /* 0x038: position */
    f32 prevPos[3]; /* 0x044: position when the frame began */
    Mat44 unk50; /* 0x050 */
    s16 rot[3]; /* 0x090: rotation */
    s16 unk96; /* 0x096 */
    u8 pad098[0x9A - 0x98];
    s16 unk9A; /* 0x09A */
    u8 pad09C[0xA0 - 0x9C];
    s16 prevRot[4]; /* 0x0A0: rotation when the frame began */
    u8 pad0A8[0xB4 - 0xA8];
    f32 unkB4; /* 0x0B4 */
    u8 pad0B8[0xBC - 0xB8];
    f32 unkBC; /* 0x0BC */
    f32 vel[3]; /* 0x0C0 */
    u8 pad0CC[0xF4 - 0xCC];
    u8 partShown[0x20]; /* 0x0F4 */
    u8 pad114[0x115 - 0x114];
    u8 contactFlags; /* 0x115 */
    u8 pad116[0x11C - 0x116];
    void *unk11C; /* 0x11C */
    u8 pad120[0x138 - 0x120];
    s32 damage; /* 0x138 */
    u8 pad13C[0x13E - 0x13C];
    u8 hitMotion; /* 0x13E */
    u8 hitPending; /* 0x13F */
    u8 hitStrength; /* 0x140 */
    u8 hitKind; /* 0x141 */
    u8 pad142[0x148 - 0x142];
    u8 hitterType; /* 0x148 */
    u8 hitterIndex; /* 0x149 */
    u8 hitterOwnerType; /* 0x14A */
    u8 hitterOwnerIndex; /* 0x14B */
    u8 pad14C[0x14E - 0x14C];
    u16 staggerDamage; /* 0x14E */
    u8 pad150[0x16C - 0x150];
    u8 wallFlags; /* 0x16C */
    u8 pad16D[0x170 - 0x16D];
    f32 floorY; /* 0x170 */
    u8 floorKind; /* 0x174 */
    u8 pad175[0x184 - 0x175];
    f32 waterY; /* 0x184 */
    u8 inWater; /* 0x188 */
    u8 pad189[0x190 - 0x189];
    s32 collMask; /* 0x190 */
    s32 collMask2; /* 0x194 */
    u8 drawn; /* 0x198 */
    u8 pad199[0x1A8 - 0x199];
    s32 shadowDef; /* 0x1A8 */
    u8 pad1AC[0x1E2 - 0x1AC];
    u16 room; /* 0x1E2 */
    f32 unk1E4; /* 0x1E4 */
    u8 pad1E8[0x1F2 - 0x1E8];
    u16 unk1F2; /* 0x1F2: the second motion's id */
    u8 pad1F4[0x200 - 0x1F4];
    f32 unk200[3]; /* 0x200 */
    u8 pad20C[0x212 - 0x20C];
    u16 unk212; /* 0x212: the motion's id */
    u8 pad214[0x4E4 - 0x214];
    s32 unk4E4; /* 0x4E4 */
    s32 unk4E8; /* 0x4E8 */
    f32 unk4EC; /* 0x4EC */
    u8 pad4F0[0x520 - 0x4F0];
    s16 motion; /* 0x520 */
    u8 pad522[0x524 - 0x522];
    f32 unk524; /* 0x524 */
    u8 pad528[0x52C - 0x528];
    f32 unk52C; /* 0x52C */
    f32 probeNormal[3]; /* 0x530 */
    u8 pad53C[0x540 - 0x53C];
    s16 hp; /* 0x540 */
    s16 maxHp; /* 0x542 */
    s16 unk544; /* 0x544 */
    u16 moveFlags; /* 0x546 */
    u8 pad548[0x54B - 0x548];
    u8 motionKind; /* 0x54B */
    u8 pad54C[0x54F - 0x54C];
    u8 unk54F; /* 0x54F */
    u8 pad550[0xAB9 - 0x550];
    u8 doorAction; /* 0xAB9 */
    u8 padABA[0xABB - 0xABA];
    u8 doorModel; /* 0xABB */
    f32 standPos[3]; /* 0xABC */
    s32 standHeading; /* 0xAC8 */
    u8 padACC[0xAD0 - 0xACC];
    u8 doorId; /* 0xAD0 */
    u8 padAD1[VER(0xB35, 0xB35) - VER(0xAD1, 0xAD1)];
    u8 unkB35; /* 0xB35 */
    u8 padB36[0xB37 - 0xB36];
    u8 unkB37; /* 0xB37 */
    u8 padB38[0xB4C - 0xB38];
    u8 unkB4C; /* 0xB4C */
    u8 unkB4D; /* 0xB4D */
    u8 padB4E[0xBA8 - 0xB4E];
    s32 unkBA8; /* 0xBA8 */
    u8 padBAC[0xBB0 - 0xBAC];
    u8 unkBB0; /* 0xBB0 */
    u8 padBB1[0xBB2 - 0xBB1];
    u8 unkBB2; /* 0xBB2 */
    u8 padBB3[0xBB4 - 0xBB3];
    u8 unkBB4; /* 0xBB4 */
    u8 unkBB5; /* 0xBB5 */
    u8 unkBB6; /* 0xBB6 */
    u8 padBB7[0xBB8 - 0xBB7];
    FlagWord unkBB8; /* 0xBB8: status flags; byte 3 at 0xBBB */
    FlagWord unkBBC; /* 0xBBC: status flags; byte 1 at 0xBBD */
    f32 unkBC0; /* 0xBC0 */
    FlagWord unkBC4; /* 0xBC4: byte 1 at 0xBC5, byte 3 at 0xBC7 */
    u16 unkBC8; /* 0xBC8 */
    u8 padBCA[0xBCC - 0xBCA];
    u8 unkBCC; /* 0xBCC */
    u8 unkBCD; /* 0xBCD */
    u8 unkBCE[4]; /* 0xBCE */
    u8 padBD2[0xBD4 - 0xBD2];
    f32 unkBD4; /* 0xBD4 */
    f32 unkBD8; /* 0xBD8 */
    u8 padBDC[0xBE4 - 0xBDC];
    f32 unkBE4; /* 0xBE4 */
    u8 unkBE8; /* 0xBE8 */
    u8 padBE9[0xBEC - 0xBE9];
    f32 unkBEC; /* 0xBEC */
    u8 padBF0[0xBF4 - 0xBF0];
    s16 unkBF4; /* 0xBF4 */
    s16 unkBF6; /* 0xBF6 */
    s16 unkBF8; /* 0xBF8 */
    u8 padBFA[0xBFC - 0xBFA];
    u8 unkBFC; /* 0xBFC */
    u8 unkBFD; /* 0xBFD */
    u8 padBFE[0xC00 - 0xBFE];
    s16 unkC00[2][10]; /* 0xC00 */
    s16 unkC28; /* 0xC28 */
    u8 padC2A[0xC41 - 0xC2A];
    u8 unkC41; /* 0xC41 */
    u8 unkC42; /* 0xC42 */
    u8 unkC43; /* 0xC43 */
    u8 padC44[0xC46 - 0xC44];
    u8 unkC46; /* 0xC46 */
    u8 padC47[0xC48 - 0xC47];
    u8 unkC48; /* 0xC48 */
    u8 padC49[0xC4A - 0xC49];
    u8 unkC4A; /* 0xC4A */
    u8 padC4B[0xC4C - 0xC4B];
    u16 unkC4C; /* 0xC4C */
    s16 unkC4E; /* 0xC4E */
    s16 unkC50; /* 0xC50 */
    u8 padC52[0xC54 - 0xC52];
    u8 unkC54; /* 0xC54 */
    u8 unkC55; /* 0xC55 */
    u8 unkC56; /* 0xC56 */
    u8 padC57[0xC58 - 0xC57];
    f32 unkC58; /* 0xC58 */
    f32 unkC5C; /* 0xC5C */
    f32 unkC60[3]; /* 0xC60 */
    u8 padC6C[0xC8C - 0xC6C];
    u8 unkC8C; /* 0xC8C */
    u8 padC8D[0xC8F - 0xC8D];
    u8 unkC8F; /* 0xC8F */
    u8 padC90[0xC92 - 0xC90];
    u8 unkC92; /* 0xC92 */
    u8 padC93[0xC9E - 0xC93];
    u8 unkC9E; /* 0xC9E */
    u8 unkC9F; /* 0xC9F */
    u8 padCA0[0xCA2 - 0xCA0];
    u8 unkCA2; /* 0xCA2 */
    u8 padCA3[0xCA8 - 0xCA3];
    s32 unkCA8; /* 0xCA8 */
    u8 padCAC[0xCB0 - 0xCAC];
    u32 unkCB0; /* 0xCB0 */
    u8 padCB4[0xCB7 - 0xCB4];
    u8 unkCB7; /* 0xCB7 */
    u16 unkCB8; /* 0xCB8 */
    u8 padCBA[0xCBC - 0xCBA];
    u8 unkCBC; /* 0xCBC */
    u8 unkCBD; /* 0xCBD */
    u8 padCBE[0xCC0 - 0xCBE];
    u8 unkCC0; /* 0xCC0 */
    u8 padCC1[0xCC8 - 0xCC1];
    f32 unkCC8[3]; /* 0xCC8 */
    s16 unkCD4; /* 0xCD4 */
    s16 unkCD6; /* 0xCD6 */
    s16 unkCD8; /* 0xCD8 */
    u8 unkCDA; /* 0xCDA */
    u8 unkCDB; /* 0xCDB */
    u8 unkCDC; /* 0xCDC */
    u8 unkCDD; /* 0xCDD */
    s16 unkCDE; /* 0xCDE */
    s16 unkCE0; /* 0xCE0 */
    u8 unkCE2; /* 0xCE2 */
    u8 unkCE3; /* 0xCE3 */
    u8 unkCE4; /* 0xCE4 */
    u8 unkCE5; /* 0xCE5 */
    u8 unkCE6; /* 0xCE6 */
    u8 unkCE7; /* 0xCE7 */
    u8 padCE8[0xCEA - 0xCE8];
    u8 unkCEA; /* 0xCEA */
    u8 padCEB[0xCF0 - 0xCEB];
    u32 unkCF0; /* 0xCF0 */
    u8 padCF4[0xCFF - 0xCF4];
    u8 unkCFF; /* 0xCFF */
    u8 unkD00; /* 0xD00 */
    u8 padD01[0xD0A - 0xD01];
    u8 unkD0A; /* 0xD0A */
    u8 padD0B[0xD14 - 0xD0B];
    u8 unkD14; /* 0xD14 */
    u8 padD15[0xD18 - 0xD15];
    f32 unkD18[3]; /* 0xD18 */
    u8 unkD24; /* 0xD24 */
    u8 unkD25; /* 0xD25 */
    u8 padD26[0xD2C - 0xD26];
    s16 unkD2C; /* 0xD2C */
    u8 padD2E[0xD30 - 0xD2E];
    f32 unkD30[2]; /* 0xD30 */
    u8 padD38[0xD39 - 0xD38];
    u8 unkD39; /* 0xD39 */
    u8 padD3A[0xD3D - 0xD3A];
    u8 unkD3D; /* 0xD3D */
    s16 unkD3E; /* 0xD3E */
    u8 unkD40; /* 0xD40 */
    u8 padD41[0xD44 - 0xD41];
    s16 unkD44; /* 0xD44 */
    u8 padD46[0xD4C - 0xD46];
    s16 unkD4C; /* 0xD4C */
    u8 padD4E[0xD4F - 0xD4E];
    u8 unkD4F; /* 0xD4F */
    u8 padD50[0xD51 - 0xD50];
    s8 unkD51; /* 0xD51 */
    s16 unkD52; /* 0xD52 */
    s16 unkD54; /* 0xD54 */
    s16 unkD56; /* 0xD56 */
    u8 padD58[0xD60 - 0xD58];
    f32 unkD60; /* 0xD60 */
    u8 padD64[0xD66 - 0xD64];
    s16 unkD66; /* 0xD66 */
    u8 padD68[0xD6B - 0xD68];
    u8 unkD6B; /* 0xD6B */
    u8 padD6C[0xD6D - 0xD6C];
    u8 unkD6D; /* 0xD6D */
    u8 padD6E[0xD78 - 0xD6E];
    s16 unkD78; /* 0xD78 */
    u8 padD7A[0xD86 - 0xD7A];
    s8 unkD86; /* 0xD86 */
    u8 padD87[0xD96 - 0xD87];
    u16 unkD96; /* 0xD96 */
    u8 padD98[0xDA6 - 0xD98];
    u8 unkDA6; /* 0xDA6 */
    u8 unkDA7; /* 0xDA7 */
    u8 padDA8[0xDAB - 0xDA8];
    u8 unkDAB; /* 0xDAB */
    u8 padDAC[0xDD2 - 0xDAC];
    s16 unkDD2; /* 0xDD2 */
    u8 padDD4[0xDD7 - 0xDD4];
    s8 unkDD7; /* 0xDD7 */
    u8 padDD8[0xF88 - 0xDD8];
    u32 unkF88; /* 0xF88 */
    u8 padF8C[0xF90 - 0xF8C];
    u32 unkF90; /* 0xF90 */
    u8 padF94[0xFB6 - 0xF94];
    s16 unkFB6; /* 0xFB6 */
    s16 unkFB8; /* 0xFB8 */
    u8 unkFBA; /* 0xFBA */
    u8 unkFBB; /* 0xFBB */
    u8 padFBC[0xFCA - 0xFBC];
    u8 unkFCA; /* 0xFCA */
    u8 padFCB[0xFD1 - 0xFCB];
    u8 unkFD1; /* 0xFD1 */
    u8 padFD2[0xFD3 - 0xFD2];
    u8 unkFD3; /* 0xFD3 */
    u8 unkFD4; /* 0xFD4 */
    u8 padFD5[0xFE8 - 0xFD5];
    u8 unkFE8; /* 0xFE8 */
    u8 padFE9[0xFEE - 0xFE9];
    u8 unkFEE; /* 0xFEE */
    u8 padFEF[0x1050 - 0xFEF];
    s32 unk1050; /* 0x1050 */
    u8 pad1054[0x10C4 - 0x1054];
    s32 unk10C4; /* 0x10C4 */
    s32 unk10C8; /* 0x10C8 */
    u8 pad10CC[0x10D0 - 0x10CC];
    u8 unk10D0; /* 0x10D0 */
    u8 pad10D1[0x1100 - 0x10D1];
} ActorD; /* 0x1100 bytes */

/* File 2's own version of the first-active-player search (File 1: find_first_active_player_index_from_...). */

#endif

#endif

#endif
