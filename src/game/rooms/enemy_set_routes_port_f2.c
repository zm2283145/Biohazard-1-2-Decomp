/* FILE 2 ONLY | game > rooms > enemy_set_routes_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Enemy sets that walk from room to room, File 2.

   File 2's part of the route code described in enemy_set_routes_f1.c (the rest is in rooms_2.c to
   rooms_route_search.c), in the
   game's order:
   - EnemySet_MoveToRoomOnline puts a set in a room and tells the other
     players;
   - search_room_route finds the next room on the way to another room, by a depth-first search of the route graph;
   - get_enemy_type_route_value, start_enemy_set_route and poll_enemy_set_door_gate are the twins of File 1's;
   - run_underbelly_enemy_set_operation and run_desperate_times_enemy_set_operation are the enemy set operations of
   Underbelly and Desperate Times, which run the
     route code one step at a time. */

#include "common.h"
#include "options.h"
#include "switch_message.h"
#include "world_state.h"
#include "enemy_set_routes_f2.h"
#include "door_damage_and_zone_test_f2.h"
#include "gamedecl.h"
#include "thing.h"
#include "ver.h"

/* Puts an enemy set in `room`. Only in an online session (submode 1 or 2) and for a set that is not scripted: it takes
   a route point for the move from its old room (or keeps its own position), sends the set's number, the room, `kind`
   (a code the caller passes; what it is for is not known) and the position to the other players in a message of type
   0x33, stores them in the set, and refreshes the enemy the set is linked to.
   File 2 only. */
#if 0
void EnemySet_MoveToRoomOnline(EnemySet *rec, s32 room, s32 kind) {
    f32 pos[3];
    u8 spare;

    if (is_session_submode_1_or_2() != 0 && rec->scripted != 1) {
        if (Enemy_PickRoutePoint(pos, room, rec->room) < 0) {
            pos[0] = rec->pos[0];
            pos[1] = rec->pos[1];
            pos[2] = rec->pos[2];
        }
        gNetMsg[0] = 0x33;
        gNetMsg[1] = 0xE;
        gNetMsg[3] = rec->index;
        spare = 0;
        gNetMsg[4] = room;
        gNetMsg[5] = kind;
        encode_float_xyz(pos, &gNetMsg[6], 0, &spare);
        func_001AF000(8, gNetMsg, 0, 4);
        rec->pos[0] = pos[0];
        rec->pos[1] = pos[1];
        rec->pos[2] = pos[2];
        rec->room = room;
        rec->unk23[1] = kind;
        rec->unk39 = 0;
        if (rec->obj != 0xFF) {
            EnemySet_ApplyToEnemy((ActorF2 *)gEnemyPool[rec->obj], (NetRecord *)rec);
        }
    }
}
#endif

/* Searches the scenario's route graph depth first from room `from` to room `to`; D_0070E650 holds the rooms on the way,
   so none is entered twice. Returns the room to go to next and puts the door to use plus one in *steps, which stays 0
   while nothing is found.
   File 2 only. */
#if 0
s8 search_room_route(s8 from, s8 to, s8 *tbl, s32 depth, s32 *steps) {
    s32 i;
    s8 *p;

    for (i = 0; i < depth; i++) {
        if (D_0070E650[i] == from) {
            return -1;
        }
    }
    if (depth >= 0x80) {
        return -1;
    }
    D_0070E650[depth] = from;
    if ((p = find_route_graph_node_list_by_signed_id_candidate(from, tbl)) != NULL) {
        for (; p[0] != -1 && *steps == 0; p += 3) {
            if (to == p[0]) {
                *steps = p[1] + 1;
            } else if (depth + 1 < 0x80) {
                search_room_route(p[0], to, tbl, depth + 1, steps);
            }
        }
        if (*steps != 0) {
            *steps = p[-1] + 1;
            return p[-3];
        }
    }
    return -1;
}
#endif

/* Returns the value that goes with an enemy type when it goes through a door (60 for most types).
   File 2 only. */
#if 0
s32 get_enemy_type_route_value(EnemySet *a) {
    return gEnemyTypeRouteValue[a->type];
}
#endif

/* Puts an enemy set on its route: finds its room in the route, moves it to the room's respawn point and on to the
   nearest route point and a jittered end point, sets its wait to 30 times the seconds it holds and writes its pose.
   File 2 only. */
#if 0
void start_enemy_set_route(EnemySet *rec, EnemySetRouteWork *place) {
    s8 node[3];
    f32 pos[3];
    s8 *seq;
    s8 at;
    RelocRecord *r;

    if ((seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(rec)) != NULL) {
        at = find_signed_byte(rec->room, seq);
        if (at >= 0) {
            build_previous_current_next_route_node((u8 *)rec, seq, at, node);
            r = (RelocRecord *)lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(rec->room,
                                                                                   D_0048AC10.roomVariant[rec->room],
                                                                                   rec->params[9]);
            if (r != NULL) {
                pos[0] = r->pos[0];
                pos[1] = r->pos[1];
                pos[2] = r->pos[2];
                place->nearestPoint = Route_FindNearestLinkPoint(
                    pos, node[1], node[2], node[0]);
                place->endPoint = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(
                    pos, node[1], node[2], node[0], (s8)place->nearestPoint);
                place->wait = *(s16 *)&rec->unk3Ba[1] * 30;
                rec->dead &= 0xFC;
                EnemySet_SetPoseResetAndTell(rec, pos, rec->maxHp, rec->dead, (u8)at);
            }
        }
    }
}
#endif

