/* BOTH GAMES | game > other characters > scripted jobs > scripted_jobs.c */
/* The room's NPCs (survivors and such): 0x1170-byte objects from the pool D_003E8230, placed
   from the 64 NPC records D_003614F0. */

#define D_0023AE88_IS_ARRAY
#define ROOM_ENTITY_ID_IS_INT
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"
#include "thing.h"
#ifndef VERSION_F2
#include "npc_door_f1.h"
#endif

typedef struct {
    u8 active;          /* 0x00 */
    u8 scenario;        /* 0x01 */
    u8 unk2[2];
    u16 model;          /* 0x04: its NPC model (D_006E2490) */
    u8 mark;            /* 0x06: put a map mark on it */
    u8 flags;           /* 0x07: 1 placed, 8 ..., 0x10 ... */
    f32 pos[3];         /* 0x08 */
    u16 heading;        /* 0x14 */
    u16 hp;             /* 0x16 */
    u8 unk18[0x1E - 0x18];
    u8 state;           /* 0x1E: 1, 2 ... */
    s8 only;            /* 0x1F: only in this random variant (+1; 0: always) */
    u8 unk20;
    u8 unk21;           /* 0x21 */
    u16 flags2;         /* 0x22: 0x10 ..., 0x20 ... */
    s8 unk24;           /* 0x24 */
    u8 unk25[3];
    s32 unk28;          /* 0x28 */
    u8 unk2C[4];
    s32 unk30;          /* 0x30 */
    s8 variant;         /* 0x34 */
    u8 unk35[3];
    s32 unk38[3];       /* 0x38 */
    u8 unk44[4];
    u8 unk48[4];        /* 0x48 */
    u8 unk4C[4];        /* 0x4C */
    u8 item;            /* 0x50: the item it holds */
    u8 unk51[0x78 - 0x51];
} NpcRecord;            /* 0x78 */

/* An NPC's turn in a conversation (at 0x10A4). */
typedef struct {
    s8 state;           /* 0x0 */
    u8 unk1[7];
    s16 timer;          /* 0x8 */
    u8 unkA[2];
    s16 wait;           /* 0xC */
} NpcCycle;

typedef struct {
    Vec3 p[3];
} NpcSpots;

/* Unless held (0xBA0 & 0x80000): its mode 0xFB7 becomes m (restarting its actions if it changes),
   and it's shown. */
#define NPC_MODE(n, m)                      \
    if (!((n)->unkBA0 & 0x80000)) {         \
        if ((n)->unkFB7 != (m)) {           \
            (n)->act[0] = 0;                \
            (n)->act[1] = 0;                \
            (n)->act[2] = 0;                \
            (n)->act[3] = 0;                \
            (n)->unkFB8[0] = 0;             \
        }                                   \
        (n)->unkFB7 = (m);                  \
        (n)->visible = 1;                   \
    }

#define NPC_WAKE(n) NPC_MODE(n, 0)

extern NpcRecord D_003614F0[0x40];
extern DrawObjFull D_00476DD0[];
extern u32 D_0048AD90[];
extern NpcSpots D_006FB650;     /* the spots Npc_IsNearSpot checks */
void dispatch_actor_eight_command_states_and_run_common_post_steps_candidate(Npc *n);

/* The NPCs' update: by state, then the common parts. */
s32 is_session_submode_1_or_2(void);

s32 test_registry_entity_owned_by_current_local_actor(s32 a, s32 slot);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, s32 a);
void advance_actor_phase_1150_and_clear_fd0_fd2_fd3(Npc *n);
f32 Char_GetDistance(Npc *n, f32 *pos);
s32 test_script_position_or_global_flag8_without_flag20000_candidate(Npc *n);
void steer_actor_toward_indexed_fixed_script_position_candidate(Npc *n, s32 a);
void start_scripted_motion(Npc *n, s32 a);
s32 test_near_script_position(Npc *n);
s32 test_actor_within_20_of_script_position_1124_candidate(Npc *n, s32 a);
s32 test_actor_signed_fcc_equals_zero(Npc *n);
s32 test_script_position_or_global_flag20000_candidate(Npc *n);
void tail_follow_script_roster_target_6bcba0(Npc *n);
s32 complete_script_phase_near_fixed_position_or_publish_when_bit8_clear_candidate(Npc *n);
s32 test_active_roster_record_id_one_in_same_room_without_ba0_1f0_candidate(Npc *n);
void EvFlag_PutAsOurs(s32 a, s32 b);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

