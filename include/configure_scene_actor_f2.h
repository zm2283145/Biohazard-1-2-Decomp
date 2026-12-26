#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > configure_scene_actor_f2.h */
#ifndef CONFIGURE_SCENE_ACTOR_F2_H
#define CONFIGURE_SCENE_ACTOR_F2_H

#include "common.h"
#include "object.h"

/* A character of a scene. */
typedef struct {
    u8 active;          /* 0x00 */
    u8 visible;         /* 0x01 */
    u8 unk2;
    u8 kind;            /* 0x03 */
    u8 unk4[4];
    u8 act[4];          /* 0x08 */
    u8 unkC[0x1E2-0xC];
    u16 room;           /* 0x1E2 */
    u8 unk1E4[0x549-0x1E4];
    u8 form;            /* 0x549 */
    u8 unk54A[0xB50-0x54A];
    u8 unkB50;
    u8 unkB51[3];
    u8 unkB54[0x50];
    u8 unkBA4[12];
    u8 character;       /* 0xBB0 */
    u8 unkBB1[0xBC8-0xBB1];
    u16 npcModel;       /* 0xBC8 */
    u8 unkBCA[0x1100-0xBCA];
} ScenePlayer;

/* The place of a character in a scene. */
typedef struct {
    s8 state;
    s8 index;
    s8 how;
    s8 kind;
    ScenePlayer *actor;
} ScenePlace;

extern ScenePlayer gPlayers[8];
extern struct { u8 u0[0xF0]; u8 chr[8]; } gMsgWork;
extern u8 D_3618D0[];
extern u16 D_003137BC[];

void *memcpy(void *, const void *, u32);
void *memset(void *, s32, u32);
void CharModel_ClearSlot(s32, DrawObjFull*);

void configure_scene_actor(ScenePlayer *o, ScenePlace *slot, s8 kind);

#endif
#endif
