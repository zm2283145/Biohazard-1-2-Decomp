/* FILE 2 ONLY | game > other characters > scripted jobs > npc_follow_through_door_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* GAME.BIN: the scripted non-player characters (survivors and such: 0x1170-byte objects from the pool gNpcPool,
   placed from the 64 records D_003614F0): their per-frame update by state, their scripted job, and how they
   follow a player, walk to a point and follow through doors.
   Games: Both games.
   Versions: Japanese. */

#define D_0023AE88_IS_ARRAY
#define ROOM_ACTOR_ID_IS_INT
#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"
#include "thing.h"
#ifdef VERSION_F2
#include "scripted_jobs_f2_names.h"
#endif
#ifndef VERSION_F2
#include "npc_door_f1.h"
#include "actor_step.h"
#include "crow_actions.h"
#include "game_player_commands_decls.h"
#include "game_player_decls.h"
#endif

typedef struct {
    u8 active;          /* 0x00 */
    u8 scenario;        /* 0x01 */
    u8 unk2[2];
    u16 model;          /* 0x04: its NPC model (gNpcModelTable) */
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
#define NPC_MODE(n, m) NPC_MODE_HELD(n, m, 0x80000)

/* The same with the held bit given. */
#define NPC_MODE_HELD(n, m, held)           \
    if (!((n)->status & (held))) {          \
        if ((n)->way != (m)) {           \
            (n)->act[0] = 0;                \
            (n)->act[1] = 0;                \
            (n)->act[2] = 0;                \
            (n)->act[3] = 0;                \
            (n)->wayStep[0] = 0;             \
        }                                   \
        (n)->way = (m);                  \
        (n)->visible = 1;                   \
    }

#define NPC_WAKE(n) NPC_MODE(n, 0)

extern NpcRecord D_003614F0[0x40];
extern DrawObjFull gPlayers[];
extern NpcSpots D_006FB650;     /* the spots Npc_IsNearSpot checks */
void ScriptedNpc_Update(Npc *n);

/* The NPCs' update: by state, then the common parts. */

void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *o, u8 kind);
void Job_AdvanceNpcStep(Npc *n);
f32 Char_GetDistance(Npc *n, f32 *pos);
s32 test_near_position_or_event_flag8(Npc *n);
void Npc_WalkToScriptPosition(Npc *n, s32 a);
void start_scripted_motion(Npc *n, s32 a);
s32 test_near_script_position(Npc *n);
s32 Npc_IsAtScriptGoal(Npc *n, s32 a);
s32 test_actor_signed_fcc_equals_zero(Npc *n);
s32 Npc_AtGoalOrFlag20000(void *n);
void Npc_StepFollowPlayer(Npc *n);
s32 finish_near_point_or_send_to_others(Npc *n);
s32 test_character_one_present_in_room(Actor *n);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

/* The next point on the way from b to a through the room's route nodes (defined in game/rooms/rooms.c). */
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b);

void service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Npc *n);
void initialize_actor_command_state_one_and_mark_slot_record_candidate(Npc *n);
void admit_and_publish_actor_command_state_two_then_route_motion_candidate(Npc *n);
void set_no_hit_timer_and_restore_saved_pose(Npc *n);
void Npc_StepRoomTransfer(Npc *n);
void step_wait_for_life_to_settle(Npc *n);
void step_conversation_turn_with_cycle(Npc *n);
void Npc_StepDead(Npc *n);
void step_command_by_life_status(Npc *n);
void tick_actor_saved_transform_restore_sequence_candidate(Npc *n);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *n);
void publish_zero_actor_transition_payload_candidate(u8 slot);

/* Moves a scripted non-player character on to the next phase of its scripted job (Npc_StepScriptedJob) and clears
   the phase's own step counters.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */

/* File 2 only. */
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
    p = &gPlayers[VER_LABEL(n->followedPlayer, n->unk1022) - 1];
    VER_LABEL(n->doorTarget, n->f2_doorTarget) = *(u8 *)&p->doorId;
    if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(VER_LABEL(n->doorTarget, n->f2_doorTarget), &kind, &room, &bit) == 1) {
        if (kind != 0) {
            if (func_00652AC0(n->slot, room) >= 0 &&
                test_scene_route_node_edges_for_signed_byte_neighbor_candidate((s8)n->room, (s8)VER_LABEL(n->doorTarget, n->f2_doorTarget)) == 1) {
                n->state = 6;
                n->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
                *(Vec3 *)n->walkGoal = *(Vec3 *)p->pos;
                resolve_interaction_pose_through_two_id_banks_candidate(VER_LABEL(n->doorTarget, n->f2_doorTarget), (Character *)n, n->walkGoal, &angle1, 0);
                n->walkHeading = angle1;
                if (kind != 0) {
                    publish_actor_transition_pair_payload_candidate((s32)n->slot, room, 0);
                }
                if (n->way != 1) {
                    NPC_MODE_HELD(n, 1, VER(0x80000, 0x8000000));
                    queue_actor_control_publication_mode_candidate(n, 1);
                }
                n->status &= ~VER(0x80000, 0x8000000);
                return 1;
            }
        } else {
            /* match: (kept this way to rebuild the original exactly) the door side is read through its place written as
               a number, which keeps it in one of the processor's registers across the two lookups. */
            *(Vec3 *)n->walkGoal = *(Vec3 *)p->pos;
            resolve_interaction_pose_through_two_id_banks_candidate((s32)VER_LABEL(n->doorTarget, n->f2_doorTarget), (Character *)n, n->walkGoal, &angle2,
                               *(u8 *)((s32)p + (s32)&((Character *)0)->doorSide));
            n->walkHeading = angle2;
            p1 = *(Vec3 *)p->pos;
            resolve_interaction_pose_through_two_id_banks_candidate((s32)VER_LABEL(n->doorTarget, n->f2_doorTarget), (Character *)n, &p1.x, &angle2,
                               *(u8 *)((s32)p + (s32)&((Character *)0)->doorSide));
            p2 = p1;
            VER_LABEL(func_00347240, func_0034A530)(160.0f, &p2.x, n->walkHeading);
            if (Char_GetDistance(n, &p1.x) < Char_GetDistance(n, &p2.x)) {
                *(Vec3 *)n->walkGoal = p1;
                n->walkHeading = angle2;
            } else {
                queue_actor_control_publication_mode_candidate(n, 1);
                n->state = 6;
                n->lookWait2 = 0;
                n->status &= ~VER(0x1000000, 0x4000);
                n->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
                return 1;
            }
            if (n->way != 1) {
                NPC_MODE_HELD(n, 1, VER(0x80000, 0x8000000));
                queue_actor_control_publication_mode_candidate(n, 1);
            }
            n->status &= ~VER(0x80000, 0x8000000);
            return 1;
        }
    }
    return 0;
}
