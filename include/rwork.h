#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > rwork.h */
#ifndef RWORK_H
#define RWORK_H

#include "common.h"

/* One entry of a bank's table: how many scalar channels a child has. */
typedef struct ScalarEntry {
    u8 unk0[4];
    u32 count;
    u8 unk8[0x98 - 8];
} ScalarEntry;

typedef struct BankData {
    u8 unk0[0x808];
    ScalarEntry *entries;
    u8 unk80C[0x1024 - 0x80C];
    s16 map[64][16];
} BankData;

typedef struct BankRef {
    u8 unk0[0x18];
    BankData *data;
} BankRef;

/* A child record of a render work: a position at 0x24 and its scalar channels from 0x50 on. */
typedef struct RenderChild {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u8 unk4[0x20];
    f32 pos[3];
    u8 unk30[4];
    s16 unk34; /* 0x34 */
    u8 unk36[0x20 - 6];
    f32 scalar[16];
} RenderChild;

/* The record that a render work follows: a position at 0x30. */
typedef struct RenderParent {
    u8 unk0[0x30];
    f32 pos[3];
} RenderParent;

/* A render work object: up to `count` child records (the pointers start at 0x134), per-child flag bytes at 0xF4. */
typedef struct RenderWork {
    s8 active; /* 0x000 */
    s8 visible; /* 0x001 */
    u8 unk2[0x4 - 2];
    u8 unk4; /* 0x004 */
    u8 unk5[0x8 - 5];
    u8 state; /* 0x008 */
    u8 unk9; /* 0x009 */
    u8 unkA; /* 0x00A */
    u8 unkB; /* 0x00B */
    s16 unkC; /* 0x00C */
    s16 unkE; /* 0x00E */
    s16 unk10; /* 0x010 */
    s16 unk12; /* 0x012 */
    u8 unk14[0x18 - 0x14];
    void *unk18; /* 0x018 */
    struct RenderWork *next; /* 0x01C */
    u8 unk20[0x24 - 0x20];
    struct ActorD *unk24; /* 0x024 */
    struct ActorD *unk28; /* 0x028 */
    struct ActorD *owner; /* 0x02C: drawn only when its owner was */
    u8 unk30[0x31 - 0x30];
    u8 count; /* 0x031 */
    u8 unk32[0x38 - 0x32];
    f32 pos[3]; /* 0x038 */
    f32 ofs[3]; /* 0x044 */
    Mat44 mat; /* 0x050 */
    u8 unk90[0x9C - 0x90];
    s16 unk9C; /* 0x09C */
    u8 unk9E[0xB4 - 0x9E];
    f32 unkB4; /* 0x0B4 */
    f32 unkB8; /* 0x0B8 */
    f32 unkBC; /* 0x0BC */
    u8 unkC0[0xF0 - 0xC0];
    f32 unkF0; /* 0x0F0 */
    u8 unkF4[0x114 - 0xF4];
    RenderChild *list[55]; /* 0x114 */
    RenderParent *unk1F0; /* 0x1F0 */
    BankRef *unk1F4; /* 0x1F4 */
    s32 unk1F8; /* 0x1F8 */
    u8 unk1FC[0x1FF - 0x1FC];
    s8 unk1FF; /* 0x1FF */
    u32 flags; /* 0x200 */
    u16 unk204; /* 0x204 */
    u8 unk206[0x23C - 0x206];
    s16 unk23C; /* 0x23C */
    u8 unk23E[0x240 - 0x23E];
    s16 unk240; /* 0x240 */
} RenderWork;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > rwork.h */
#ifndef RWORK_H
#define RWORK_H

#include "common.h"

/* One entry of a bank's table: how many scalar channels a child has. */
typedef struct ScalarEntry {
    u8 unk0[4];
    u32 count;
    u8 unk8[0x98 - 8];
} ScalarEntry;

typedef struct BankData {
    u8 unk0[0x808];
    ScalarEntry *entries;
    u8 unk80C[0x1024 - 0x80C];
    s16 map[64][16];
} BankData;

typedef struct BankRef {
    u8 unk0[0x18];
    BankData *data;
} BankRef;

/* A child record of a render work: a position at 0x24 and its scalar channels from 0x50 on. */
typedef struct RenderChild {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u8 unk4[0x20];
    f32 pos[3];
    u8 unk30[4];
    s16 unk34; /* 0x34 */
    u8 unk36[0x20 - 6];
    f32 scalar[16];
} RenderChild;

/* The record that a render work follows: a position at 0x30. */
typedef struct RenderParent {
    u8 unk0[0x30];
    f32 pos[3];
} RenderParent;

