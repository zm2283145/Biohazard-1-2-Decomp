/* BOTH GAMES | include > player_41_f2_decls.h */
#ifndef PLAYER_41_F2_DECLS_H
#define PLAYER_41_F2_DECLS_H

#include "common.h"

void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Vec3_Sub();
s32 Grid_ShortenSegment(const f32 *from,
const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
extern u8 D_0048BF50[];

/* Two rows of four times by difficulty (offline, online), copied whole. */
typedef struct {
    s16 v[2][4];
} Times8;

extern Times8 D_0074FD60;
extern s32 gScriptCounters[];
s32 is_session_offline(void);
Obj250L *Effect_FindByKind(u8 id);
s32 Task_Free(void *t);
/* func_006F7F80's task: the effect it sinks and how. */
typedef struct {
    u8 pad0[4];
    u8 id;              /* 0x04: the kind of the effect to sink */
    u8 delay;           /* 0x05: frames before it starts (0xFF: at once, all the way) */
    u8 pad6[2];
    u8 state;           /* 0x08 */
    u8 pad9[0xC - 0x9];
    s16 timer;          /* 0x0C: frames of sinking left */
    u8 padE[0x24 - 0xE];
    Obj250L *fx;        /* 0x24 */
    u8 pad28[0x74 - 0x28];
    f32 speed;          /* 0x74: how far a frame */
} SinkTask;

extern f32 D_24923C; /* -200 / 60 */
extern DrawObjFull gPlayers[];
void PlayerFlag_Put(u32 id, s32 on, u8 player);

/* The job that fades the first effect of each kind in or out. */
typedef struct {
    u8 unk0[4];
    u8 atOnce;          /* 0x04: 1 = all in one frame */
    u8 fadeIn;          /* 0x05 */
    u8 unk6[2];
    u8 step;            /* 0x08 */
    u8 unk9[3];
    s16 timer;          /* 0x0C */
    u8 unkE[0x22];
    void *effects[16];  /* 0x30: by kind; the first 11 are used */
    f32 fade;           /* 0x70: how much a frame changes */
} FadeJob;

/* An effect, as far as its fading. */
typedef struct {
    u8 unk0[0x198];
    f32 alpha;          /* 0x198 */
    u8 unk19C[0x214 - 0x19C];
    f32 unk214;
} FadedEffect;

#endif
