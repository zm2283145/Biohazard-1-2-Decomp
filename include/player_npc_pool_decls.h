/* BOTH GAMES | include > player_npc_pool_decls.h */
#ifndef PLAYER_NPC_POOL_DECLS_H
#define PLAYER_NPC_POOL_DECLS_H

#include "common.h"
#include "npc.h"

extern Npc *D_00386BA0[10]; /* the free ones */
extern Npc *D_0023BE00; /* the list's last */
extern Npc *gNpcList; /* the list */
extern s32 D_006E2480[];
extern s32 D_006E7C30[];
extern f32 **D_006E7C50[];
extern u8 D_003F3090[][0x1468]; /* the NPC models */
s32 ItemSlot_TestFlags(u8 i, s32 mask);
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
s32 Character_LoadDataBlock();
void Npc64_Update(Npc *n);
void Npc65_Update(Npc *n);
void Npc67_Update(Npc *n);
void NpcCB_Update(Npc *n);
void NpcCE_Update(Npc *n);
void Character_TurnSphereCentre(DrawObjFull *o);
s32 apply_nonlocal_class_one_actor_position_correction_until_D90_expires_candidate(Npc *n);
void Character_TurnSphereCentre();
#ifdef VERSION_F2
/* File 2 keeps a room number per object, takes a second kind of floor trigger and a third floor argument */
extern s16 D_0023BF0C;
void func_0068AF40(s8 enter, s8 leave, s32 who);
/* File 2's twins of these keep their address names */
s32 Grid_FindOccupantUnder(s8 *area, f32 *pos);
f32 func_0068B270(u8 floor);
#endif
typedef struct {
    u8 unk0[2];
    u8 shared;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u16 hp;
    f32 scale;
    f32 unkC;
    u8 unk10[4];
} NpcModelInfo;
typedef struct {
    s8 v;
    u8 pad[0x77];
} NpcPlaceS8;
typedef struct {
    f32 v[3];
    u8 pad[0x6C];
} NpcPlaceVec;
typedef struct {
    u16 v;
    u8 pad[0x76];
} NpcPlaceU16;
typedef struct {
    u8 v;
    u8 pad[0x77];
} NpcPlaceU8;
typedef struct {
    s32 v;
    u8 pad[0x74];
} NpcPlaceS32;
extern NpcModelInfo gNpcModelTable[];
extern NpcPlaceS8 D_003614F1[0x40]; /* .scenario */
extern NpcPlaceVec D_003614F8[0x40]; /* .pos */
extern NpcPlaceU16 D_00361504[0x40]; /* .heading */
extern NpcPlaceU8 D_0036150E[0x40]; /* .state */
extern NpcPlaceS32 D_00361518[0x40]; /* .unk28 */

#endif