/* A render work object: up to `count` child records (the pointers start at 0x134), per-child flag bytes at 0xF4. */
typedef struct RenderWork {
    s8 active; /* 0x000 */
    s8 visible; /* 0x001 */
    u8 unk2[0x4 - 2];
    u8 unk4; /* 0x004 */
    u8 unk5[0x8 - 5];
    u8 state; /* 0x008 */
    u8 unk9; /* 0x009 */
    u8 unkA; /* 0x00A */
    u8 unkB; /* 0x00B */
    s16 unkC; /* 0x00C */
    s16 unkE; /* 0x00E */
    s16 unk10; /* 0x010 */
    s16 unk12; /* 0x012 */
    u8 unk14[0x18 - 0x14];
    void *unk18; /* 0x018 */
    struct RenderWork *next; /* 0x01C */
    u8 unk20[0x24 - 0x20];
    struct ActorD *unk24; /* 0x024 */
    struct ActorD *unk28; /* 0x028 */
    struct ActorD *owner; /* 0x02C: drawn only when its owner was */
    u8 unk30[0x31 - 0x30];
    u8 count; /* 0x031 */
    u8 unk32[0x38 - 0x32];
    f32 pos[3]; /* 0x038 */
    f32 ofs[3]; /* 0x044 */
    Mat44 mat; /* 0x050 */
    u8 unk90[0x9C - 0x90];
    s16 unk9C; /* 0x09C */
    u8 unk9E[0xB4 - 0x9E];
    f32 unkB4; /* 0x0B4 */
    f32 unkB8; /* 0x0B8 */
    f32 unkBC; /* 0x0BC */
    u8 unkC0[0xF0 - 0xC0];
    f32 unkF0; /* 0x0F0 */
    u8 unkF4[0x114 - 0xF4];
    RenderChild *list[55]; /* 0x114 */
    RenderParent *unk1F0; /* 0x1F0 */
    BankRef *unk1F4; /* 0x1F4 */
    s32 unk1F8; /* 0x1F8 */
    u8 unk1FC[0x1FF - 0x1FC];
    s8 unk1FF; /* 0x1FF */
    u32 flags; /* 0x200 */
    u16 unk204; /* 0x204 */
    u8 unk206[0x23C - 0x206];
    s16 unk23C; /* 0x23C */
    u8 unk23E[0x240 - 0x23E];
    s16 unk240; /* 0x240 */
} RenderWork;

#endif

#else
#ifndef RWORK_H
#define RWORK_H

#include "common.h"

/* One entry of a bank's table: how many scalar channels a child has. */
typedef struct ScalarEntry {
    u8 unk0[4];
    u32 count;
    u8 unk8[0x98 - 8];
} ScalarEntry;

typedef struct BankData {
    u8 unk0[0x808];
    ScalarEntry *entries;
    u8 unk80C[0x1024 - 0x80C];
    s16 map[64][16];
} BankData;

typedef struct BankRef {
    u8 unk0[0x18];
    BankData *data;
} BankRef;

/* A child record of a render work: a position at 0x24 and its scalar channels from 0x50 on. */
typedef struct RenderChild {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u8 unk4[0x20];
    f32 pos[3];
    u8 unk30[4];
    s16 unk34; /* 0x34 */
    u8 unk36[0x20 - 6];
    f32 scalar[16];
} RenderChild;

/* The record that a render work follows: a position at 0x30. */
typedef struct RenderParent {
    u8 unk0[0x30];
    f32 pos[3];
} RenderParent;

/* A render work object: up to `count` child records (the pointers start at 0x134), per-child flag bytes at 0xF4. */
typedef struct RenderWork {
    s8 active; /* 0x000 */
    s8 visible; /* 0x001 */
    u8 unk2[0x4 - 2];
    u8 unk4; /* 0x004 */
    u8 unk5[0x8 - 5];
    u8 state; /* 0x008 */
    u8 unk9; /* 0x009 */
    u8 unkA; /* 0x00A */
    u8 unkB; /* 0x00B */
    s16 unkC; /* 0x00C */
    s16 unkE; /* 0x00E */
    s16 unk10; /* 0x010 */
    s16 unk12; /* 0x012 */
    u8 unk14[0x18 - 0x14];
    void *unk18; /* 0x018 */
    struct RenderWork *next; /* 0x01C */
    u8 unk20[0x24 - 0x20];
    struct ActorD *unk24; /* 0x024 */
    struct ActorD *unk28; /* 0x028 */
    struct ActorD *owner; /* 0x02C: drawn only when its owner was */
    u8 unk30[0x31 - 0x30];
    u8 count; /* 0x031 */
    u8 unk32[0x38 - 0x32];
    f32 pos[3]; /* 0x038 */
    f32 ofs[3]; /* 0x044 */
    Mat44 mat; /* 0x050 */
    u8 unk90[0x9C - 0x90];
    s16 unk9C; /* 0x09C */
    u8 unk9E[0xB4 - 0x9E];
    f32 unkB4; /* 0x0B4 */
    f32 unkB8; /* 0x0B8 */
    f32 unkBC; /* 0x0BC */
    u8 unkC0[0xF0 - 0xC0];
    f32 unkF0; /* 0x0F0 */
    u8 unkF4[0x114 - 0xF4];
    RenderChild *list[55]; /* 0x114 */
    RenderParent *unk1F0; /* 0x1F0 */
    BankRef *unk1F4; /* 0x1F4 */
    s32 unk1F8; /* 0x1F8 */
    u8 unk1FC[0x1FF - 0x1FC];
    s8 unk1FF; /* 0x1FF */
    u32 flags; /* 0x200 */
    u16 unk204; /* 0x204 */
    u8 unk206[0x23C - 0x206];
    s16 unk23C; /* 0x23C */
    u8 unk23E[0x240 - 0x23E];
    s16 unk240; /* 0x240 */
} RenderWork;

#endif

#endif