/* The next point on the way from b to a through the room's route nodes (navnodes.c). */
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b);

void service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Npc *n);
void initialize_actor_command_state_one_and_mark_slot_record_candidate(Npc *n);
void admit_and_publish_actor_command_state_two_then_route_motion_candidate(Npc *n);
void set_actor_selector_32_ff_and_tail_enter_command_625930_candidate(Npc *n);
void tail_enter_actor_command_625c50_candidate(Npc *n);
void tail_enter_actor_command_625670_candidate(Npc *n);
void tail_route_actor_motion_from_field_10a4_candidate(Npc *n);
void actor_command_state_four_noop(Npc *n);
void classify_actor_command_admission_or_tick_6bc590_candidate(Npc *n);
void tick_actor_saved_transform_restore_sequence_candidate(Npc *n);
void tick_actor_route_endpoint_and_room_transfer_sequence_candidate(Npc *n);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *n);
void publish_zero_actor_transition_payload_candidate(u8 slot);

/* Starts NPC n's next step: unkFD0 cleared, the step count up. */
void advance_actor_phase_1150_and_clear_fd0_fd2_fd3(Npc *n) {
    n->unkFD0[0] = 0;
    n->unk1150++;
    n->unkFD0[2] = 0;
    n->unkFD0[3] = 0;
}
void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *b);
s32 Npc_GetLifeState(Npc *n);

/* Whether the NPC is within 170 of spot i. */
s32 Npc_IsNearSpot(Npc *n, s32 i) {
    NpcSpots t = D_006FB650;

    return 170.0f > Char_GetDistance(n, &t.p[i].x);
}
void Npc_SetState(Npc *n, s8 s);
void func_005F3C90(Npc *n);
void queue_actor_control_publication_mode_candidate(Npc *n, u8 kind);

/* NOT USED BY FILE 2: its own is in game/other_characters/scripted_jobs/scripted_jobs_3_f2.c. */
/* Whether it has a player to follow: online only for its owner (test_registry_entity_owned_by_current_local_actor), it looks
   (func_005F3C90) every 8 frames and takes the one found. */
s32 refresh_script_target_from_625230_with_eight_tick_change_cooldown_candidate(Npc *n) {
    s32 p;

    if (test_registry_entity_owned_by_current_local_actor(1, n->slot)) {
        if (n->unkFCA == 0) {
            n->unkFCD = 4;
            func_005F3C90(n);
            if (n->unk1024 == NULL) {
                p = 0;
                NPC_WAKE(n);
            } else {
                p = n->unk1024->kind + 1;
            }
            if (p != n->unk1020) {
                n->unk1020 = p;
                queue_actor_control_publication_mode_candidate(n, 3);
                n->unkFCA = 8;
            }
            if (p == 0) {
                return 0;
            }
        } else {
            n->unkFCA--;
            return 0;
        }
    } else if (n->unk1020 == 0) {
        NPC_WAKE(n);
        return 0;
    }
    return 1;
}

/* The player it follows (0x1020, 1-based; 0 none): while held (0xBA0 & 0x80000) the one holding
   it (0xC66), else it lets go of one that's down (0xBA0 & 0x1E0) unless refresh_script_target_from_625230_with_eight_tick_change_cooldown_candidate says. */
u8 Npc_GetFollowedPlayer(Npc *n) {
    u8 i;

    if (n->unkBA0 & 0x80000) {
        s32 v = (u16)n->unkC66 + 1;

        if (n->unk1020 == v) {
            return n->unk1020;
        }
        n->unk1020 = v;
    } else {
        i = n->unk1020 & 0xFF;
        if (n->unk1020 == 0) {
            if (!refresh_script_target_from_625230_with_eight_tick_change_cooldown_candidate(n)) {
                NPC_WAKE(n);
                n->unk1020 = 0;
            }
        } else if ((D_00476DD0[i - 1].unkBA0 & 0x1E0) && !refresh_script_target_from_625230_with_eight_tick_change_cooldown_candidate(n)) {
            NPC_WAKE(n);
            n->unk1020 = 0;
        }
    }
    return n->unk1020;
}

/* Lets go of its player once they're in different rooms; always 1. */
s32 clear_script_roster_selector_on_room_mismatch_and_return_one_candidate(Npc *n) {
    DrawObjFull *p = &D_00476DD0[n->unk1020 - 1];

    if (n->unk1E2 != p->unk1E2) {
        NPC_WAKE(n);
        n->unk1020 = 0;
    }
    return 1;
}

