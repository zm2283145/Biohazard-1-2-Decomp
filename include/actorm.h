#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > actorm.h */
#ifndef ACTORM_H
#define ACTORM_H

#include "common.h"

/* An actor as File 2 lays it out, for the behaviour drafts in m_drafts*.c: the members the drafts read, named by
   offset where the role is not shown by the code. */
typedef struct ActorM {
    s8 active; /* 0x000 */
    s8 visible; /* 0x001 */
    u8 type; /* 0x002 */
    u8 kind; /* 0x003 */
    u8 unk4; /* 0x004 */
    u8 pad005[0x8 - 0x5];
    u8 act[4]; /* 0x008: action, its step and sub-steps */
    s16 unkC; /* 0x00C */
    s16 unkE; /* 0x00E */
    u8 pad010[0x12 - 0x10];
    s16 unk12; /* 0x012 */
    u8 pad014[0x1C - 0x14];
    void * next; /* 0x01C */
    u8 pad020[0x24 - 0x20];
    void * target; /* 0x024: the player or enemy it goes for */
    u8 pad028[0x32 - 0x28];
    u8 unk32; /* 0x032 */
    u8 pad033[0x38 - 0x33];
    f32 pos[3]; /* 0x038: position */
    f32 prevPos[3]; /* 0x044: position when the frame began */
    u8 pad050[0x90 - 0x50];
    s16 rot[3]; /* 0x090: rotation */
    s16 unk96; /* 0x096 */
    s16 rotVel[3]; /* 0x098 */
    u8 pad09E[0xA0 - 0x9E];
    s16 prevRot[4]; /* 0x0A0: rotation when the frame began */
    u8 pad0A8[0xB4 - 0xA8];
    f32 scale[3]; /* 0x0B4 */
    f32 vel[3]; /* 0x0C0 */
    f32 accel[3]; /* 0x0CC */
    u8 pad0D8[0xF0 - 0xD8];
    f32 unkF0; /* 0x0F0 */
    u8 pad0F4[0x115 - 0xF4];
    u8 unk115; /* 0x115 */
    u8 pad116[0x13E - 0x116];
    u8 unk13E; /* 0x13E */
    u8 pad13F[0x140 - 0x13F];
    u8 unk140; /* 0x140 */
    u8 unk141; /* 0x141 */
    u8 pad142[0x148 - 0x142];
    u8 unk148; /* 0x148 */
    u8 unk149; /* 0x149 */
    u8 unk14A; /* 0x14A */
    u8 unk14B; /* 0x14B */
    u8 pad14C[0x1E2 - 0x14C];
    u16 unk1E2; /* 0x1E2 */
    f32 unk1E4; /* 0x1E4 */
    u8 pad1E8[0x1F2 - 0x1E8];
    u16 unk1F2; /* 0x1F2: the second motion's id */
    u8 pad1F4[0x200 - 0x1F4];
    s32 unk200; /* 0x200 */
    u8 pad204[0x212 - 0x204];
    u16 unk212; /* 0x212: the motion's id */
    f32 unk214; /* 0x214 */
    u8 pad218[0x540 - 0x218];
    s16 unk540; /* 0x540 */
    u8 pad542[0x546 - 0x542];
    s16 unk546; /* 0x546 */
    u8 pad548[0x54B - 0x548];
    u8 unk54B; /* 0x54B */
    u8 pad54C[0x54F - 0x54C];
    u8 unk54F; /* 0x54F */
    u8 pad550[0xAC8 - 0x550];
    s32 unkAC8; /* 0xAC8 */
    u8 padACC[0xAD0 - 0xACC];
    u8 unkAD0; /* 0xAD0 */
    u8 padAD1[0xB37 - 0xAD1];
    u8 unkB37; /* 0xB37 */
    u8 padB38[0xBB0 - 0xB38];
    u8 unkBB0; /* 0xBB0 */
    u8 unkBB1; /* 0xBB1 */
    u8 padBB2[0xBB4 - 0xBB2];
    u8 unkBB4; /* 0xBB4 */
    u8 padBB5[0xBB8 - 0xBB5];
    u32 unkBB8; /* 0xBB8 */
    u8 padBBC[0xBBD - 0xBBC];
    u8 unkBBD; /* 0xBBD */
    u8 padBBE[0xBBF - 0xBBE];
    u8 unkBBF; /* 0xBBF */
    u8 padBC0[0xBC8 - 0xBC0];
    u8 unkBC8; /* 0xBC8 */
    u8 unkBC9; /* 0xBC9 */
    u8 padBCA[0xBCC - 0xBCA];
    u8 unkBCC; /* 0xBCC */
    u8 padBCD[0xBE4 - 0xBCD];
    f32 unkBE4; /* 0xBE4 */
    f32 unkBE8; /* 0xBE8 */
    u8 padBEC[0xBF4 - 0xBEC];
    s16 unkBF4; /* 0xBF4 */
    s16 unkBF6; /* 0xBF6 */
    u8 padBF8[0xBFC - 0xBF8];
    u8 unkBFC; /* 0xBFC */
    u8 unkBFD; /* 0xBFD */
    u8 padBFE[0xC42 - 0xBFE];
    u8 unkC42; /* 0xC42 */
    u8 unkC43; /* 0xC43 */
    u8 padC44[0xC48 - 0xC44];
    s8 unkC48; /* 0xC48 */
    u8 padC49[0xC4A - 0xC49];
    u8 unkC4A; /* 0xC4A */
    u8 padC4B[0xC54 - 0xC4B];
    u8 unkC54; /* 0xC54 */
    u8 padC55[0xC5C - 0xC55];
    f32 unkC5C; /* 0xC5C */
    f32 unkC60[3]; /* 0xC60 */
    u8 padC6C[0xC9E - 0xC6C];
    s8 unkC9E; /* 0xC9E */
    u8 padC9F[0xCA8 - 0xC9F];
    s32 unkCA8; /* 0xCA8 */
    u8 padCAC[0xCB0 - 0xCAC];
    u32 unkCB0; /* 0xCB0 */
    u8 padCB4[0xCB7 - 0xCB4];
    u8 unkCB7; /* 0xCB7 */
    u8 padCB8[0xCBC - 0xCB8];
    f32 unkCBC[3]; /* 0xCBC */
    f32 unkCC8[3]; /* 0xCC8 */
    s16 unkCD4; /* 0xCD4 */
    s16 unkCD6; /* 0xCD6 */
    s16 unkCD8; /* 0xCD8 */
    u8 unkCDA[4]; /* 0xCDA */
    s16 unkCDE; /* 0xCDE */
    s16 unkCE0; /* 0xCE0 */
    u8 unkCE2; /* 0xCE2 */
    u8 padCE3[0xCE7 - 0xCE3];
    u8 unkCE7; /* 0xCE7 */
    u8 padCE8[0xCFF - 0xCE8];
    u8 unkCFF; /* 0xCFF */
    u8 unkD00; /* 0xD00 */
    u8 padD01[0xD0A - 0xD01];
    u8 unkD0A; /* 0xD0A */
    u8 padD0B[0xD20 - 0xD0B];
    f32 unkD20[3]; /* 0xD20 */
    s16 unkD2C; /* 0xD2C */
    u8 padD2E[0xD39 - 0xD2E];
    u8 unkD39; /* 0xD39 */
    u8 padD3A[0xD3D - 0xD3A];
    u8 unkD3D; /* 0xD3D */
    s16 unkD3E; /* 0xD3E */
    u8 padD40[0xD4F - 0xD40];
    u8 unkD4F; /* 0xD4F */
    u8 padD50[0xD51 - 0xD50];
    s8 unkD51; /* 0xD51 */
    u8 padD52[0xD60 - 0xD52];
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
    u8 padD87[0xF88 - 0xD87];
    u32 unkF88; /* 0xF88 */
    u8 padF8C[0xFD1 - 0xF8C];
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
    u8 pad10D1[0x113C - 0x10D1];
    f32 unk113C[3]; /* 0x113C */
    u8 pad1148[0x1168 - 0x1148];
    s32 scriptPhase; /* 0x1168: how far the room script of an NPC is */
} ActorM;

