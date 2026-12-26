/* FILE 2 ONLY | include > effects_of_hits_and_sprays_f2.h */
#ifndef EFFECTS_OF_HITS_AND_SPRAYS_F2_H
#define EFFECTS_OF_HITS_AND_SPRAYS_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"
#include "clearbytes.h"

typedef struct {
    s16 id[16];
    void *part[16];
} PartIds;

/* A bone to show a hit at, and how far from it. */
typedef struct {
    u8 bone;
    s8 z;
} HitBone;

/* Where five bones were, and how long until each may splash again. */
typedef struct {
    Vec3 at[5];         /* 0x00 */
    u8 unk3C[5];
    s8 wait[5];         /* 0x41 */
} SplashMarks;

/* A bone that splashes: which, how high the water stands, and how big the splash is. */
typedef struct {
    s32 bone;           /* 0x00 */
    f32 unk4;
    f32 y;              /* 0x08 */
    Vec3 size;          /* 0x0C */
} SplashingBone;

/* What a spray comes out of, as far as its number. */
typedef struct {
    u8 unk0[0x18];
    s32 unk18;
} SprayItem;

extern u16 gOptionsRoom[];
extern u8 gEffectMasks[];
extern EnemyRowByte D_0071A052[];
extern HitBone D_00728F80[][4];
extern u8 D_006DE4B7[];
extern s8 D_006D7BD0[][2];
extern SplashingBone D_0074EDA0[];    /* the five bones */
extern u8 D_0071F5D2[];

u16 random_number(s32 n);
s32 Effect_Free();
void Effect_ReleaseParts();
f32 Math_SafeSqrt(f32 x);
void *Char_Get(u8 type, u8 n);
void Effect_SpawnContactByKind();
Obj250L *Effect_Spawn();
void Effect_UpdateStandard(Obj250L *e);
void Effect_UpdateSimple();
Obj250L *Effect_SpawnStandard();
void *Effect_PlaceAtWeaponMuzzle(ActorF2 *o);
s32 Effect_SamplePartPose(Obj250L *e, void *part, s32 id);

void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(ActorF2 *o);
void Effect_SpawnTableHitWithSound();
void Effect_UpdateStepSplashes(Obj250L *e);
void Effect_UpdateHeldSpray(Obj250L *e);

#endif