/* The gate of an enemy set walking along a route to room `to`: counts its wait down. While the wait still runs, or when
   the route has no door to `to`, answers 0. When the wait has run out it answers 1 (go on), or -1 and reloads the
   wait when the next door's edge has one of two flags set (the code treats them as "blocked"; what they are for is not
   known).
   File 2 only. */
#if 0
s32 poll_enemy_set_door_gate(EnemySet *rec, EnemySetRouteWork *t, s8 to) {
    s32 r = 0;
    s8 next;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(rec->room, to, &next) < 0) {
        return 0;
    }
    if (--t->wait <= 0) {
        if (next < 0x10 && (test_route_edge_bit_in_node_halfword_offset_six_candidate(rec->room, next) != 0 || test_route_edge_bit_in_node_halfword_offset_zero_candidate(rec->room, next) != 0)) {
            t->wait = read_record_type_route_wait_parameter_candidate(rec);
            r = -1;
        } else {
            r = 1;
        }
    }
    return r;
}
#endif

/* The gate of an enemy set at a two-way door to room `to`: 0 when the route has no door either way; when its wait has
   run out, reloads the wait and puts the type's route value on both edges. Then 1 when neither of the forward
   edge's two flags is set. poll_enemy_set_two_way_door in File 1, which finds the two edges with two calls.
   File 2 only. */
#if 0
s32 func_006B2B60(EnemySet *rec, EnemySetRouteWork *place, s8 to) {
    s8 edgeFwd;
    s8 edgeBack;
    s32 aux;
    s32 r = 0;

    if (Room_FindRouteStep(rec->room, to, &edgeFwd, &edgeBack) < 0) {
        return 0;
    }
    if (--place->wait <= 0) {
        aux = (s16)get_enemy_type_route_value(rec);
        place->wait = read_record_type_route_wait_parameter_candidate(rec);
        Door_DamageAndTellOthers(rec->room, edgeBack, aux);
        Door_DamageAndTellOthers(to, edgeFwd, aux);
    }
    if (test_route_edge_bit_in_node_halfword_offset_six_candidate(to, edgeFwd) == 0 && test_route_edge_bit_in_node_halfword_offset_zero_candidate(to, edgeFwd) == 0) {
        r = 1;
    }
    return r;
}
#endif

/* The enemy set operation of Underbelly (scenario 10): for step 0 it starts the set's route the usual way (variant 0)
   or through func_006B2460 (variant 1) and returns what that returns; any other step or variant answers 0.
   run_desperate_times_enemy_set_operation has the same body: the game keeps one copy of it for each scenario, so the
   file does too.
   File 2 only. */
#if 0
s32 run_underbelly_enemy_set_operation(void *set, void *work, u8 step, u8 variant) {
    s32 r = 0;

    if (variant == 0) {
        switch (step) {
        case 0:
            r = initialize_record_route_work_phase_from_flags_candidate(set, work);
            break;
        }
    }
    if (variant == 1) {
        switch (step) {
        case 0:
            r = func_006B2460(set, work);
            break;
        }
    }
    return r;
}
#endif

/* The enemy set operation of Desperate Times (scenario 15): for step 0 it starts the set's route the usual way
   (variant 0) or through func_006B2460 (variant 1), and returns what that returns. Any other step or variant answers 0.
   run_underbelly_enemy_set_operation has the same body: the game keeps one copy for each scenario.
   File 2 only. */
#if 0
s32 run_desperate_times_enemy_set_operation(void *set, void *work, u8 step, u8 variant) {
    s32 r = 0;

    if (variant == 0) {
        switch (step) {
        case 0:
            r = initialize_record_route_work_phase_from_flags_candidate(set, work);
            break;
        }
    }
    if (variant == 1) {
        switch (step) {
        case 0:
            r = func_006B2460(set, work);
            break;
        }
    }
    return r;
}
#endif

/* !! Flags_HasBit
   File 2 only. */
static inline s32 Flags_HasBit(u32 word, s32 bit) {
    return word & bit;
}

/* Damages a door when we play together, a fifth as much while it burns, and tells the others. A broken one is only
   cleared.
   Runs when func_006B2B60 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Door_DamageAndTellOthers(u8 room, u8 slot, s32 amount) {
    u32 b;
    f32 f;
    u8 *n;
    SwitchMsg m;

    if (is_session_submode_1_or_2() != 1) {
        return;
    }
    b = 1 << slot;
    if (Flags_HasBit(D_0048AFB4[room].broken, b)) {
        D_004776E0[room][slot] = 0;
        D_47972B[slot].v = 0;
        D_00479736[slot].v = 0;
        return;
    }
    n = &m.n;
    *n = 0;
    f = amount;
    if (Flags_HasBit(D_0048AFB4[room].burning, b)) {
        f /= 5.0f;
    }
    if (f < 1.0f) {
        return;
    }
    Door_TakeDamage(room, slot, (s32)f);
    if (!Flags_HasBit(D_0048AFB4[gOptions.room].broken, b)) {
        m.e[*n].value = (s32)f;
        m.e[*n].bit = slot;
        m.e[*n].room = room;
        *n = 1;
        m.type = 4;
        m.len = *n * 4 + 8;
        func_001AF000(5, &m, 0, 2);
    }
}