/* The 0x6C kind of actor (File 2 layout), named by offset. */
typedef struct Actor6c {
    u8 pad000[0x8 - 0x0];
    u8 act[4]; /* 0x008 */
    s16 unkC; /* 0x00C */
    s16 unkE; /* 0x00E */
    u8 pad010[0x38 - 0x10];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x80 - 0x44];
    f32 pos80[3]; /* 0x080 */
    u8 pad08C[0x92 - 0x8C];
    s16 yaw; /* 0x092 */
    u8 pad094[0x9A - 0x94];
    s16 yawVel; /* 0x09A */
    u8 pad09C[0xBBB - 0x9C];
    u8 unkBBB; /* 0xBBB */
    u8 padBBC[0xBBD - 0xBBC];
    u8 unkBBD; /* 0xBBD */
    u8 padBBE[0xBFC - 0xBBE];
    u8 unkBFC; /* 0xBFC */
    u8 unkBFD; /* 0xBFD */
    u8 padBFE[0xC54 - 0xBFE];
    s8 unkC54; /* 0xC54 */
    u8 padC55[0xC9E - 0xC55];
    s8 unkC9E; /* 0xC9E */
    u8 padC9F[0xD18 - 0xC9F];
    u8 unkD18[0x18]; /* 0xD18 */
    u8 unkD30[0x18]; /* 0xD30 */
    u8 padD48[0xD5E - 0xD48];
    u16 unkD5E; /* 0xD5E */
} Actor6c;

/* An actor with a saved pose and a restore sequence (File 2 layout), named by offset. */
typedef struct ActorSaved {
    u8 pad000[0x1 - 0x0];
    s8 visible; /* 0x001 */
    u8 pad002[0x8 - 0x2];
    u8 act[4]; /* 0x008 */
    u8 pad00C[0x38 - 0xC];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x92 - 0x44];
    s16 yaw; /* 0x092 */
    u8 pad094[0xABC - 0x94];
    f32 savedPos[3]; /* 0xABC */
    s32 savedYaw; /* 0xAC8 */
    u8 padACC[0xBB8 - 0xACC];
    u32 flags; /* 0xBB8 */
    u8 padBBC[0xFD3 - 0xBBC];
    u8 unkFD3; /* 0xFD3 */
    u8 unkFD4; /* 0xFD4 */
    u8 padFD5[0xFE0 - 0xFD5];
    s16 unkFE0; /* 0xFE0 */
    u8 padFE2[0xFE8 - 0xFE2];
    u8 unkFE8; /* 0xFE8 */
    u8 padFE9[0xFEB - 0xFE9];
    u8 unkFEB; /* 0xFEB */
    u8 step; /* 0xFEC */
    u8 unkFED; /* 0xFED */
    u8 unkFEE; /* 0xFEE */
    u8 unkFEF; /* 0xFEF */
    u8 padFF0[0xFFC - 0xFF0];
    f32 restorePos[3]; /* 0xFFC */
    u8 pad1008[0x1014 - 0x1008];
    s16 restoreYaw; /* 0x1014 */
    u8 pad1016[0x1018 - 0x1016];
    u8 unk1018[16]; /* 0x1018 */
    u8 pad1028[0x1048 - 0x1028];
    s8 unk1048; /* 0x1048 */
    u8 pad1049[0x113C - 0x1049];
    f32 goalPos[3]; /* 0x113C */
    u8 pad1148[0x1170 - 0x1148];
    u8 unk1170; /* 0x1170 */
} ActorSaved;

/* An actor that is moved to a saved goal (File 2 layout), named by offset. */
typedef struct ActorAlign {
    u8 pad000[0x8 - 0x0];
    u8 act[4]; /* 0x008 */
    u8 pad00C[0x12 - 0xC];
    s16 timer; /* 0x012 */
    u8 pad014[0x32 - 0x14];
    u8 unk32; /* 0x032 */
    u8 pad033[0x34 - 0x33];
    void * model; /* 0x034 */
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x92 - 0x44];
    s16 yaw; /* 0x092 */
    u8 pad094[0x4E4 - 0x94];
    f32 unk4E4[3]; /* 0x4E4 */
    u8 pad4F0[0x544 - 0x4F0];
    s16 unk544; /* 0x544 */
    u16 unk546; /* 0x546 */
    u8 pad548[0x54B - 0x548];
    s8 unk54B; /* 0x54B */
    u8 pad54C[0xABC - 0x54C];
    f32 savedPos[3]; /* 0xABC */
    s32 savedYaw; /* 0xAC8 */
    u8 padACC[0xC44 - 0xACC];
    f32 goal[3]; /* 0xC44 */
    f32 start[3]; /* 0xC50 */
    u16 goalYaw; /* 0xC5C */
    s16 startYaw; /* 0xC5E */
    u8 padC60[0xD14 - 0xC60];
    s8 unkD14; /* 0xD14 */
} ActorAlign;

