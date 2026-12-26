#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > game_rooms_decls.h */
#ifndef GAME_ROOMS_DECLS_H
#define GAME_ROOMS_DECLS_H

#include "common.h"
#include "enemy.h"

s32 Coll_CellQuarter(const f32 *p);
s32 Coll_IsOverGrid0(const f32 *p);
s32 EnemySet_RunRouteWork(void *a, void *b, u8 kind, u8 mode);
s8 Nav_RandomNeighbour(f32 *out, const f32 *pos, s8 from, s32 limit);
s32 Record_AdvanceWorkTimer(u8 *owner, u8 *work);
void Scenario_PlaySoundAtPosition(f32 *pos, u8 slot, u16 extra);
s32 func_005A1250(void);
void Play_DoNothingEachFrame(void);
s8 Nav_NextPointInSightNoArg(u8 *o, f32 *out, f32 *a, f32 *b);
void Switch_RestartCurve(u8 i);
void Switch_StartCurveNumber(u8 v, u8 i);
void start_switch_motion_1d(u8 n);
void start_switch_motion_c(u8 n);
void Switch_RunMotion(u8 i);
void write_record2a_and_optionally_send(EnemySet *rec, u8 value);
extern s8 D_006D71B0[];
extern s8 D_006D71C0[];
extern u32 D_0048AD94[];
s8 Room_NextRoomOnRoute(s8 from, s8 to, s8 *next);
s32 Route_Word3BitSet(u16 row, u8 bit);
s32 Route_Word0BitSet(u16 row, u8 bit);
s32 get_enemy_type_route_value(EnemySet *e);
void Switch_HoldCounter(u8 id, u8 edge, s32 value);
s32 service_record_route_substates_waits_point_progress_and_pose_transitions(void *a, void *b);
extern u8 D_006ED800[];
s32 advance_record_route_work_phase_and_select_next_segment_candidate(void *a, void *b);
void write_record_position_flag(EnemySet *rec, f32 *pos, u8 value);
void EnemySet_SetByte40AndSend(EnemySet *rec, u8 value);
void write_record_position_flags(EnemySet *rec, f32 *pos, u8 a, u8 b);
u16 lookup_halfword_from_one_two_matching(s8 type, s16 room);

#endif
#else
/* BOTH GAMES | include > game_rooms_decls.h */
#ifndef GAME_ROOMS_DECLS_H
#define GAME_ROOMS_DECLS_H

#include "common.h"
#include "enemy.h"

s32 Coll_CellQuarter(const f32 *p);
s32 Coll_IsOverGrid0(const f32 *p);
s32 EnemySet_RunRouteWork(void *a, void *b, u8 kind, u8 mode);
s8 Nav_RandomNeighbour(f32 *out, const f32 *pos, s8 from, s32 limit);
s32 Record_AdvanceWorkTimer(u8 *owner, u8 *work);
void request_position_sound_with_scenario_slot_byte_or_event_half_candidate(f32 *pos, u8 slot, u16 extra);
s32 func_005A1250(void);
void func_00602160(void);
s8 resolve_actor_route_goal_with_trace(u8 *o, f32 *out, f32 *a, f32 *b);
void restart_current_scene_program_curve_group_at_existing_cursor_candidate(u8 i);
void restart_scene_slot_curve_from_direct_remap_selector_candidate(u8 v, u8 i);
void start_switch_anim_1d(u8 n);
void start_switch_anim_c(u8 n);
void tick_scene_slot_matrix_curve_and_scheduled_position_sound_candidate(u8 i);
void write_record2a_and_optionally_send(EnemySet *rec, u8 value);
extern s8 D_006D71B0[];
extern s8 D_006D71C0[];
extern u32 D_0048AD94[];
s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 from, s8 to, s8 *next);
s32 test_route_edge_bit_in_node_halfword_offset_six_candidate(u16 row, u8 bit);
s32 test_route_edge_bit_in_node_halfword_offset_zero_candidate(u16 row, u8 bit);
s32 get_enemy_type_route_value(EnemySet *e);
void Switch_HoldCounter(u8 id, u8 edge, s32 value);
s32 service_record_route_substates_waits_point_progress_and_pose_transitions(void *a, void *b);
extern u8 D_006ED800[];
s32 advance_record_route_work_phase_and_select_next_segment_candidate(void *a, void *b);
void write_record_position_flag(EnemySet *rec, f32 *pos, u8 value);
void write_record40_and_optionally_send_type39_event_candidate(EnemySet *rec, u8 value);
void write_record_position_flags(EnemySet *rec, f32 *pos, u8 a, u8 b);
u16 lookup_halfword_from_one_two_matching(s8 type, s16 room);

#endif
#endif
