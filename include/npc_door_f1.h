#ifdef UPSTREAM_F2_PORT
/* FILE 1 ONLY | include > npc_door_f1.h */
#ifndef NPC_DOOR_F1_H
#define NPC_DOOR_F1_H

/* File 1 doorway and room-transition follow helper for NPCs. */

#include "npc.h"

s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *kind, u8 *room, u8 *bit);
s32 func_00652AC0(s32 i, s32 scenario);
s32 test_scene_route_node_edges_for_signed_byte_neighbor_candidate(s8 from, s8 id);
s32 resolve_interaction_pose_through_two_id_banks_candidate(u8 id, Character *o, f32 *pos, s32 *angle, s32 flag);
void publish_actor_transition_pair_payload_candidate(u8 id, s32 b, s32 c);
void queue_actor_control_publication_mode_candidate(Npc *n, u8 kind);
void func_00347240(f32 a, f32 *pos, u16 b);
s32 Npc_FollowThroughDoor(Npc *n);

#endif

#else
#ifndef NPC_DOOR_F1_H
#define NPC_DOOR_F1_H

/* File 1 doorway and room-transition follow helper for NPCs. */

#include "npc.h"

s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *kind, u8 *room, u8 *bit);
s32 func_00652AC0(s32 i, s32 scenario);
s32 test_scene_route_node_edges_for_signed_byte_neighbor_candidate(s8 from, s8 id);
s32 resolve_interaction_pose_through_two_id_banks_candidate(u8 id, Character *o, f32 *pos, s32 *angle, s32 flag);
void publish_actor_transition_pair_payload_candidate(u8 id, s32 b, s32 c);
void queue_actor_control_publication_mode_candidate(Npc *n, u8 kind);
void func_00347240(f32 a, f32 *pos, u16 b);
s32 Npc_FollowThroughDoor(Npc *n);

#endif

#endif