/* An actor being configured for a scene slot (File 2 layout), named by offset. */
typedef struct ActorScene {
    s8 active; /* 0x000 */
    s8 visible; /* 0x001 */
    u8 pad002[0x3 - 0x2];
    u8 kind; /* 0x003 */
    u8 pad004[0x8 - 0x4];
    u8 act[4]; /* 0x008 */
    u8 pad00C[0x1E2 - 0xC];
    u16 unk1E2; /* 0x1E2 */
    u8 pad1E4[0x549 - 0x1E4];
    s8 unk549; /* 0x549 */
    u8 pad54A[0xB50 - 0x54A];
    s8 unkB50; /* 0xB50 */
    u8 padB51[0xB54 - 0xB51];
    u8 unkB54[0x50]; /* 0xB54 */
    u8 padBA4[0xBB0 - 0xBA4];
    u8 unkBB0; /* 0xBB0 */
    u8 padBB1[0xBC8 - 0xBB1];
    s16 unkBC8; /* 0xBC8 */
} ActorScene;

/* An actor driven by a cutscene script (File 2 layout), named by offset. */
typedef struct ActorScript {
    u8 pad000[0x1 - 0x0];
    s8 visible; /* 0x001 */
    u8 pad002[0x8 - 0x2];
    u8 act[4]; /* 0x008 */
    u8 pad00C[0x38 - 0xC];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x92 - 0x44];
    s16 yaw; /* 0x092 */
    u8 pad094[0x546 - 0x94];
    u16 unk546; /* 0x546 */
    u8 pad548[0xB50 - 0x548];
    s8 unkB50; /* 0xB50 */
    u8 padB51[0xB54 - 0xB51];
    u32 unkB54; /* 0xB54 */
    u8 padB58[0xB59 - 0xB58];
    s8 unkB59; /* 0xB59 */
    s8 unkB5A; /* 0xB5A */
    u8 padB5B[0xB84 - 0xB5B];
    s16 unkB84; /* 0xB84 */
    s16 unkB86; /* 0xB86 */
    f32 unkB88; /* 0xB88 */
    s16 unkB8C; /* 0xB8C */
    u8 padB8E[0xB90 - 0xB8E];
    s32 unkB90; /* 0xB90 */
} ActorScript;

/* A child effect that follows an owner and plays one sound (File 2 layout), named by offset. */
typedef struct EffectChild {
    u8 pad000[0x1 - 0x0];
    s8 visible; /* 0x001 */
    u8 pad002[0x4 - 0x2];
    u8 variant; /* 0x004 */
    u8 pad005[0x8 - 0x5];
    u8 started; /* 0x008 */
    u8 sounded; /* 0x009 */
    u8 pad00A[0xB - 0xA];
    u8 initialised; /* 0x00B */
    s16 delay; /* 0x00C */
    s16 unkE; /* 0x00E */
    s16 unk10; /* 0x010 */
    s16 soundDelay; /* 0x012 */
    u8 pad014[0x24 - 0x14];
    void * target; /* 0x024 */
    void * owner; /* 0x028 */
    u8 pad02C[0x31 - 0x2C];
    u8 count; /* 0x031 */
    u8 pad032[0x38 - 0x32];
    f32 pos[3]; /* 0x038 */
    f32 followPos[3]; /* 0x044 */
    u8 pad050[0xF4 - 0x50];
    s8 unkF4[16]; /* 0x0F4 */
    u8 pad104[0x114 - 0x104];
    s16 unk114[16]; /* 0x114 */
    s32 unk134[16]; /* 0x134 */
    u8 pad174[0x23C - 0x174];
    s16 soundId; /* 0x23C */
} EffectChild;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > actorm.h */
#ifndef ACTORM_H
#define ACTORM_H

#include "common.h"

/* An actor as File 2 lays it out, for the behaviour drafts in m_drafts*.c: the members the drafts read, named by
   offset where the role is not shown by the code. */
