// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > following_and_waiting.c */
/* SINGLE.BIN, the computer-controlled partner: the goals that keep it near the player: following, walking to where the
   player is, waiting, wandering about a room, and what it does while it is down itself. */
#include "partner_ai.h"

void start_nearby_related_actor_request_and_clear_interaction_bytes_candidate(DrawObjFull *obj);

#ifdef VERSION_F2
extern u8 gOptionsHalfRate[];         /* (File 2's options, +0xC) 1: 30 frames a second */
#endif

#ifdef VERSION_F2
u16 D_00838D80[8] = {
    6300, 7200, 1800, 5400, 3600, 2700, 12600, 9000,
};
#else
u16 D_00838D80[8] = {
    9000, 5400, 900, 5400, 2700, 2700, 18000, 11700,
};
#endif

/* A random wait: 1-hi (at least lo) half-seconds, in frames.
   Both games. */
s32 roll_random_counter_times_30(s32 lo, s32 hi) {
    s32 n = random_number(1) & 0xFFFF;

    if (n != 0) {
        n %= hi;
    }
    n++;
    if (n < lo) {
        n = lo;
    }
    return n * 30;
}

/* Thinking step following the first player, by unkFFF as maintain_reference_interaction by unk100B: walks to it
   (to select_position_node_query_mode's place when unkFFF), waits (movement 7) within 80 or 100 of it.
   File 1 only. */
