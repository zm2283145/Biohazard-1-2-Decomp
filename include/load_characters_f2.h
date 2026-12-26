/* FILE 2 ONLY | include > load_characters_f2.h */
#ifndef LOAD_CHARACTERS_F2_H
#define LOAD_CHARACTERS_F2_H

#include "common.h"
#include "object.h"

extern DrawObjFull gPlayers[];
extern s32 D_0023BE14;

void CharModel_EnsureSlot(s32 slot, DrawObjFull *o);
s32 Character_LoadDataBlock(DrawObjFull *o, s8 table, s32 index);
void func_00347580();
void flCompact(void);
void load_common_player_motion_once(void);
void load_npc_motion_table_if_allowed(u8 id);
void load_scenario_effects(void);
void load_room_object_textures(u16 room);
void load_object_model_with_pictures(u8 n);
void Scenario_LoadCharacterModels(void);

#endif