typedef struct ActorM {
    s8 active; /* 0x000 */
    s8 visible; /* 0x001 */
    u8 type; /* 0x002 */
    u8 kind; /* 0x003 */
    u8 unk4; /* 0x004 */
    u8 pad005[0x8 - 0x5];
    u8 act[4]; /* 0x008: action, its step and sub-steps */
    s16 unkC; /* 0x00C */
    s16 unkE; /* 0x00E */
    u8 pad010[0x12 - 0x10];
    s16 unk12; /* 0x012 */
    u8 pad014[0x1C - 0x14];
    void * next; /* 0x01C */
    u8 pad020[0x24 - 0x20];
    void * target; /* 0x024: the player or enemy it goes for */
    u8 pad028[0x32 - 0x28];
    u8 unk32; /* 0x032 */
    u8 pad033[0x38 - 0x33];
    f32 pos[3]; /* 0x038: position */
    f32 prevPos[3]; /* 0x044: position when the frame began */
    u8 pad050[0x90 - 0x50];
    s16 rot[3]; /* 0x090: rotation */
    s16 unk96; /* 0x096 */
    s16 rotVel[3]; /* 0x098 */
    u8 pad09E[0xA0 - 0x9E];
    s16 prevRot[4]; /* 0x0A0: rotation when the frame began */
    u8 pad0A8[0xB4 - 0xA8];
    f32 scale[3]; /* 0x0B4 */
    f32 vel[3]; /* 0x0C0 */
    f32 accel[3]; /* 0x0CC */
    u8 pad0D8[0xF0 - 0xD8];
    f32 unkF0; /* 0x0F0 */
    u8 pad0F4[0x115 - 0xF4];
    u8 unk115; /* 0x115 */
    u8 pad116[0x13E - 0x116];
    u8 unk13E; /* 0x13E */
    u8 pad13F[0x140 - 0x13F];
    u8 unk140; /* 0x140 */
    u8 unk141; /* 0x141 */
    u8 pad142[0x148 - 0x142];
    u8 unk148; /* 0x148 */
    u8 unk149; /* 0x149 */
    u8 unk14A; /* 0x14A */
    u8 unk14B; /* 0x14B */
    u8 pad14C[0x1E2 - 0x14C];
    u16 unk1E2; /* 0x1E2 */
    f32 unk1E4; /* 0x1E4 */
    u8 pad1E8[0x1F2 - 0x1E8];
    u16 unk1F2; /* 0x1F2: the second motion's id */
    u8 pad1F4[0x200 - 0x1F4];
    s32 unk200; /* 0x200 */
    u8 pad204[0x212 - 0x204];
    u16 unk212; /* 0x212: the motion's id */
    f32 unk214; /* 0x214 */
    u8 pad218[0x540 - 0x218];
    s16 unk540; /* 0x540 */
    u8 pad542[0x546 - 0x542];
    s16 unk546; /* 0x546 */
    u8 pad548[0x54B - 0x548];
    u8 unk54B; /* 0x54B */
    u8 pad54C[0x54F - 0x54C];
    u8 unk54F; /* 0x54F */
    u8 pad550[0xAC8 - 0x550];
    s32 unkAC8; /* 0xAC8 */
    u8 padACC[0xAD0 - 0xACC];
    u8 unkAD0; /* 0xAD0 */
    u8 padAD1[0xB37 - 0xAD1];
    u8 unkB37; /* 0xB37 */
    u8 padB38[0xBB0 - 0xB38];
    u8 unkBB0; /* 0xBB0 */
    u8 unkBB1; /* 0xBB1 */
    u8 padBB2[0xBB4 - 0xBB2];
    u8 unkBB4; /* 0xBB4 */
    u8 padBB5[0xBB8 - 0xBB5];
    u32 unkBB8; /* 0xBB8 */
    u8 padBBC[0xBBD - 0xBBC];
    u8 unkBBD; /* 0xBBD */
    u8 padBBE[0xBBF - 0xBBE];
    u8 unkBBF; /* 0xBBF */
    u8 padBC0[0xBC8 - 0xBC0];
    u8 unkBC8; /* 0xBC8 */
    u8 unkBC9; /* 0xBC9 */
    u8 padBCA[0xBCC - 0xBCA];
    u8 unkBCC; /* 0xBCC */
    u8 padBCD[0xBE4 - 0xBCD];
    f32 unkBE4; /* 0xBE4 */
    f32 unkBE8; /* 0xBE8 */
    u8 padBEC[0xBF4 - 0xBEC];
    s16 unkBF4; /* 0xBF4 */
    s16 unkBF6; /* 0xBF6 */
    u8 padBF8[0xBFC - 0xBF8];
    u8 unkBFC; /* 0xBFC */
    u8 unkBFD; /* 0xBFD */
    u8 padBFE[0xC42 - 0xBFE];
    u8 unkC42; /* 0xC42 */
    u8 unkC43; /* 0xC43 */
    u8 padC44[0xC48 - 0xC44];
    s8 unkC48; /* 0xC48 */
    u8 padC49[0xC4A - 0xC49];
    u8 unkC4A; /* 0xC4A */
    u8 padC4B[0xC54 - 0xC4B];
    u8 unkC54; /* 0xC54 */
    u8 padC55[0xC5C - 0xC55];
    f32 unkC5C; /* 0xC5C */
    f32 unkC60[3]; /* 0xC60 */
    u8 padC6C[0xC9E - 0xC6C];
    s8 unkC9E; /* 0xC9E */
    u8 padC9F[0xCA8 - 0xC9F];
    s32 unkCA8; /* 0xCA8 */
    u8 padCAC[0xCB0 - 0xCAC];
    u32 unkCB0; /* 0xCB0 */
    u8 padCB4[0xCB7 - 0xCB4];
    u8 unkCB7; /* 0xCB7 */
    u8 padCB8[0xCBC - 0xCB8];
    f32 unkCBC[3]; /* 0xCBC */
    f32 unkCC8[3]; /* 0xCC8 */
    s16 unkCD4; /* 0xCD4 */
    s16 unkCD6; /* 0xCD6 */
    s16 unkCD8; /* 0xCD8 */
    u8 unkCDA[4]; /* 0xCDA */
    s16 unkCDE; /* 0xCDE */
    s16 unkCE0; /* 0xCE0 */
    u8 unkCE2; /* 0xCE2 */
    u8 padCE3[0xCE7 - 0xCE3];
    u8 unkCE7; /* 0xCE7 */
    u8 padCE8[0xCFF - 0xCE8];
    u8 unkCFF; /* 0xCFF */
    u8 unkD00; /* 0xD00 */
    u8 padD01[0xD0A - 0xD01];
    u8 unkD0A; /* 0xD0A */
    u8 padD0B[0xD20 - 0xD0B];
    f32 unkD20[3]; /* 0xD20 */
    s16 unkD2C; /* 0xD2C */
    u8 padD2E[0xD39 - 0xD2E];
    u8 unkD39; /* 0xD39 */
    u8 padD3A[0xD3D - 0xD3A];
    u8 unkD3D; /* 0xD3D */
    s16 unkD3E; /* 0xD3E */
    u8 padD40[0xD4F - 0xD40];
    u8 unkD4F; /* 0xD4F */
    u8 padD50[0xD51 - 0xD50];
    s8 unkD51; /* 0xD51 */
    u8 padD52[0xD60 - 0xD52];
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
    u8 padD87[0xF88 - 0xD87];
    u32 unkF88; /* 0xF88 */
    u8 padF8C[0xFD1 - 0xF8C];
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
    u8 pad10D1[0x113C - 0x10D1];
    f32 unk113C[3]; /* 0x113C */
    u8 pad1148[0x1168 - 0x1148];
    s32 unk1168; /* 0x1168 */
} ActorM;