s32 run_reference_state_goal(DrawObjFull *obj) {
    f32 dist = D_00386110[obj->kind][gPlayers[0].kind].dist;
    f32 limit;
    DrawObjFull *p = gPlayers;
    s32 stop = 0;
    F3 pos;
    s8 place;

    switch (obj->thinkStep[3]) {
    case 0:
    default:
        if (!(p->status & 8)) {
            stop = 1;
        }
        limit = 80.0f;
        break;
    case 1:
        if (!(p->motionKind == 0x30 && (p->flags & 0x1000000))) {
            stop = 1;
        }
        limit = 80.0f;
        break;
    case 2:
        if (p->motionKind != 0x25) {
            stop = 1;
        }
        limit = 100.0f;
        break;
    }
    if (obj->room != p->room) {
        stop = 1;
    }
    if (stop) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        set_single_actor_action_and_clear_substates(obj, 0);
        return 0;
    }
    switch (obj->thinkStep[0]) {
    case 0:
        if (dist <= limit) {
            obj->thinkStep[0] = 3;
            set_single_actor_action_and_clear_substates(obj, 7);
            obj->moveSubStep[3] = obj->thinkStep[3];
        } else {
            obj->thinkStep[0]++;
            pos = *(F3 *)p->pos;
            if (obj->thinkStep[3] != 0) {
                place = select_position_node_query_mode(p, pos.v, 1);
                if (place == -1) {
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                    return 0;
                }
                copy_single_room_node_xyz(pos.v, p->room, place);
            }
            if (set_single_actor_navigation_destination(obj, pos.v, p->room) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            set_single_actor_action_and_clear_substates(obj, 2);
        }
        break;
    case 1:
        obj->navResult = advance_single_actor_navigation(obj);
        if (obj->navResult < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (dist <= limit) {
            obj->thinkStep[0]++;
            set_single_actor_action_and_clear_substates(obj, 7);
            obj->moveSubStep[3] = obj->thinkStep[3];
        } else if (obj->navResult == 1 && obj->aiStep == 0) {
            obj->thinkStep[0] = 0;
        }
        break;
    case 2:
        if (!(dist <= limit)) {
            obj->thinkStep[0] = 0;
        }
        break;
    }
    if (test_single_actor_goal_interruption_mask(obj, 0x9BE)) {
        set_single_actor_action_and_clear_substates(obj, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

/* The partner's step to the player's place: every 90 frames counts unkFFC[1] up (Partner_QueueAdLib 4 once
   it has), starts toward the player's nearest place when in the player's room, and walks there. 1 while
   service_inventory_event_mask takes over.
   Both games. */
s32 run_flag8_reference_nav_goal(DrawObjFull *obj) {
    DrawObjFull *p = &gPlayers[0];
    F3 pos;
    s32 place;

    if (obj->motionKind == 0x3B) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0xE);
        set_single_actor_action_and_clear_substates(obj, 0);
        return 0;
    }
    if (!(obj->status & 8)) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        set_single_actor_action_and_clear_substates(obj, 0);
        return 0;
    }
    if (obj->thinkTimer[0] != 0) {
        obj->thinkTimer[0]--;
    } else {
        obj->thinkTimer[0] = 0x5A;
        if (obj->thinkStep[1] != 0) {
            Partner_QueueAdLib(obj, 4);
        } else {
            obj->thinkStep[1]++;
        }
    }
    switch (obj->thinkStep[0]) {
    case 0:
        obj->thinkStep[0]++;
        obj->inventoryEvents = 2;
        if (service_inventory_event_mask(obj)) {
            return 1;
        }
        /* fallthrough */
    case 1:
        if (obj->room != p->room) {
            break;
        }
        pos = *(F3 *)p->pos;
        place = select_position_node_query_mode(obj, pos.v, 1);
        if (room_node_has_action_twelve(obj, obj->room, gRoomVariant[obj->room], place)) {
            return 0;
        }
        if (find_single_cross_room_link_by_triplet(obj->room, gRoomVariant[obj->room], place)) {
            return 0;
        }
        if (obj->waitPlace == place) {
            return 0;
        }
        copy_single_room_node_xyz(pos.v, obj->room, place);
        if (set_single_actor_navigation_destination(obj, pos.v, obj->room) == -1) {
            return 0;
        }
        set_single_actor_action_and_clear_substates(obj, 2);
        obj->thinkStep[0]++;
        /* fallthrough */
    case 2:
        obj->navResult = advance_single_actor_navigation(obj);
        if (obj->navResult < 0) {
            return 0;
        }
        if (obj->navResult == 1 && obj->aiStep == 0) {
            obj->thinkStep[0] = 1;
        }
        break;
    }
    return 0;
}

/* Thinking step: go to a place (0: pick and set off, 1: on the way, 2: wait there).
   Both games. */
s32 func_00823FF0(DrawObjFull *obj) {
    s32 done = 0;
    s8 place;
    f32 pos[4];

    switch (obj->thinkStep[0]) {
    case 0:
        place = choose_weighted_admitted_room_node(obj, obj->waitPlace, obj->room, 0);
        if (place == -1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        copy_single_room_node_xyz(pos, obj->room, place);
        if (set_single_actor_navigation_destination(obj, pos, obj->room) == -1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        set_single_actor_action_and_clear_substates(obj, 2);
        obj->holdTimer = 60;
        obj->thinkStep[0]++;
        break;
    case 1:
        obj->navResult = advance_single_actor_navigation(obj);
        if (obj->navResult < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (!(obj->unk1034 & 1) && positions_not_strictly_within_radius(400.0f, obj->pos, obj->goalPos) == 0) {
            obj->unkFF2[0] = 0;
        }
        if (find_single_cross_room_link_by_triplet(obj->goalRoom, gRoomVariant[obj->goalRoom], obj->goalPlace) != 0) {
            if (obj->room != obj->goalRoom) {
                done = 1;
            }
        } else if (obj->aiStep == 0) {
            if (obj->navResult == 1) {
                obj->inventoryEvents = 15;
                if (service_inventory_event_mask(obj) != 0) {
                    return 1;
                }
                obj->thinkStep[0]++;
                obj->thinkTimer[0] = roll_random_counter_times_30(1, 4);
            } else {
                done = 1;
            }
        }
        break;
    case 2:
        if (obj->thinkTimer[0] == 0) {
            done = 1;
        } else {
            obj->thinkTimer[0]--;
        }
        break;
    }
#ifdef VERSION_F2   /* File 2: holding 0x16, 0x100E follows the u16 at 0x10D6 */
    if (obj->motionKind == 0x16) {
        if (FIELD(obj, u16, 0x10D6) != 0) {
            obj->unkFF2[0] = 0;
        } else {
            obj->unkFF2[0] = 1;
        }
    }
#endif
    if (test_single_actor_goal_interruption_mask(obj, 0xFFF) != 0) {
        done = 1;
    }
    if (done != 0) {
        set_single_actor_action_and_clear_substates(obj, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

/* Thinking step: go to the first player (or, near it in its room, to a spot beside it) by
   select_position_node_query_mode, 0x12C frames at most when it set out from afar. 1 once it stops there. */
/* @bug: mask is not set when unk1000[0] has just run out; test_single_actor_goal_interruption_mask gets what the register held.
   Both games. */
s32 run_reference_offset_follow_goal(DrawObjFull *obj) {
    s32 mask;
    DrawObjFull *p = &gPlayers[0];
    f32 dist = D_00386110[obj->kind][gPlayers[0].kind].dist;
    F3 pos;
    s32 out;
    s8 place;

    switch (obj->thinkStep[0]) {
    case 0:
        if (!(dist <= 300.0f) || obj->room != p->room) {
            obj->thinkStep[1] = 0;
            pos = *(F3 *)p->pos;
            if (obj->kind & 1) {
                pos.v[2] -= 100.0f;
            } else {
                pos.v[2] += 100.0f;
            }
            if (test_nav_segment_collision(p->pos, pos.v, (u16 *)&out)) {
                pos = *(F3 *)p->pos;
            }
            place = select_position_node_query_mode(p, pos.v, 2);
            if (room_node_has_action_twelve(obj, p->room, gRoomVariant[p->room], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (find_single_cross_room_link_by_triplet(p->room, gRoomVariant[p->room], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (obj->room == p->room && obj->waitPlace == place) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            copy_single_room_node_xyz(pos.v, p->room, place);
            if (set_single_actor_navigation_destination(obj, pos.v, p->room) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 2);
                return 0;
            }
            set_single_actor_action_and_clear_substates(obj, 2);
            obj->holdTimer = 0x3C;
            obj->thinkTimer[0] = 0x12C;
        } else {
            obj->thinkStep[1] = 1;
            pos = *(F3 *)p->pos;
            if (obj->kind & 1) {
                pos.v[2] -= 100.0f;
            } else {
                pos.v[2] += 100.0f;
            }
            if (test_nav_segment_collision(p->pos, pos.v, (u16 *)&out)) {
                pos = *(F3 *)p->pos;
            }
            place = select_position_node_query_mode(p, pos.v, 2);
            if (place == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (room_node_has_action_twelve(obj, p->room, gRoomVariant[p->room], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (find_single_cross_room_link_by_triplet(p->room, gRoomVariant[p->room], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (obj->waitPlace == place) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            copy_single_room_node_xyz(pos.v, p->room, place);
            if (set_single_actor_navigation_destination(obj, pos.v, p->room) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 2);
                return 0;
            }
            set_single_actor_action_and_clear_substates(obj, 2);
            if (!(obj->unk1034 & 1)) {
                obj->unkFF2[0] = 0;
            }
            obj->holdTimer = 0x3C;
        }
        obj->thinkStep[0]++;
        break;
    case 1:
        if (obj->thinkStep[1] == 0 && obj->unk103A == 0 && dist <= 300.0f && !test_single_actor_busy_state(obj)) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 1;
        }
        obj->navResult = advance_single_actor_navigation(obj);
        if (obj->navResult < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (obj->aiStep == 0) {
            if (obj->navResult == 1) {
                obj->inventoryEvents = 0xF;
                if (service_inventory_event_mask(obj)) {
                    return 1;
                }
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            } else {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            }
        }
        break;
    }
    if (obj->thinkStep[1] == 0) {
        if (obj->thinkTimer[0] == 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        } else {
            if (obj->room == gOptionsRoom[0]) {
                obj->thinkTimer[0]--;
            }
            mask = 0xFF9;
        }
    } else {
        mask = 0xFFF;
    }
    if (test_single_actor_goal_interruption_mask(obj, mask)) {
        set_single_actor_action_and_clear_substates(obj, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

/* The partner's step to the player: starts for a place in its own room, or for the player's nearest
   place from another room; walks there, giving up when the player leaves or enters its room; then waits
   roll_random_counter_times_30's frames. 1 while service_inventory_event_mask takes over (or on giving up).
   Both games. */
s32 run_room_wander_follow_goal(DrawObjFull *obj) {
    DrawObjFull *p = &gPlayers[0];
    F3 pos;
    s8 place;
    s32 left;
    s32 room;

    switch (obj->thinkStep[0]) {
    case 0:
        if (obj->room == p->room) {
            obj->thinkStep[1] = 0;
            place = choose_weighted_admitted_room_node(obj, obj->waitPlace, obj->room, 1);
            if (place == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            copy_single_room_node_xyz(pos.v, obj->room, place);
            room = obj->room;
        } else {
            obj->thinkStep[1] = 1;
            pos = *(F3 *)p->pos;
            place = select_position_node_query_mode(p, pos.v, 1);
            if (room_node_has_action_twelve(obj, p->room, gRoomVariant[p->room], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (find_single_cross_room_link_by_triplet(p->room, gRoomVariant[p->room], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            room = p->room;
        }
        if (set_single_actor_navigation_destination(obj, pos.v, room) == -1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 2);
            return 0;
        }
        set_single_actor_action_and_clear_substates(obj, 2);
        obj->holdTimer = 0x3C;
        obj->thinkStep[0]++;
        break;
    case 1:
        left = 0;
        if (obj->room == p->room) {
            if (obj->thinkStep[1] == 1) {
                left = 1;
            }
        } else if (obj->thinkStep[1] == 0) {
            left = 1;
        }
        if (left) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 1;
        }
        obj->navResult = advance_single_actor_navigation(obj);
        if (obj->navResult < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (!(obj->unk1034 & 1) && !positions_not_strictly_within_radius(400.0f, obj->pos, obj->goalPos)) {
            obj->unkFF2[0] = 0;     /* 0xFF2 */
        }
        if (obj->aiStep == 0) {
            if (obj->navResult == 1) {
                obj->inventoryEvents = 0xF;
                if (service_inventory_event_mask(obj)) {
                    return 1;
                }
                obj->thinkStep[0]++;
                obj->thinkTimer[0] = roll_random_counter_times_30(1, 4);
                set_single_actor_action_and_clear_substates(obj, 1);
            } else {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            }
        }
        break;
    case 2:
        if (obj->thinkTimer[0] == 0) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        } else {
            obj->thinkTimer[0]--;
        }
        break;
    }
    if (test_single_actor_goal_interruption_mask(obj, 0xFFF)) {
        set_single_actor_action_and_clear_substates(obj, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

/* Following step toward the first player, by unk100B: 0 (and others) while the status 8 holds,
   1 while that player is in action 0x30 with flag 0x1000000, 2 while in 0x25 (100 away at most, else
   80). Once it faces the player: 0 start_nearby_related_actor_request_and_clear_interaction_bytes_candidate, else holds the stick's second button.
   Both games. */
void maintain_reference_interaction(DrawObjFull *obj) {
    f32 dist = D_00386110[obj->kind][gPlayers[0].kind].dist;
    f32 limit;
    s32 r;
    DrawObjFull *p = gPlayers;
    s32 stop = 0;

    switch (obj->moveSubStep[3]) {
    case 0:
    default:
        if (!(p->status & 8)) {
            stop = 1;
        }
        limit = 80.0f;
        break;
    case 1:
        if (!(p->motionKind == 0x30 && (p->flags & 0x1000000))) {
            stop = 1;
        }
        limit = 80.0f;
        break;
    case 2:
        if (p->motionKind != 0x25) {
            stop = 1;
        }
        limit = 100.0f;
        break;
#ifdef VERSION_F2   /* File 2: unk1008[3] 3, while the player isn't in danger */
    case 3:
        if (p->condition != 2) {
            stop = 1;
        }
        limit = 80.0f;
        break;
#endif
    }
    if (obj->room != p->room) {
        stop = 1;
    }
    if (!(dist <= limit)) {
        stop = 1;
    }
    if (stop) {
        set_single_actor_action_and_clear_substates(obj, 0);
        return;
    }
    obj->wantHeading = get_yaw_between_points(obj->pos, p->pos);
    r = derive_actor_steering_mode(obj, -2);
#ifdef VERSION_F2   /* File 2: then waits out the u16 at 0x10D6 before stopping; holding 0x16, it starts that
                       wait (600-1199 frames, half at 30 a second) instead of calling start_nearby_related_actor_request_and_clear_interaction_bytes_candidate */
    switch (obj->moveSubStep[0]) {
    case 0:
        if ((u16)((u16)((u16)D_00386110[obj->kind][p->kind].angle - obj->wantHeading) + 0x4000) < 0x8000) {
            switch (obj->moveSubStep[3]) {
            case 0:
            case 3:
                if (obj->motionKind == 0x16) {
                    obj->moveSubStep[0]++;
                    FIELD(obj, u16, 0x10D6) = gOptionsHalfRate[0] != 0 ? ((random_number(1) & 0xFFFF) % 600 + 600) / 2
                                                                 : (random_number(1) & 0xFFFF) % 600 + 600;
                } else {
                    start_nearby_related_actor_request_and_clear_interaction_bytes_candidate(obj);
                }
                break;
            case 1:
            case 2:
            default:
                obj->moveSubStep[0]++;
                obj->unkFF2[1] = 1;
                break;
            }
        }
        break;
    default:
        if (FIELD(obj, u16, 0x10D6) == 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
        }
        break;
    }
#else
    if ((u16)((u16)((u16)D_00386110[obj->kind][p->kind].angle - obj->wantHeading) + 0x4000) < 0x8000) {
        switch (obj->moveSubStep[3]) {
        case 0:
            start_nearby_related_actor_request_and_clear_interaction_bytes_candidate(obj);
            break;
        case 1:
        case 2:
        default:
            obj->unkFF2[1] = 1;
            break;
        }
    }
#endif
    apply_actor_steering_flags(obj, r);
}

/* Thinking step: wait, walk to another of the room's places (not unk100C), and repeat until the step's time
   (unk1000[1]) is used up or something calls for attention (test_single_actor_goal_interruption_mask).
   Both games. */
s32 run_single_actor_timed_local_wander_goal(DrawObjFull *obj) {
    F3 pos;
    s8 place;

    switch (obj->thinkStep[0]) {
    case 0:
        obj->thinkStep[0]++;
        obj->thinkTimer[0] = 450;
        obj->thinkTimer[1] = D_00838D80[obj->character];
        obj->holdTimer = 150;
        set_single_actor_action_and_clear_substates(obj, 1);
        break;
    case 1:
        if (obj->thinkTimer[0] != 0) {
            obj->thinkTimer[0]--;
            break;
        }
        obj->thinkStep[0]++;
#ifdef VERSION_F2
        if (obj->weights[4] >= 0xFA) {   /* (0x10F8) */
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
#endif
    case 2:
        place = choose_weighted_admitted_room_node(obj, obj->waitPlace, obj->room, 1);
        if (place == -1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        copy_single_room_node_xyz(pos.v, obj->room, place);
        if (set_single_actor_navigation_destination(obj, pos.v, obj->room) == -1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        set_single_actor_action_and_clear_substates(obj, 2);
        obj->holdTimer = 90;
        obj->thinkStep[0]++;
        break;
    case 3:
        obj->navResult = advance_single_actor_navigation(obj);
        if (obj->navResult < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (obj->aiStep == 0) {
            if (obj->navResult == 1) {
                if (obj->thinkTimer[1] != 0) {
                    obj->thinkStep[0] = 1;
                    obj->thinkTimer[0] = roll_random_counter_times_30(1, 4);
                    set_single_actor_action_and_clear_substates(obj, 1);
                } else {
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                }
            } else {
                obj->thinkTimer[0] = roll_random_counter_times_30(1, 4);
                set_single_actor_action_and_clear_substates(obj, 1);
            }
        }
        break;
    }
    if (obj->thinkTimer[1] != 0) {
        obj->thinkTimer[1]--;
    }
    if (!(obj->unk1034 & 1)) {
        obj->unkFF2[0] = 0;
    }
    if (test_single_actor_goal_interruption_mask(obj, 0xFFF)) {
        set_single_actor_action_and_clear_substates(obj, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

/* While in our room (not action 0x3B): turns until it faces away enough from player 0.
   Both games. */
void turn_actor_toward_reference_actor(DrawObjFull *obj) {
    DrawObjFull *me = &gPlayers[0];
    u16 a;

    if (obj->room == gPlayers[0].room && obj->motionKind != 0x3B) {
        switch (obj->moveSubStep[0]) {
        case 0:
            a = get_yaw_between_points(obj->pos, me->pos);
            if ((u16)((u16)((u16)obj->unk92 - a) + 0x4000) > 0x8000) {
                obj->moveSubStep[0]++;
                obj->wantHeading = a;
            } else {
                set_single_actor_action_and_clear_substates(obj, 0);
            }
            break;
        case 1:
            if ((u16)((u16)((u16)obj->unk92 - obj->wantHeading) + 0x300) < 0x600) {
                set_single_actor_action_and_clear_substates(obj, 0);
            } else {
                apply_actor_steering_flags(obj, 2);
            }
            break;
        }
    }
}

/* Thinking step while down (action 0x3B): every 180 frames (first after 10) Partner_QueueAdLib 2, then 3.
   Both games. */
s32 run_state3b_reaction_goal(DrawObjFull *obj) {
    if (obj->motionKind != 0x3B) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        set_single_actor_action_and_clear_substates(obj, 0);
        return 0;
    } else {
#ifdef VERSION_F2
        if (obj->f2_unk10BA & 0x400) {
            obj->ctrl.pressed = 0x10;
            obj->ctrl.cur = 0x10;
        }
#endif
        if (obj->thinkStep[0] == 0) {
            obj->thinkStep[0]++;
            obj->thinkTimer[0] = 10;
            obj->thinkTimer[1] = 180;
        }
        if (obj->thinkTimer[0] != 0) {
            obj->thinkTimer[0]--;
        } else {
            obj->thinkTimer[0] = obj->thinkTimer[1];
            if (obj->thinkStep[1] == 0) {
                obj->thinkStep[1]++;
                Partner_QueueAdLib(obj, 2);
                return 0;
            } else {
                Partner_QueueAdLib(obj, 3);
            }
        }
    }
    return 0;
}
