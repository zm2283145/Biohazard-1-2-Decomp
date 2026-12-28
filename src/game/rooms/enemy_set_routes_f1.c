/* FILE 1 ONLY | game > rooms > enemy_set_routes_f1.c */
/* Enemy sets that walk from room to room, File 1.

   An enemy set that is not in the room can keep walking a route of rooms. The route is a list of room numbers, each
   pair of neighbours is joined by a door, and the set's room number and route cursor say where it is. These functions
   are File 1's part of that code, in the game's order; the rest of it is in rooms_2.c to rooms_5.c:
   - run_hellfire_enemy_set_operation is Hellfire's call into the route code (its mode
     picks the step; the name is the original's, the game's own description of it is not known);
   - start_enemy_set_route puts a set on its route at the room's respawn point;
   - poll_enemy_set_door_gate and poll_enemy_set_two_way_door say whether the set may go through the next door. The
     step that sets a set up for its next walk is in scenario_room_tasks_f1.c: the original compiled it there, with
     another declaration of the door lookup. */

#include "common.h"
#include "enemy_set_routes.h"
#include "gamedecl.h"
#include "vu0.h"

s16 gEnemyTypeRouteValue[64] = {
    60, 300, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60,
    60, 60, 60, 60, 60, 60, 200, 60, 60, 60, 60, 60, 60, 60, 60, 60,
    60, 60, 60, 60, 60, 60, 60, 60, 60, 2000, 60, 9000, 60, 60, 60, 60,
    60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60,
};

/* While the gate byte is 0, mode 0 chooses the enemy set's interaction step and mode 1 runs its route step; returns the
   step's result, or 0.
   File 1 only. */
s32 run_hellfire_enemy_set_operation(s32 a, s32 b, s32 gate, s32 mode) {
    s32 ret = 0;
    s32 m = mode & 0xFF;

    if (m == 0) {
        if (gate & 0xFF) {
            ret = 0;
        } else {
            ret = choose_record_interaction_substate_or_prepare_route_relocation();
        }
    }
    if (m == 1) {
        if (gate & 0xFF) {
            return ret;
        }
        ret = service_record_route_substates_waits_point_progress_and_pose_transitions((void *)a, (void *)b);
        return ret;
    }
    return ret;
}

/* Returns the value that goes with an enemy type when it goes through a door (60 for most types).
   File 1 only. */
s32 get_enemy_type_route_value(EnemySet *s) {
    return gEnemyTypeRouteValue[s->type];
}

/* Puts an enemy set on its route: finds its room in the route, moves it to the room's respawn point and on to the
   nearest route point and a jittered end point, sets its wait to 30 times the seconds it holds and writes its pose.
   File 1 only. */
void start_enemy_set_route(EnemySet *rec, EnemySetRouteWork *place) {
    s8 node[3];
    f32 pos[3];
    s8 *seq;
    s8 at;
    s8 *p2;
    s8 *p1;
    RelocRecord *r;

    if ((seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(rec)) != NULL) {
        at = find_signed_byte(rec->room, seq);
        if (at >= 0) {
            build_previous_current_next_route_node((u8 *)rec, seq, at, node);
            r = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(rec->room,
                                                                                gRoomVariant[rec->room],
                                                                                rec->params[9]);
            if (r != NULL) {
                /* match: p1 and p2 keep the nodes' addresses in registers; node[1] and node[2] do not. */
                p2 = &node[2];
                p1 = &node[1];
                pos[0] = r->pos[0];
                pos[1] = r->pos[1];
                pos[2] = r->pos[2];
                place->nearestPoint =
                    Route_FindNearestLinkPoint(pos, *p1, *p2, node[0]);
                place->endPoint = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(
                    pos, *p1, *p2, node[0], (s8)place->nearestPoint);
                place->wait = *(s16 *)&rec->unk3Ba[1] * 30;
                rec->dead &= 0xFC;
                EnemySet_SetPoseResetAndTell(rec, pos, rec->maxHp, rec->dead, at);
            }
        }
    }
}

/* The gate of an enemy set walking along a route to room `to`: counts its wait down. While the wait still runs, or when
   the route has no door to `to`, answers 0. When the wait has run out it answers 1 (go on), or -1 and reloads the
   wait when the next door's edge has one of two flags set (the code treats them as "blocked"; their meaning is not
   known).
   File 1 only. */
s32 poll_enemy_set_door_gate(EnemySet *rec, EnemySetRouteWork *t, s8 to) {
    s32 r = 0;
    s8 next;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(rec->room, to, &next) < 0) {
        return 0;
    }
    if (--t->wait <= 0) {
        if (next < 0x10 && (test_route_edge_bit_in_node_halfword_offset_six_candidate(rec->room, next) != 0 ||
                            test_route_edge_bit_in_node_halfword_offset_zero_candidate(rec->room, next) != 0)) {
            t->wait = read_record_type_route_wait_parameter_candidate(rec);
            r = -1;
        } else {
            r = 1;
        }
    }
    return r;
}

/* Checks that the route has a door to the target room in both directions. When the wait runs out it reloads it and
   gives both ends of the door the enemy type's value (and tells the other players); answers 1 when neither door bit is
   set at the target.
   File 1 only. */
s32 poll_enemy_set_two_way_door(EnemySet *rec, EnemySetRouteWork *place, s8 to) {
    s8 edgeFwd;
    s8 edgeBack;
    s32 aux;
    s32 r = 0;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(rec->room, to, &edgeFwd) < 0) {
        return 0;
    }
    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(to, rec->room, &edgeBack) < 0) {
        return 0;
    }
    if (--place->wait <= 0) {
        /* match: the value is cut to 16 bits once, as the original does, before it goes to both calls. */
        aux = (s16)get_enemy_type_route_value(rec);
        place->wait = read_record_type_route_wait_parameter_candidate(rec);
        Switch_HoldCounter(rec->room, edgeBack, aux);
        Switch_HoldCounter(to, edgeFwd, aux);
    }
    if (test_route_edge_bit_in_node_halfword_offset_six_candidate(to, edgeFwd) == 0 &&
        test_route_edge_bit_in_node_halfword_offset_zero_candidate(to, edgeFwd) == 0) {
        r = 1;
    }
    return r;
}
