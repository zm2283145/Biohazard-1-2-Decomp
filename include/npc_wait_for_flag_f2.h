#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > npc_wait_for_flag_f2.h */
#ifndef NPC_WAIT_FOR_FLAG_F2_H
#define NPC_WAIT_FOR_FLAG_F2_H

#include "common.h"
#include "options.h"
#include "game.h"
#include "world_state.h"
#include "vu0.h"
#include "job.h"
#include "npc.h"
#include "enemy_f2_steps.h"
#include "object.h"
#include "item.h"
#include "motion_ref.h"
#include "row_views_f2.h"
#include "effect.h"
#include "zone.h"
#include "clearbytes.h"
#include "game_player_types.h"
#include "npc_table_and_talk_f2.h"

typedef struct {
    u8 unk0[0x54];
    u16 unk54;
    u16 unk56;
    u8 unk58[0x20];
} NpcRecordRow;

typedef struct {
    u8 unk0;
    s8 visible;         /* 0x01 */
    u8 unk2[3];
    u8 index;           /* 0x05 */
    u8 unk6[2];
    u8 act[4];          /* 0x08 */
    u8 unkC[0xBB8 - 0xC];
    u32 status;         /* 0xBB8 */
    u8 unkBBC[0xC];
    u16 npcId;          /* 0xBC8 */
    u8 unkBCA[0xFD1 - 0xBCA];
    u8 row;             /* 0xFD1 */
    u8 unkFD2;
    u8 way;             /* 0xFD3 */
    u8 wayStep;         /* 0xFD4 */
    u8 unkFD5[0x13];
    s8 unkFE8;
    u8 unkFE9[5];
    u8 step;            /* 0xFEE */
    u8 unkFEF;
    s16 unkFF0;
    s16 unkFF2;
    u8 unkFF4[0x1167 - 0xFF4];
    s8 unk1167;
    u8 unk1168[0xF];
    u8 unk1177;
} NpcWalker;

extern NpcTalkRow gNpcRecords[];
extern Vec3 D_00740CC0;

f32 Char_GetDistance(DrawObjFull *o, f32 *pos);

void Npc_WaitForFlagThenWalk(NpcWalker *o);

#endif
#endif
