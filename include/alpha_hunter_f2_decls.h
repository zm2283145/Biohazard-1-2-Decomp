/* BOTH GAMES | include > alpha_hunter_f2_decls.h */
#ifndef ALPHA_HUNTER_F2_DECLS_H
#define ALPHA_HUNTER_F2_DECLS_H

#include "common.h"
#include "thing.h"

void Enemy_UpdateChaseGoal();

void AlphaHunter_ChangeMotion(Thing *t, s32 motion);

void AlphaHunter_ClearAim();


void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *o, u8 *counter);

void Enemy_ForgetTargets(Thing *t);

u8 *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 room, u16 variant, u16 slot);

/* What AlphaHunter_InitF2 uses. */
#include "game_enemies_alpha_hunter_types.h"
extern HunterWork *D_0023BEC0;
extern u8 D_249B38[8];                   /* the down motion by side (File 1's D_23BEB0) */
extern u8 D_249B40[8];                   /* the hidden motion by entrance (File 1's D_23BEB8) */
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void *memset(void *p, s32 c, u32 n);

#endif
