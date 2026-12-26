/* FILE 2 ONLY | include > players_after_update_f2.h */
#ifndef PLAYERS_AFTER_UPDATE_F2_H
#define PLAYERS_AFTER_UPDATE_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "effect.h"

extern DrawObjFull gPlayers[];
extern u16 gOptionsRoom[];
extern u8 gGamePlayerNo[];
extern s32 D_0038ADD0[];    /* of the score: how far we went */
extern s32 D_0038ADE8[];    /* frames in good health */
extern s32 D_0038ADEC[];    /* frames in caution */
extern s32 D_0038ADF0[];    /* frames in danger */
extern s32 D_0038ADF4[];    /* frames bleeding */
extern s32 D_0038ADF8[];    /* frames poisoned */

s32 is_session_offline();
void Zone_CheckFloorSwitches();
s32 is_locally_controlled_actor();
void update_held_item();
void remap_actor_substate_after_surface_type_change_candidate();
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
void Char_ResetHeadLook();
void Char_UpdateHeadLook();
void Char_UpdateFace();

void Players_AfterUpdate(void);

#endif
