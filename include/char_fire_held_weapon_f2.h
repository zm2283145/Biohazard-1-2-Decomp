#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > char_fire_held_weapon_f2.h */
#ifndef CHAR_FIRE_HELD_WEAPON_F2_H
#define CHAR_FIRE_HELD_WEAPON_F2_H

#include "common.h"
#include "object.h"
#include "effect.h"
#include "vu0.h"

/* A weapon, as far as how it fires. */
typedef struct {
    u32 flags;          /* 0x00 */
    u8 unk4;
    u8 kind;            /* 0x05 */
    u8 unk6;
    u8 flash;           /* 0x07 */
    u8 unk8[0x30];
    f32 muzzle[3];      /* 0x38 */
} FireWeapon;

/* The model of an item, as far as its place. */
typedef struct {
    u8 unk0[0x1C0];
    f32 mtx[4][4];      /* 0x1C0 */
    f32 pos[3];         /* 0x200 */
} FireModel;

/* An item of the room, as far as its model. */
typedef struct {
    FireModel *model;
    u8 unk4[0x38];
} FireItem;

typedef struct {
    u8 kind;
    u8 unk1[0x43];
} FireKind;

extern FireWeapon gWeapons[];
extern FireItem D_003967EC[];
extern FireKind D_006E5945[];
extern FireKind D_00726F97[];
extern f32 D_006E6D30[][8];

s32 disabled_feature_query_zero();
void Effect_SpawnAtBoneByKind();
void Player_StartVibration(DrawObjFull *o, s32 a);
void Shot_Fire(DrawObjFull *o, Mat44 *m, f32 *pos, u8 item);
void Weapon_SelectMotionSet(DrawObjFull *o, s32 which);
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 n);
void Light_SpawnFlash();
void Effect_SpawnAtMuzzle();

void Char_FireHeldWeapon(DrawObjFull *o, u8 item);

#endif
#endif