/* Always 1 (a byte tested against 0x20000000). */
s32 test_unsigned_target_byte_54f_against_unreachable_mask_and_return_one(Npc *n, DrawObjFull *p) {
    return !(p->unk54F & 0x20000000);
}

/* Stops following (telling the others if it's ours) and isn't held any more. */
void Npc_StopFollowing(Npc *n) {
    if (test_registry_entity_owned_by_current_local_actor(1, n->slot)) {
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 3);
    }
#ifdef VERSION_F2
    FIELD(n, u8, 0x103E) = 0;
    n->unkBA0 &= ~0x8000000;
#else
    n->unk1020 = 0;
    n->unkBA0 &= ~0x80000;
#endif
}

/* Walking up to player p: aims at where they stand (or, past a wall or with the 0x78th part
   flag, Nav_NextPoint's way round), and stops within 100 or blocked. */
void Npc_WalkToPlayer(Npc *n, DrawObjFull *p) {
    s32 hit;

    switch ((u8)n->unkFD0[3]) {
    case 0:
        *(Vec3 *)n->unkFDC = *(Vec3 *)p->unk38;
        if (Coll_IsBlockedOnGrid0(n->unk38, n->unkFDC, 0x4FFFF, 0, &hit) != 1 && !(n->unkF4[0x16C - 0xF4] & 1)) {
            break;
        }
        n->unkFD0[3] = 1;
        Nav_NextPoint(n->unkFDC, n->unkFDC, n->unk38);
    case 1:
        if (Coll_IsBlockedOnGrid0(n->unk38, n->unkFDC, 0x4FFFF, 0, &hit) == 1 || (n->unkF4[0x16C - 0xF4] & 1)) {
            n->unkFD0[3] = 0;
        }
        if (Char_GetDistance(n, n->unkFDC) < 100.0f) {
            n->unkFD0[3] = 0;
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/other_characters/scripted_jobs/scripted_jobs_3_f2.c. */
/* Walking to `to`: as Npc_WalkToPlayer, stopping within 50. */
void Npc_WalkTo(Npc *n, f32 *to) {
    s32 hit;

    switch ((u8)n->unkFD0[3]) {
    case 0:
        *(Vec3 *)n->unkFDC = *(Vec3 *)to;
        if (Coll_IsBlockedOnGrid0(n->unk38, to, 0x4FFFF, 0, &hit) != 1 && !(n->unkF4[0x16C - 0xF4] & 1)) {
            break;
        }
        n->unkFD0[3] = 1;
        Nav_NextPoint(n->unkFDC, to, n->unk38);
    case 1:
        if (Coll_IsBlockedOnGrid0(n->unk38, n->unkFDC, 0x4FFFF, 0, &hit) == 1 || (n->unkF4[0x16C - 0xF4] & 1)) {
            n->unkFD0[3] = 0;
        }
        if (Char_GetDistance(n, n->unkFDC) < 50.0f) {
            n->unkFD0[3] = 0;
        }
        break;
    }
}

/* Follows the tracked player into a door or room transition, or walks to the nearer side of the doorway. */
#ifndef VERSION_F2
s32 Npc_FollowThroughDoor(Npc *n) {
    u8 kind;
    u8 room;
    u8 bit;
    s32 angle1;
    s32 angle2;
    Vec3 p1;
    Vec3 p2;
    Character *p;

    kind = 0;
    p = &D_00476DD0[n->followedPlayer - 1];
    n->doorTarget = *(u8 *)&p->doorId;
    if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(n->doorTarget, &kind, &room, &bit) == 1) {
        if (kind != 0) {
            if (func_00652AC0(n->slot, room) >= 0 &&
                test_scene_route_node_edges_for_signed_byte_neighbor_candidate((s8)n->room, (s8)n->doorTarget) == 1) {
                n->state = 6;
                n->noHitTimer = 0xFF;
                *(Vec3 *)n->walkGoal = *(Vec3 *)p->pos;
                resolve_interaction_pose_through_two_id_banks_candidate(n->doorTarget, (Character *)n, n->walkGoal,
                    &angle1, 0);
                n->walkHeading = angle1;
                if (kind != 0) {
                    publish_actor_transition_pair_payload_candidate((s32)n->slot, room, 0);
                }
                if (n->way != 1) {
                    NPC_MODE(n, 1);
                    queue_actor_control_publication_mode_candidate(n, 1);
                }
                n->status &= ~0x80000;
                return 1;
            }
        } else {
            /* match: integer field address keeps doorSide in a saved register across the two pose lookups. */
            *(Vec3 *)n->walkGoal = *(Vec3 *)p->pos;
            resolve_interaction_pose_through_two_id_banks_candidate((s32)n->doorTarget, (Character *)n, n->walkGoal,
                &angle2, *(u8 *)((s32)p + (s32)&((Character *)0)->doorSide));
            n->walkHeading = angle2;
            p1 = *(Vec3 *)p->pos;
            resolve_interaction_pose_through_two_id_banks_candidate((s32)n->doorTarget, (Character *)n, &p1.x, &angle2,
                *(u8 *)((s32)p + (s32)&((Character *)0)->doorSide));
            p2 = p1;
            func_00347240(160.0f, &p2.x, n->walkHeading);
            if (Char_GetDistance(n, &p1.x) < Char_GetDistance(n, &p2.x)) {
                *(Vec3 *)n->walkGoal = p1;
                n->walkHeading = angle2;
            } else {
                queue_actor_control_publication_mode_candidate(n, 1);
                n->state = 6;
                n->lookWait2 = 0;
                n->status &= ~0x1000000;
                n->noHitTimer = 0xFF;
                return 1;
            }
            if (n->way != 1) {
                NPC_MODE(n, 1);
                queue_actor_control_publication_mode_candidate(n, 1);
            }
            n->status &= ~0x80000;
            return 1;
        }
    }
    return 0;
}
#endif

/* Following its player (0x1020): stays put near (100), walks up (Npc_WalkToPlayer) further away,
   and gives up past 300. */
void Npc_FollowPlayer(Npc *n) {
    DrawObjFull *p;
    f32 d;

    n->unkFD8 = 300.0f;
    if (Npc_GetFollowedPlayer(n)) {
        p = &D_00476DD0[n->unk1020 - 1];
        if (clear_script_roster_selector_on_room_mismatch_and_return_one_candidate(n) && test_unsigned_target_byte_54f_against_unreachable_mask_and_return_one(n, p)) {
            d = Char_GetDistance(n, p->unk38);
            if (d > 300.0f) {
                Npc_StopFollowing(n);
                NPC_WAKE(n);
            } else if (!(p->unkBA0 & 0x10000) || !Npc_FollowThroughDoor(n)) {
                if (d > 100.0f) {
                    NPC_MODE(n, 1);
                    Npc_WalkToPlayer(n, p);
                    return;
                }
                NPC_WAKE(n);
            }
        }
    }
}

/* An NPC's scripted job (0x1150): each step calls advance_actor_phase_1150_and_clear_fd0_fd2_fd3 once it's done. */
void tick_actor_sixteen_phase_fixed_position_command_script_candidate(Npc *n) {
    switch (n->unk1150) {
    case 0:
        Npc_FollowPlayer(n);
        if (Npc_IsNearSpot(n, 0)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
            return;
        }
        break;
    case 1:
        Npc_FollowPlayer(n);
        if (test_script_position_or_global_flag8_without_flag20000_candidate(n)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 2:
        steer_actor_toward_indexed_fixed_script_position_candidate(n, 0);
        if (test_near_script_position(n)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        } else if (test_actor_within_20_of_script_position_1124_candidate(n, 0)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 3:
        start_scripted_motion(n, 0);
        if (test_near_script_position(n)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        } else if (test_actor_signed_fcc_equals_zero(n)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 4:
        NPC_WAKE(n);
        if (test_script_position_or_global_flag20000_candidate(n)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 5:
        tail_follow_script_roster_target_6bcba0(n);
        if (complete_script_phase_near_fixed_position_or_publish_when_bit8_clear_candidate(n)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 6:
        steer_actor_toward_indexed_fixed_script_position_candidate(n, 1);
        if (!(D_0048AFB0[5][0] & 8)) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        } else if (test_actor_within_20_of_script_position_1124_candidate(n, 1)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 7:
        start_scripted_motion(n, 1);
        if (!(D_0048AFB0[5][0] & 8)) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        } else if (test_actor_signed_fcc_equals_zero(n)) {
            EvFlag_PutAsOurs(0x3E, 1);
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 8:
        NPC_WAKE(n);
        if (!(D_0048AFB0[5][0] & 8)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 9:
        Npc_FollowPlayer(n);
        if (Npc_IsNearSpot(n, 1)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 10:
        steer_actor_toward_indexed_fixed_script_position_candidate(n, 2);
        if (D_0048AD90[0] & 0x2000) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        } else if (test_actor_within_20_of_script_position_1124_candidate(n, 2)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 11:
        start_scripted_motion(n, 2);
        if (D_0048AD90[0] & 0x2000) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        } else if (test_actor_signed_fcc_equals_zero(n)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 12:
        NPC_WAKE(n);
        if (D_0048AD90[0] & 0x2000) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 13:
        Npc_FollowPlayer(n);
        if (Npc_IsNearSpot(n, 2)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 14:
        NPC_WAKE(n);
        if (test_active_roster_record_id_one_in_same_room_without_ba0_1f0_candidate(n)) {
            EvFlag_PutAsOurs(0x35, 1);
            n->unk544 = 0;
            Npc_SetState(n, 4);
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 15:
        NPC_WAKE(n);
        break;
    }
}
void actor_command_post_update_original_noop(Npc *n);
void schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n);
void flush_queued_actor_control_publication_candidate(Npc *n);

void dispatch_actor_eight_command_states_and_run_common_post_steps_candidate(Npc *n) {
    switch (n->unkFCF) {
    case 0:
        initialize_actor_command_state_one_and_mark_slot_record_candidate(n);
        break;
    case 1:
        admit_and_publish_actor_command_state_two_then_route_motion_candidate(n);
        break;
    case 2:
        classify_actor_command_admission_or_tick_6bc590_candidate(n);
        break;
    case 3:
        tail_enter_actor_command_625670_candidate(n);
        break;
    case 5:
        set_actor_selector_32_ff_and_tail_enter_command_625930_candidate(n);
        break;
    case 6:
        tail_enter_actor_command_625c50_candidate(n);
        break;
    case 7:
        tail_route_actor_motion_from_field_10a4_candidate(n);
        break;
    case 4:
        actor_command_state_four_noop(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* State 0: its record marked, everything reset, then state 1 (shown unless it is gone). */
void initialize_actor_command_state_one_and_mark_slot_record_candidate(Npc *n) {
    NpcRecord *r = &D_003614F0[n->slot];

    r->flags2 |= 1;
    n->unkFD0[3] = 0;
    n->unkFD0[2] = 0;
    n->unkFD0[1] = 0;
    n->unkFD0[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->unkFB8[0] = 0;
    n->unkFB7 = 0;
    n->unkFCF = 1;
    if (!(n->unkBA0 & VER(0x80000, 0x8000000))) {
        if (n->unkFB7 != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->unkFB8[0] = 0;
        }
        n->unkFB7 = 0;
        n->visible = 1;
    }
    n->unk1150 = 0;
}

/* State 1: on to state 2 (in the network modes once test_registry_entity_owned_by_current_local_actor allows it). */
void admit_and_publish_actor_command_state_two_then_route_motion_candidate(Npc *n) {
    if (is_session_submode_1_or_2() == 1) {
        if (test_registry_entity_owned_by_current_local_actor(1, n->slot)) {
            n->unkFD0[3] = 0;
            n->unkFD0[2] = 0;
            n->unkFD0[1] = 0;
            n->unkFD0[0] = 0;
            n->act[3] = 0;
            n->act[2] = 0;
            n->act[1] = 0;
            n->act[0] = 0;
            n->unkFCF = 2;
            n->visible = 1;
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
        }
    } else {
        n->unkFD0[3] = 0;
        n->unkFD0[2] = 0;
        n->unkFD0[1] = 0;
        n->unkFD0[0] = 0;
        n->act[3] = 0;
        n->act[2] = 0;
        n->act[1] = 0;
        n->act[0] = 0;
        n->unkFCF = 2;
        n->visible = 1;
    }
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

void set_actor_selector_32_ff_and_tail_enter_command_625930_candidate(Npc *n) {
    FIELD(n, u8, 0x32) = 0xFF;
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

void tail_enter_actor_command_625c50_candidate(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

void tail_enter_actor_command_625670_candidate(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

void tail_route_actor_motion_from_field_10a4_candidate(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

void actor_command_state_four_noop(Npc *n) {
}

/* State 2: alive (Npc_GetLifeState 0), or on to state 3 (1) or 4 (dead). */
void classify_actor_command_admission_or_tick_6bc590_candidate(Npc *n) {
    s32 r = Npc_GetLifeState(n);

    if (r == 0) {
        tick_actor_sixteen_phase_fixed_position_command_script_candidate(n);
        tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
        return;
    }
    if (r == 1) {
        n->unkFCF = 3;
    } else {
        n->unkFCF = 4;
        n->unk544 = 0;
        publish_zero_actor_transition_payload_candidate(n->slot);
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
}