/* The 0x6C kind of actor (File 2 layout), named by offset. */
typedef struct Actor6c {
    u8 pad000[0x8 - 0x0];
    u8 act[4]; /* 0x008 */
    s16 unkC; /* 0x00C */
    s16 unkE; /* 0x00E */
    u8 pad010[0x38 - 0x10];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x80 - 0x44];
    f32 pos80[3]; /* 0x080 */
    u8 pad08C[0x92 - 0x8C];
    s16 yaw; /* 0x092 */
    u8 pad094[0x9A - 0x94];
    s16 yawVel; /* 0x09A */
    u8 pad09C[0xBBB - 0x9C];
    u8 unkBBB; /* 0xBBB */
    u8 padBBC[0xBBD - 0xBBC];
    u8 unkBBD; /* 0xBBD */
    u8 padBBE[0xBFC - 0xBBE];
    u8 unkBFC; /* 0xBFC */
    u8 unkBFD; /* 0xBFD */
    u8 padBFE[0xC54 - 0xBFE];
    s8 unkC54; /* 0xC54 */
    u8 padC55[0xC9E - 0xC55];
    s8 unkC9E; /* 0xC9E */
    u8 padC9F[0xD18 - 0xC9F];
    u8 unkD18[0x18]; /* 0xD18 */
    u8 unkD30[0x18]; /* 0xD30 */
    u8 padD48[0xD5E - 0xD48];
    u16 unkD5E; /* 0xD5E */
} Actor6c;

/* An actor with a saved pose and a restore sequence (File 2 layout), named by offset. */
typedef struct ActorSaved {
    u8 pad000[0x1 - 0x0];
    s8 visible; /* 0x001 */
    u8 pad002[0x8 - 0x2];
    u8 act[4]; /* 0x008 */
    u8 pad00C[0x38 - 0xC];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x92 - 0x44];
    s16 yaw; /* 0x092 */
    u8 pad094[0xABC - 0x94];
    f32 savedPos[3]; /* 0xABC */
    s32 savedYaw; /* 0xAC8 */
    u8 padACC[0xBB8 - 0xACC];
    u32 flags; /* 0xBB8 */
    u8 padBBC[0xFD3 - 0xBBC];
    u8 unkFD3; /* 0xFD3 */
    u8 unkFD4; /* 0xFD4 */
    u8 padFD5[0xFE0 - 0xFD5];
    s16 unkFE0; /* 0xFE0 */
    u8 padFE2[0xFE8 - 0xFE2];
    u8 unkFE8; /* 0xFE8 */
    u8 padFE9[0xFEB - 0xFE9];
    u8 unkFEB; /* 0xFEB */
    u8 step; /* 0xFEC */
    u8 unkFED; /* 0xFED */
    u8 unkFEE; /* 0xFEE */
    u8 unkFEF; /* 0xFEF */
    u8 padFF0[0xFFC - 0xFF0];
    f32 restorePos[3]; /* 0xFFC */
    u8 pad1008[0x1014 - 0x1008];
    s16 restoreYaw; /* 0x1014 */
    u8 pad1016[0x1018 - 0x1016];
    u8 unk1018[16]; /* 0x1018 */
    u8 pad1028[0x1048 - 0x1028];
    s8 unk1048; /* 0x1048 */
    u8 pad1049[0x113C - 0x1049];
    f32 goalPos[3]; /* 0x113C */
    u8 pad1148[0x1170 - 0x1148];
    u8 unk1170; /* 0x1170 */
} ActorSaved;

/* An actor that is moved to a saved goal (File 2 layout), named by offset. */
typedef struct ActorAlign {
    u8 pad000[0x8 - 0x0];
    u8 act[4]; /* 0x008 */
    u8 pad00C[0x12 - 0xC];
    s16 timer; /* 0x012 */
    u8 pad014[0x32 - 0x14];
    u8 unk32; /* 0x032 */
    u8 pad033[0x34 - 0x33];
    void * model; /* 0x034 */
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x92 - 0x44];
    s16 yaw; /* 0x092 */
    u8 pad094[0x4E4 - 0x94];
    f32 unk4E4[3]; /* 0x4E4 */
    u8 pad4F0[0x544 - 0x4F0];
    s16 unk544; /* 0x544 */
    u16 unk546; /* 0x546 */
    u8 pad548[0x54B - 0x548];
    s8 unk54B; /* 0x54B */
    u8 pad54C[0xABC - 0x54C];
    f32 savedPos[3]; /* 0xABC */
    s32 savedYaw; /* 0xAC8 */
    u8 padACC[0xC44 - 0xACC];
    f32 goal[3]; /* 0xC44 */
    f32 start[3]; /* 0xC50 */
    u16 goalYaw; /* 0xC5C */
    s16 startYaw; /* 0xC5E */
    u8 padC60[0xD14 - 0xC60];
    s8 unkD14; /* 0xD14 */
} ActorAlign;

/* An actor being configured for a scene slot (File 2 layout), named by offset. */
typedef struct ActorScene {
    s8 active; /* 0x000 */
    s8 visible; /* 0x001 */
    u8 pad002[0x3 - 0x2];
    u8 kind; /* 0x003 */
    u8 pad004[0x8 - 0x4];
    u8 act[4]; /* 0x008 */
    u8 pad00C[0x1E2 - 0xC];
    u16 unk1E2; /* 0x1E2 */
    u8 pad1E4[0x549 - 0x1E4];
    s8 unk549; /* 0x549 */
    u8 pad54A[0xB50 - 0x54A];
    s8 unkB50; /* 0xB50 */
    u8 padB51[0xB54 - 0xB51];
    u8 unkB54[0x50]; /* 0xB54 */
    u8 padBA4[0xBB0 - 0xBA4];
    u8 unkBB0; /* 0xBB0 */
    u8 padBB1[0xBC8 - 0xBB1];
    s16 unkBC8; /* 0xBC8 */
} ActorScene;

/* An actor driven by a cutscene script (File 2 layout), named by offset. */
typedef struct ActorScript {
    u8 pad000[0x1 - 0x0];
    s8 visible; /* 0x001 */
    u8 pad002[0x8 - 0x2];
    u8 act[4]; /* 0x008 */
    u8 pad00C[0x38 - 0xC];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x92 - 0x44];
    s16 yaw; /* 0x092 */
    u8 pad094[0x546 - 0x94];
    u16 unk546; /* 0x546 */
    u8 pad548[0xB50 - 0x548];
    s8 unkB50; /* 0xB50 */
    u8 padB51[0xB54 - 0xB51];
    u32 unkB54; /* 0xB54 */
    u8 padB58[0xB59 - 0xB58];
    s8 unkB59; /* 0xB59 */
    s8 unkB5A; /* 0xB5A */
    u8 padB5B[0xB84 - 0xB5B];
    s16 unkB84; /* 0xB84 */
    s16 unkB86; /* 0xB86 */
    f32 unkB88; /* 0xB88 */
    s16 unkB8C; /* 0xB8C */
    u8 padB8E[0xB90 - 0xB8E];
    s32 unkB90; /* 0xB90 */
} ActorScript;

