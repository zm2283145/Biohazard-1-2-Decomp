/* BOTH GAMES | include > game_effects_decls.h */
#ifndef GAME_EFFECTS_DECLS_H
#define GAME_EFFECTS_DECLS_H

#include "common.h"
#include "object.h"
#include "thing.h"
#include "actor_f2.h"
#include "effect.h"

void Effect_SetTint(Obj250L *p, f32 r, f32 g, f32 b);
void Effect_ShowFromMask(Obj250L *p);
void Effect_SpawnInZone(const f32 *at);
void Effect_SpawnPlayerFollowers(DrawObjFull *player);
void Effect_StartOwnerEffect(void *owner, s32 mode);
void Effect_UpdateThenFadeOnEventFlag(Obj250L *e);
void Effect_UpdateTrailAfterParent(Obj250L *e);
void Effect_WaitThenStart(Obj250L *e);
void func_0068FCB0(Actor *a, s32 flags);
void request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(Thing *t, s32 a, s32 b);

extern s8 D_3134E4[];
extern u8 D_3134E8[];
extern Vec3 *D_24A3C8[2];
extern u8 D_24A3D0[8];
extern f32 D_006D5720[];        /* per character: two heights */
extern f32 D_0070E4C0[4];
Obj250L *Effect_SpawnSurfaceEffect(DrawObjFull *owner, s32 kind, f32 *ofs);
extern Vec3 D_0074E490[];
extern s32 D_0074E4C0[];
extern Vec3 *D_0074E570[];
extern s16 D_24A3D8[4];
extern u8 D_24A3E0[8];
extern void (*jtbl_006D81B8[])(Thing *t);
extern void (*jtbl_006D5BE8[])(Thing *t);
extern u32 gGlobalFlags[];        /* flags */
extern s8 D_006D8190[];         /* per room: the height of the effect that follows its owner (0: none) */
extern f32 D_00239D44;
extern s32 D_006D81E0[];
extern void *D_006D81E4[];
extern f32 D_00239DA4;
s32 Char_PoisonGivesOffEffect(DrawObjFull *o);
void request_class0_actor_sound(DrawObjFull *o, s32 a);
extern Vec3 D_006D81C8;
extern Vec3 D_0071A340; /* File 2's copy of D_006D81C8 */
extern void (*jtbl_0071A330[])(Obj250L *e); /* File 2: func_005BD7D0's steps */
extern u8 D_006DE490[];
extern f32 D_00239DB0;
extern u8 D_003639B0[];
extern s8 D_00363BB0[];
extern f32 D_0048BE14[4];
extern u8 *D_0036396C[];        /* match: one pointer; declared as an array so it is not gp-addressed */
extern s8 D_0023A940[VER(4, 6)][2];     /* per kind: its first SplashBone, how many */
extern f32 D_006D8580[][3];
extern u16 D_0048AEAA[];
extern u8 D_006DE4B6[];
extern u8 D_006DE4B3[];

#ifdef VERSION_F2
void func_005BD7D0(Obj250L *e);   /* the owner effect's step (File 1: Effect_RunOwnerEffectStep) */
#endif

#endif
