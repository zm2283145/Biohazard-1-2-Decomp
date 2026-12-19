/* FILE 1 ONLY | online > game session > keeping players in step > enemy_message_send_f1.c */
/* Enemies online: sending a message about one, and the door it goes through next on its route. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "enemy.h"

extern u8 gNetMsg[][0x60];       /* the message being written */
extern EnemySet gEnemySets[];

void func_001AF000(s32 type, void *msg, s32 a, s32 b);
s32 get_first_room_owner(u16 slot);
s32 test_registry_entity_owned_by_current_local_actor(s32 type, s32 id);

/* The member of an enemy set that enemy.h does not name yet: where on its route of rooms it is. */
typedef struct {
    u8 pad0[0x40];
    s8 routeIndex;
} RouteView;

/* The previous, current and next room along a route. */
typedef struct {
    s8 prev;
    s8 cur;
    s8 next;
} RouteTriple;

void build_previous_current_next_route_node(EnemySet *rec, s8 *ring, s8 at, s8 *out);
s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 from, s8 to, s8 *next);
s8 *lookup_record_route_sequence_for_type_bank_and_selector_candidate(EnemySet *rec);
s32 resolve_interaction_pose_through_two_id_banks_candidate(u8 id, DrawObjFull *o, Vec3 *out, s32 *frame, s32 flag);

/* Sends the message at gNetMsg to the other players, when the enemy is ours to run: with its owner-check flag set
   (unknown, see unknowns.tsv) we must own the enemy itself, else the room it is in; a message of kind 0x32 goes in
   mode 4, the others in mode 3 for five enemy types and 2 for the rest.
   File 1 only. */
void Enemy_PublishNetMessage(DrawObjFull *o) {
    s32 mode;

    switch (o->kind) {
    case 0x13:
    case 0x14:
    case 0x1D:
    case 0x2B:
    case 0x34:
        mode = 3;
        break;
    default:
        mode = 2;
        break;
    }
    if (o->unkB9A != 0) {
        if (test_registry_entity_owned_by_current_local_actor(2, o->character) == 0) {
            return;
        }
    } else if (gGame.playerNo != get_first_room_owner(o->room)) {
        return;
    }
    if (gNetMsg[0][0] == 0x32) {
        func_001AF000(8, &gNetMsg[0], 0, 4);
        return;
    }
    func_001AF000(8, &gNetMsg[0], 0, mode);
}

#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on

/* When the enemy's route of rooms leads out of the room it is in, gives the door it takes, and the frame and place to
   go through it from, and returns 1; 0 otherwise.
   match: built as -O4,s; the lower level adds one instruction before the pose lookup.
   File 1 only. */
s32 Enemy_FindNextRouteDoorPose(DrawObjFull *o, s8 *edge, s16 *frame, Vec3 *pos) {
    EnemySet *rec = &gEnemySets[o->character];
    s8 *ring;
    s8 next;
    RouteTriple nodes;
    s32 poseFrame;
    Vec3 poseAt;

    ring = lookup_record_route_sequence_for_type_bank_and_selector_candidate(rec);
    if (ring == 0) {
        return 0;
    }
    if (((RouteView *)rec)->routeIndex == 0xFF) {
        return 0;
    }
    build_previous_current_next_route_node(rec, ring, ((RouteView *)rec)->routeIndex, (s8 *)&nodes);
    if (nodes.cur != o->room) {
        return 0;
    }
    if (nodes.cur == nodes.next) {
        return 0;
    }
    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(nodes.next, nodes.cur, &next) < 0) {
        return 0;
    }
    if (resolve_interaction_pose_through_two_id_banks_candidate(next, o, &poseAt, &poseFrame, 0) == 0) {
        return 0;
    }
    *edge = next;
    *frame = poseFrame;
    *pos = poseAt;
    return 1;
}
#pragma pop
