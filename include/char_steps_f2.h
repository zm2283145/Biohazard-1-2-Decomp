/* FILE 2 ONLY | include > char_steps_f2.h */
#ifndef CHAR_STEPS_F2_H
#define CHAR_STEPS_F2_H

#include "common.h"
#include "motion_ref.h"
#include "options.h"
#include "game.h"
#include "vu0.h"
#include "actor_f2.h"
#include "item.h"
#include "player_head_look_f2.h"
#include "row_views_f2.h"

/* An NPC's record, as far as its flags. */
typedef struct {
    u8 unk0[3];
    u8 state;           /* 0x03 */
    u8 unk4[3];
    u8 flags;           /* 0x07 */
    u8 unk8[0x70];
} NpcRecordFlags;

/* What a character starts with. */
typedef struct {
    u16 item;
    u16 count;
} StartingItem;

extern DrawObjFull gPlayers[];
extern s32 D_0023BE14;
extern struct {
    u32 flags;
    u8 unk4[0x10FC];
} D_47C8E8[];    /* by player: gPlayers' flag word at 0xBB8 */
extern NpcRecordFlags D_003614F0[];
extern Vec3 gRoomGrid;
extern s8 gRoomObjectsActive;
extern StartingItem D_00730410[];    /* by character, then by NPC */
extern MotRef D_0071DEF8[];
extern MotRef D_0071DF00[];
extern u16 D_0071DEFE[];
extern u16 D_0071DF06[];
extern MotRef D_0071E000[];

void func_007133F0();
void func_007134E0();
void func_007135B0();
void Npc_EnterIdle();
void func_007131C0();
void func_00713260();
void Npc_Hide();
f32 flAbs(f32 x);
s32 world_position_to_grid_cell(s32 *out, f32 *pos);
s8 Grid_FindOccupant(s8 x, s8 y);
f32 func_0068B270(u8 idx);
s32 Char_GetItemRoom();
ItemSlot *ItemSlot_New(s8 a, u16 place, u16 id);
void Char_AddItem();
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void func_007E97D0();
void or_primary_animation_track_flags_82();
void Char_StartMotionRef(DrawObjFull *o, f32 a, f32 b, MotRef *m);
void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, u16 layer, f32 speed, s32 which);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv);
s32 Char_TakeMotionChange();
void request_random_actor_sound_variant();
void Char_SaveStart();
void Char_KnockDownF2();

void Char_TurnRootMoveToStick(Character *o);
s32 Char_StartMotionGroup20(DrawObjFull *o, s16 motion, f32 start, f32 blend);
u8 Char_AdvanceWithAimTrack(TrackedCharF2 *o, f32 speed);
void Char_StepMotionKind144(ActorF2 *o);
void Players_GiveStartItems(void);
s32 Grid_FindOccupantUnder(s8 *out, f32 *pos);
void Npc_StandByThenHide(ActorF2 *o);
void Npc_RunPhaseHandler(ActorF2 *o);
s32 Script_CallForPlayers(s32 *w);

#endif