/* A child effect that follows an owner and plays one sound (File 2 layout), named by offset. */
typedef struct EffectChild {
    u8 pad000[0x1 - 0x0];
    s8 visible; /* 0x001 */
    u8 pad002[0x4 - 0x2];
    u8 variant; /* 0x004 */
    u8 pad005[0x8 - 0x5];
    u8 started; /* 0x008 */
    u8 sounded; /* 0x009 */
    u8 pad00A[0xB - 0xA];
    u8 initialised; /* 0x00B */
    s16 delay; /* 0x00C */
    s16 unkE; /* 0x00E */
    s16 unk10; /* 0x010 */
    s16 soundDelay; /* 0x012 */
    u8 pad014[0x24 - 0x14];
    void * target; /* 0x024 */
    void * owner; /* 0x028 */
    u8 pad02C[0x31 - 0x2C];
    u8 count; /* 0x031 */
    u8 pad032[0x38 - 0x32];
    f32 pos[3]; /* 0x038 */
    f32 followPos[3]; /* 0x044 */
    u8 pad050[0xF4 - 0x50];
    s8 unkF4[16]; /* 0x0F4 */
    u8 pad104[0x114 - 0x104];
    s16 unk114[16]; /* 0x114 */
    s32 unk134[16]; /* 0x134 */
    u8 pad174[0x23C - 0x174];
    s16 soundId; /* 0x23C */
} EffectChild;

#endif

#else
#ifndef ACTORM_H
#define ACTORM_H

#include "common.h"
#include "ver.h"

/* An actor as File 2 lays it out, for the behaviour drafts in m_drafts*.c: the members the drafts read, named by offset where the role is not shown by the code. */
typedef struct ActorM {
    s8 active; /* 0x000 */
    s8 visible; /* 0x001 */
    u8 type; /* 0x002 */
    u8 kind; /* 0x003 */
    u8 unk4; /* 0x004 */
    u8 pad005[0x8 - 0x5];
    u8 act[4]; /* 0x008: action, its step and sub-steps */
    s16 unkC; /* 0x00C */
    s16 unkE; /* 0x00E */
    u8 pad010[0x12 - 0x10];
    s16 unk12; /* 0x012 */
    u8 pad014[0x1C - 0x14];
    void * next; /* 0x01C */
    u8 pad020[0x24 - 0x20];
    void * target; /* 0x024: the player or enemy it goes for */
    u8 pad028[0x32 - 0x28];
    u8 unk32; /* 0x032 */
    u8 pad033[0x38 - 0x33];
    f32 pos[3]; /* 0x038: position */
    f32 prevPos[3]; /* 0x044: position when the frame began */
    u8 pad050[0x90 - 0x50];
    s16 rot[3]; /* 0x090: rotation */
    s16 unk96; /* 0x096 */
    s16 rotVel[3]; /* 0x098 */
    u8 pad09E[0xA0 - 0x9E];
    s16 prevRot[4]; /* 0x0A0: rotation when the frame began */
    u8 pad0A8[0xB4 - 0xA8];
    f32 scale[3]; /* 0x0B4 */
    f32 vel[3]; /* 0x0C0 */
    f32 accel[3]; /* 0x0CC */
    u8 pad0D8[0xF0 - 0xD8];
    f32 unkF0; /* 0x0F0 */
    u8 pad0F4[0x115 - 0xF4];
    u8 unk115; /* 0x115 */
    u8 pad116[0x13E - 0x116];
    u8 unk13E; /* 0x13E */
    u8 pad13F[0x140 - 0x13F];
    u8 unk140; /* 0x140 */
    u8 unk141; /* 0x141 */
    u8 pad142[0x148 - 0x142];
    u8 unk148; /* 0x148 */
    u8 unk149; /* 0x149 */
    u8 unk14A; /* 0x14A */
    u8 unk14B; /* 0x14B */
    u8 pad14C[0x1E2 - 0x14C];
    u16 unk1E2; /* 0x1E2 */
    f32 unk1E4; /* 0x1E4 */
    u8 pad1E8[0x1F2 - 0x1E8];
    u16 unk1F2; /* 0x1F2: the second motion's id */
    u8 pad1F4[0x200 - 0x1F4];
    s32 unk200; /* 0x200 */
    u8 pad204[0x212 - 0x204];
    u16 unk212; /* 0x212: the motion's id */
    f32 unk214; /* 0x214 */
    u8 pad218[0x540 - 0x218];
    s16 unk540; /* 0x540 */
    u8 pad542[0x546 - 0x542];
    s16 unk546; /* 0x546 */
    u8 pad548[0x54B - 0x548];
    u8 unk54B; /* 0x54B */
    u8 pad54C[0x54F - 0x54C];
    u8 unk54F; /* 0x54F */
    u8 pad550[0xAC8 - 0x550];
    s32 unkAC8; /* 0xAC8 */
    u8 padACC[0xAD0 - 0xACC];
    u8 unkAD0; /* 0xAD0 */
    u8 padAD1[VER(0xB37, 0xB37) - VER(0xAD1, 0xAD1)];
    u8 unkB37; /* 0xB37 */
    u8 padB38[0xBB0 - 0xB38];
    u8 unkBB0; /* 0xBB0 */
    u8 unkBB1; /* 0xBB1 */
    u8 padBB2[0xBB4 - 0xBB2];
    u8 unkBB4; /* 0xBB4 */
    u8 padBB5[0xBB8 - 0xBB5];
    u32 unkBB8; /* 0xBB8 */
    u8 padBBC[0xBBD - 0xBBC];
    u8 unkBBD; /* 0xBBD */
    u8 padBBE[0xBBF - 0xBBE];
    u8 unkBBF; /* 0xBBF */
    u8 padBC0[0xBC8 - 0xBC0];
    u8 unkBC8; /* 0xBC8 */
    u8 unkBC9; /* 0xBC9 */
    u8 padBCA[0xBCC - 0xBCA];
    u8 unkBCC; /* 0xBCC */
    u8 padBCD[0xBE4 - 0xBCD];
    f32 unkBE4; /* 0xBE4 */
    f32 unkBE8; /* 0xBE8 */
    u8 padBEC[0xBF4 - 0xBEC];
    s16 unkBF4; /* 0xBF4 */
    s16 unkBF6; /* 0xBF6 */
    u8 padBF8[0xBFC - 0xBF8];
    u8 unkBFC; /* 0xBFC */
    u8 unkBFD; /* 0xBFD */
    u8 padBFE[0xC42 - 0xBFE];
    u8 unkC42; /* 0xC42 */
    u8 unkC43; /* 0xC43 */
    u8 padC44[0xC48 - 0xC44];
    s8 unkC48; /* 0xC48 */
    u8 padC49[0xC4A - 0xC49];
    u8 unkC4A; /* 0xC4A */
    u8 padC4B[0xC54 - 0xC4B];
    u8 unkC54; /* 0xC54 */
    u8 padC55[0xC5C - 0xC55];
    f32 unkC5C; /* 0xC5C */
    f32 unkC60[3]; /* 0xC60 */
    u8 padC6C[0xC9E - 0xC6C];
    s8 unkC9E; /* 0xC9E */
    u8 padC9F[0xCA8 - 0xC9F];
    s32 unkCA8; /* 0xCA8 */
    u8 padCAC[0xCB0 - 0xCAC];
    u32 unkCB0; /* 0xCB0 */
    u8 padCB4[0xCB7 - 0xCB4];
    u8 unkCB7; /* 0xCB7 */
    u8 padCB8[0xCBC - 0xCB8];
    f32 unkCBC[3]; /* 0xCBC */
    f32 unkCC8[3]; /* 0xCC8 */
    s16 unkCD4; /* 0xCD4 */
    s16 unkCD6; /* 0xCD6 */
    s16 unkCD8; /* 0xCD8 */
    u8 unkCDA[4]; /* 0xCDA */
    s16 unkCDE; /* 0xCDE */
    s16 unkCE0; /* 0xCE0 */
    u8 unkCE2; /* 0xCE2 */
    u8 padCE3[0xCE7 - 0xCE3];
    u8 unkCE7; /* 0xCE7 */
    u8 padCE8[0xCFF - 0xCE8];
    u8 unkCFF; /* 0xCFF */
    u8 unkD00; /* 0xD00 */
    u8 padD01[0xD0A - 0xD01];
    u8 unkD0A; /* 0xD0A */
    u8 padD0B[0xD20 - 0xD0B];
    f32 unkD20[3]; /* 0xD20 */
    s16 unkD2C; /* 0xD2C */
    u8 padD2E[0xD39 - 0xD2E];
    u8 unkD39; /* 0xD39 */
    u8 padD3A[0xD3D - 0xD3A];
    u8 unkD3D; /* 0xD3D */
    s16 unkD3E; /* 0xD3E */
    u8 padD40[0xD4F - 0xD40];
    u8 unkD4F; /* 0xD4F */
    u8 padD50[0xD51 - 0xD50];
    s8 unkD51; /* 0xD51 */
    u8 padD52[0xD60 - 0xD52];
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
    u8 padD87[VER(0xF88, 0xF88) - VER(0xD87, 0xD87)];
    u32 unkF88; /* 0xF88 */
    u8 padF8C[0xFD1 - 0xF8C];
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
    u8 pad10D1[0x113C - 0x10D1];
    f32 unk113C[3]; /* 0x113C */
    u8 pad1148[0x1168 - 0x1148];
    s32 unk1168; /* 0x1168 */
} ActorM;

