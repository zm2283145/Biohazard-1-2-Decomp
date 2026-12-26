#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > effects_weapon_hit_and_shock_f2.h */
#ifndef EFFECTS_WEAPON_HIT_AND_SHOCK_F2_H
#define EFFECTS_WEAPON_HIT_AND_SHOCK_F2_H

#include "common.h"
#include "enums/actor_type.h"
#include "contact_effects_and_flicker_f2.h"

/* How big the sparks are, by where they are. */
typedef struct {
    f32 size[11];
} ShockSizes;

/* Where the sparks are: the bone, and how many. */
typedef struct {
    s32 bone;
    s32 count;
} ShockPlace;

/* A model, as far as its bones. */
typedef struct {
    u8 unk0[0x820];
    Mat44 *world[1];
} ShockedModel;

/* An effect, as far as its size, its turn and how long it lasts. */
typedef struct {
    u8 unk0[0xC];
    s16 wait;           /* 0x0C */
    u8 unkE[0x86];
    s16 turn;           /* 0x94 */
    u8 unk96[0x1E];
    f32 scaleX;         /* 0xB4 */
    f32 scaleY;         /* 0xB8 */
    f32 scaleZ;         /* 0xBC */
    u8 unkC0[0x2C];
    f32 lasts;          /* 0xEC */
    u8 unkF0[0x14E];
    s16 flags;          /* 0x23E */
} SparkEffect;

extern s16 D_00719A70[];
extern Vec3 D_00719B00;
extern s8 D_00719D70[];
extern ShockPlace D_00719DC0[];
extern ShockSizes D_00719E20;

void Effect_SetTint(Obj250L *, f32, f32, f32);
void Light_SpawnFlashAtPos(Vec3 *pos);
void Effect_WaitThenStart(Obj250L *e);

void Effect_SpawnWeaponHit(ActorF2 *o, Mat44 *m, f32 *pos, s32 weapon);
void Effect_SpawnShockSparks(ActorF2 *o, f32 *pos);

#endif
#endif
