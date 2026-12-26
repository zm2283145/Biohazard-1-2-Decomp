/* FILE 2 ONLY | include > effect_followers_f2.h */
#ifndef EFFECT_FOLLOWERS_F2_H
#define EFFECT_FOLLOWERS_F2_H

#include "common.h"
#include "object.h"
#include "effect.h"
#include "actor_f2.h"
#include "player_head_look_f2.h"

/* A thing in a character's hand: where it is. */
typedef struct {
    u8 unk0[0x1C0];
    f32 mtx[16];        /* 0x1C0 */
    f32 pos[3];         /* 0x200 */
} HeldThing;

/* By held item: the thing in the hand, or NULL. */
typedef struct {
    HeldThing *model;
    u8 unk4[0x3C - 4];
} HandThingRow;

/* A weapon's row of gWeapons: where its muzzle is, in the weapon's own space. */
typedef struct {
    u8 unk0[0x38];
    f32 muzzle[3];      /* 0x38 */
} WeaponMuzzle;

extern HandThingRow D_003967EC[];
extern WeaponMuzzle gWeapons[];
extern s32 D_24A5E0[2];                 /* the bones two followers stay on */

void Effect_LinkTurnedToActor();
void clear_pose_work_active_and_render_flags_then_return_pool_record();
Obj250L *Effect_Spawn();
void Effect_UpdateSimple();
void Mtx_RotAngles();

void Shot_LinkEffectUntilHit(ActorF2 *o);
void *Effect_PlaceAtWeaponMuzzle(ActorF2 *o);
void Effect_SpawnAboveActor(ActorF2 *o);
void Effect_FollowTargetBone(ActorF2 *o);

#endif