/* The 0x6C kind of actor (File 2 layout), named by offset. */
typedef struct Actor6c {
    u8 pad000[0x8 - 0x0];
    u8 act[4]; /* 0x008 */
    s16 unkC; /* 0x00C */
    s16 unkE; /* 0x00E */
    u8 pad010[0x38 - 0x10];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x80 - 0x44];
    f32 pos80[3]; /* 0x080 */
    u8 pad08C[0x92 - 0x8C];
    s16 yaw; /* 0x092 */
    u8 pad094[0x9A - 0x94];
    s16 yawVel; /* 0x09A */
    u8 pad09C[VER(0xBBB, 0xBBB) - VER(0x9C, 0x9C)];
    u8 unkBBB; /* 0xBBB */
    u8 padBBC[0xBBD - 0xBBC];
    u8 unkBBD; /* 0xBBD */
    u8 padBBE[0xBFC - 0xBBE];
    u8 unkBFC; /* 0xBFC */
    u8 unkBFD; /* 0xBFD */
    u8 padBFE[0xC54 - 0xBFE];
    s8 unkC54; /* 0xC54 */
    u8 padC55[0xC9E - 0xC55];
    s8 unkC9E; /* 0xC9E */
    u8 padC9F[0xD18 - 0xC9F];
    u8 unkD18[0x18]; /* 0xD18 */
    u8 unkD30[0x18]; /* 0xD30 */
    u8 padD48[0xD5E - 0xD48];
    u16 unkD5E; /* 0xD5E */
} Actor6c;

