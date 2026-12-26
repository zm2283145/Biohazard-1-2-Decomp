/* BOTH GAMES | game > other characters > scripted jobs > npc_follow_through_door.c */
/* The room's NPCs (survivors and such): 0x1170-byte objects from the pool gNpcPool, placed
   from the 64 NPC records D_003614F0. */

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

extern DrawObjFull gPlayers[];

f32 Char_GetDistance(Npc *n, f32 *pos);

void queue_actor_control_publication_mode_candidate(Npc *n, u8 kind);

/* NOT USED BY FILE 2: its own is in game/other_characters/scripted_jobs/npc_follow_through_door_port_f2.c. */
/* File 1 only. */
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
    p = &gPlayers[n->followedPlayer - 1];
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
