/* FILE 2 ONLY | include > effect_spawns_by_kind_f2.h */
#ifndef EFFECT_SPAWNS_BY_KIND_F2_H
#define EFFECT_SPAWNS_BY_KIND_F2_H

#include "common.h"
#include "vu0.h"
#include "actor_f2.h"
#include "effect.h"

/* A light, as far as its two colours. */
typedef struct {
    f32 unk0;
    f32 colA[3];        /* 0x04 */
    u8 unk10[0x14];
    f32 colB[3];        /* 0x24 */
    u8 unk30[0x38];
} PulseLight;

/* A colour. */
typedef struct {
    f32 v[3];
} GlintTint;

extern u8 D_0048C026[];
extern u8 D_00717B70[];    /* by effect: its row, 0xFF for none */
extern u8 D_00717AB8[];    /* by row: the effect's id */
extern Vec3 D_00717AD0[];    /* by row: from the bone */
extern u8 D_00363950[];
extern s8 D_4912C8[];
extern u8 D_3B31F5[];
extern s8 D_3134E4[];    /* by character: the frame of its pulse */
extern s8 D_3134E8[];    /* by character: the colour */
extern PulseLight D_003060D8;
extern Vec3 D_0072DB00[];    /* by pulse: how much brighter */

u16 random_number(s32 n);
void func_003404F0();
s32 get_session_mode_byte();
Obj250L *Effect_AllocForId();
void func_00561240();
void func_00341EB0();
void Mtx_RotAngles();
s32 calculate_turn16_xz_bearing_transformed();
void flSetRenderState();
void *memcpy(void *d, const void *s, u32 n);
Obj250L *Effect_Spawn();
void Effect_UpdateDelayed();
void Effect_SetTint(Obj250L *p, f32 r, f32 g, f32 b);

void Effect_SpawnAtBoneByKind(void *owner, Mat44 *m, s32 kindIn);
void Effect_SpawnTintedGlintInTurn(Vec3 *at, s16 *turn, GlintTint *c);
void Char_SetPulseLight(ActorF2 *o);

#endif