/* An actor with a saved pose and a restore sequence (File 2 layout), named by offset. */
typedef struct ActorSaved {
    u8 pad000[0x1 - 0x0];
    s8 visible; /* 0x001 */
    u8 pad002[0x8 - 0x2];
    u8 act[4]; /* 0x008 */
    u8 pad00C[0x38 - 0xC];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x92 - 0x44];
    s16 yaw; /* 0x092 */
    u8 pad094[0xABC - 0x94];
    f32 savedPos[3]; /* 0xABC */
    s32 savedYaw; /* 0xAC8 */
    u8 padACC[VER(0xBB8, 0xBB8) - VER(0xACC, 0xACC)];
    u32 flags; /* 0xBB8 */
    u8 padBBC[VER(0xFD3, 0xFD3) - VER(0xBBC, 0xBBC)];
    u8 unkFD3; /* 0xFD3 */
    u8 unkFD4; /* 0xFD4 */
    u8 padFD5[0xFE0 - 0xFD5];
    s16 unkFE0; /* 0xFE0 */
    u8 padFE2[0xFE8 - 0xFE2];
    u8 unkFE8; /* 0xFE8 */
    u8 padFE9[0xFEB - 0xFE9];
    u8 unkFEB; /* 0xFEB */
    u8 step; /* 0xFEC */
    u8 unkFED; /* 0xFED */
    u8 unkFEE; /* 0xFEE */
    u8 unkFEF; /* 0xFEF */
    u8 padFF0[0xFFC - 0xFF0];
    f32 restorePos[3]; /* 0xFFC */
    u8 pad1008[0x1014 - 0x1008];
    s16 restoreYaw; /* 0x1014 */
    u8 pad1016[0x1018 - 0x1016];
    u8 unk1018[16]; /* 0x1018 */
    u8 pad1028[0x1048 - 0x1028];
    s8 unk1048; /* 0x1048 */
    u8 pad1049[0x113C - 0x1049];
    f32 goalPos[3]; /* 0x113C */
    u8 pad1148[0x1170 - 0x1148];
    u8 unk1170; /* 0x1170 */
} ActorSaved;

/* An actor that is moved to a saved goal (File 2 layout), named by offset. */
typedef struct ActorAlign {
    u8 pad000[0x8 - 0x0];
    u8 act[4]; /* 0x008 */
    u8 pad00C[0x12 - 0xC];
    s16 timer; /* 0x012 */
    u8 pad014[0x32 - 0x14];
    u8 unk32; /* 0x032 */
    u8 pad033[0x34 - 0x33];
    void * model; /* 0x034 */
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x92 - 0x44];
    s16 yaw; /* 0x092 */
    u8 pad094[0x4E4 - 0x94];
    f32 unk4E4[3]; /* 0x4E4 */
    u8 pad4F0[0x544 - 0x4F0];
    s16 unk544; /* 0x544 */
    u16 unk546; /* 0x546 */
    u8 pad548[0x54B - 0x548];
    s8 unk54B; /* 0x54B */
    u8 pad54C[0xABC - 0x54C];
    f32 savedPos[3]; /* 0xABC */
    s32 savedYaw; /* 0xAC8 */
    u8 padACC[VER(0xC44, 0xC44) - VER(0xACC, 0xACC)];
    f32 goal[3]; /* 0xC44 */
    f32 start[3]; /* 0xC50 */
    u16 goalYaw; /* 0xC5C */
    s16 startYaw; /* 0xC5E */
    u8 padC60[0xD14 - 0xC60];
    s8 unkD14; /* 0xD14 */
} ActorAlign;

/* An actor being configured for a scene slot (File 2 layout), named by offset. */
typedef struct ActorScene {
    s8 active; /* 0x000 */
    s8 visible; /* 0x001 */
    u8 pad002[0x3 - 0x2];
    u8 kind; /* 0x003 */
    u8 pad004[0x8 - 0x4];
    u8 act[4]; /* 0x008 */
    u8 pad00C[0x1E2 - 0xC];
    u16 unk1E2; /* 0x1E2 */
    u8 pad1E4[0x549 - 0x1E4];
    s8 unk549; /* 0x549 */
    u8 pad54A[VER(0xB50, 0xB50) - VER(0x54A, 0x54A)];
    s8 unkB50; /* 0xB50 */
    u8 padB51[0xB54 - 0xB51];
    u8 unkB54[0x50]; /* 0xB54 */
    u8 padBA4[0xBB0 - 0xBA4];
    u8 unkBB0; /* 0xBB0 */
    u8 padBB1[0xBC8 - 0xBB1];
    s16 unkBC8; /* 0xBC8 */
} ActorScene;

/* An actor driven by a cutscene script (File 2 layout), named by offset. */
typedef struct ActorScript {
    u8 pad000[0x1 - 0x0];
    s8 visible; /* 0x001 */
    u8 pad002[0x8 - 0x2];
    u8 act[4]; /* 0x008 */
    u8 pad00C[0x38 - 0xC];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x92 - 0x44];
    s16 yaw; /* 0x092 */
    u8 pad094[0x546 - 0x94];
    u16 unk546; /* 0x546 */
    u8 pad548[VER(0xB50, 0xB50) - VER(0x548, 0x548)];
    s8 unkB50; /* 0xB50 */
    u8 padB51[0xB54 - 0xB51];
    u32 unkB54; /* 0xB54 */
    u8 padB58[0xB59 - 0xB58];
    s8 unkB59; /* 0xB59 */
    s8 unkB5A; /* 0xB5A */
    u8 padB5B[0xB84 - 0xB5B];
    s16 unkB84; /* 0xB84 */
    s16 unkB86; /* 0xB86 */
    f32 unkB88; /* 0xB88 */
    s16 unkB8C; /* 0xB8C */
    u8 padB8E[0xB90 - 0xB8E];
    s32 unkB90; /* 0xB90 */
} ActorScript;

/* A child effect that follows an owner and plays one sound (File 2 layout), named by offset. */
typedef struct EffectChild {
    u8 pad000[0x1 - 0x0];
    s8 visible; /* 0x001 */
    u8 pad002[0x4 - 0x2];
    u8 variant; /* 0x004 */
    u8 pad005[0x8 - 0x5];
    u8 started; /* 0x008 */
    u8 sounded; /* 0x009 */
    u8 pad00A[0xB - 0xA];
    u8 initialised; /* 0x00B */
    s16 delay; /* 0x00C */
    s16 unkE; /* 0x00E */
    s16 unk10; /* 0x010 */
    s16 soundDelay; /* 0x012 */
    u8 pad014[0x24 - 0x14];
    void * target; /* 0x024 */
    void * owner; /* 0x028 */
    u8 pad02C[0x31 - 0x2C];
    u8 count; /* 0x031 */
    u8 pad032[0x38 - 0x32];
    f32 pos[3]; /* 0x038 */
    f32 followPos[3]; /* 0x044 */
    u8 pad050[0xF4 - 0x50];
    s8 unkF4[16]; /* 0x0F4 */
    u8 pad104[0x114 - 0x104];
    s16 unk114[16]; /* 0x114 */
    s32 unk134[16]; /* 0x134 */
    u8 pad174[0x23C - 0x174];
    s16 soundId; /* 0x23C */
} EffectChild;

#endif

#endif
