/* BOTH GAMES | include > game_player_f1_decls.h */
#ifndef GAME_PLAYER_F1_DECLS_H
#define GAME_PLAYER_F1_DECLS_H

#include "common.h"
#include "world_state.h"
#include "effect.h"
#include "npc.h"

void func_005A1680(Thing *o, s16 motion);
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed);
s8 tick_primary_animation_and_accumulate_root_motion_across_wrap_boundary(DrawObjFull *o, f32 speed);
void restore_model_node_track_ids_from_kind_table(Thing *o);
extern s16 gRoomItemCount[][0x1E];
extern f32 D_0023AE68[];
extern f32 D_006E6BD0[];
f32 func_3400C0(s32 angle);
f32 func_340100(s32 angle);
s16 func_00346C50(const f32 *a, const f32 *b);
extern u8 D_00477A80[][0x10E0];
void build_actor_matrix_from_deltas(Thing *t);
extern u8 D_0048C02B[];
void Npc_DeadNoop(Npc *n);
void Npc_EnterCommandStep2(Npc *n);
void Npc_InitCommandStep1(Npc *n);
void Npc64_WaitForLife(Npc *n);
void Npc_StepRestorePoseCmd(Npc *n);
void Npc64_WalkToNextRoom(Npc *n);
void Npc64_ConversationTurn(Npc *n);
void schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n);
s32 roll_relocation_timers(void);
s32 func_0069C4C0(s32 a, s32 b);
void Enemy_CopyPoseAndAdvanceStep();
s32 func_006511E0(Thing *t);
void Npc_WaitForCharacterWithin300(Thing *t);
void recompute_near_fixed_position_motion_e_state_and_stage_second_point_candidate(Thing *t);
extern u16 D_48C074[];
void flCalcTransSI();
u8 Item_FindPairAction(DrawObjFull *o, u8 *first, u8 *second);
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 slot);
void Char_StepFaceMotions(void);
s8 evaluate_render_effect_child_transform_scalar_tracks_and_camera_adjustment(Obj250L *e, void *part, s16 id, s16 arg);
extern Vec3 D_006FB840;
void Npc_WalkTo(Npc *n, f32 *pos);
extern u8 D_0023B3E8[8];
void Npc_FindWantedTarget();
extern u8 D_006E5948[];
extern u32 gGlobalFlags[];
extern void *D_0023A7A0[2]; /* per kind: the curve channels */
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);

#endif
