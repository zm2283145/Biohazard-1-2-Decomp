// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > following_and_waiting.c */
/* SINGLE.BIN, the computer-controlled partner: the goals that keep it near the player: following, walking to where the
   player is, waiting, wandering about a room, and what it does while it is down itself. */
#include "partner_ai.h"

void start_nearby_related_actor_request_and_clear_interaction_bytes_candidate(DrawObjFull *obj);

#ifdef VERSION_F2
extern u8 D_003137AC[];         /* (File 2's options, +0xC) 1: 30 frames a second */
#endif

extern u16 D_00838D80[];

/* A random wait: 1-hi (at least lo) half-seconds, in frames. */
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
   (to select_position_node_query_mode's place when unkFFF), waits (movement 7) within 80 or 100 of it. */
s32 run_reference_state_goal(DrawObjFull *obj) {
    f32 dist = D_00386110[obj->kind][D_00476DD0[0].kind].dist;
    f32 limit;
    DrawObjFull *p = D_00476DD0;
    s32 stop = 0;
    F3 pos;
    s8 place;

    switch (obj->unkFFC[3]) {
    case 0:
    default:
        if (!(p->unkBA0 & 8)) {
            stop = 1;
        }
        limit = 80.0f;
        break;
    case 1:
        if (!(p->unk54F == 0x30 && (p->unkBA4 & 0x1000000))) {
            stop = 1;
        }
        limit = 80.0f;
        break;
    case 2:
        if (p->unk54F != 0x25) {
            stop = 1;
        }
        limit = 100.0f;
        break;
    }
    if (obj->unk1E2 != p->unk1E2) {
        stop = 1;
    }
    if (stop) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        set_single_actor_action_and_clear_substates(obj, 0);
        return 0;
    }
    switch (obj->unkFFC[0]) {
    case 0:
        if (dist <= limit) {
            obj->unkFFC[0] = 3;
            set_single_actor_action_and_clear_substates(obj, 7);
            obj->unk1008[3] = obj->unkFFC[3];
        } else {
            obj->unkFFC[0]++;
            pos = *(F3 *)p->unk38;
            if (obj->unkFFC[3] != 0) {
                place = select_position_node_query_mode(p, pos.v, 1);
                if (place == -1) {
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                    return 0;
                }
                copy_single_room_node_xyz(pos.v, p->unk1E2, place);
            }
            if (set_single_actor_navigation_destination(obj, pos.v, p->unk1E2) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            set_single_actor_action_and_clear_substates(obj, 2);
        }
        break;
    case 1:
        obj->unk105A = advance_single_actor_navigation(obj);
        if (obj->unk105A < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (dist <= limit) {
            obj->unkFFC[0]++;
            set_single_actor_action_and_clear_substates(obj, 7);
            obj->unk1008[3] = obj->unkFFC[3];
        } else if (obj->unk105A == 1 && obj->unkFF8 == 0) {
            obj->unkFFC[0] = 0;
        }
        break;
    case 2:
        if (!(dist <= limit)) {
            obj->unkFFC[0] = 0;
        }
        break;
    }
    if (test_single_actor_goal_interruption_mask(obj, 0x9BE)) {
        set_single_actor_action_and_clear_substates(obj, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

/* The partner's step to the player's place: every 90 frames counts unkFFC[1] up (queue_single_actor_reaction_from_policy 4 once
   it has), starts toward the player's nearest place when in the player's room, and walks there. 1 while
   service_inventory_event_mask takes over. */
s32 run_flag8_reference_nav_goal(DrawObjFull *obj) {
    DrawObjFull *p = &D_00476DD0[0];
    F3 pos;
    s32 place;

    if (obj->unk54F == 0x3B) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0xE);
        set_single_actor_action_and_clear_substates(obj, 0);
        return 0;
    }
    if (!(obj->unkBA0 & 8)) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        set_single_actor_action_and_clear_substates(obj, 0);
        return 0;
    }
    if (obj->unk1000[0] != 0) {
        obj->unk1000[0]--;
    } else {
        obj->unk1000[0] = 0x5A;
        if (obj->unkFFC[1] != 0) {
            queue_single_actor_reaction_from_policy(obj, 4);
        } else {
            obj->unkFFC[1]++;
        }
    }
    switch (obj->unkFFC[0]) {
    case 0:
        obj->unkFFC[0]++;
        obj->unk1096 = 2;
        if (service_inventory_event_mask(obj)) {
            return 1;
        }
        /* fallthrough */
    case 1:
        if (obj->unk1E2 != p->unk1E2) {
            break;
        }
        pos = *(F3 *)p->unk38;
        place = select_position_node_query_mode(obj, pos.v, 1);
        if (room_node_has_action_twelve(obj, obj->unk1E2, D_0048AEB0[obj->unk1E2], place)) {
            return 0;
        }
        if (find_single_cross_room_link_by_triplet(obj->unk1E2, D_0048AEB0[obj->unk1E2], place)) {
            return 0;
        }
        if (obj->unk100C == place) {
            return 0;
        }
        copy_single_room_node_xyz(pos.v, obj->unk1E2, place);
        if (set_single_actor_navigation_destination(obj, pos.v, obj->unk1E2) == -1) {
            return 0;
        }
        set_single_actor_action_and_clear_substates(obj, 2);
        obj->unkFFC[0]++;
        /* fallthrough */
    case 2:
        obj->unk105A = advance_single_actor_navigation(obj);
        if (obj->unk105A < 0) {
            return 0;
        }
        if (obj->unk105A == 1 && obj->unkFF8 == 0) {
            obj->unkFFC[0] = 1;
        }
        break;
    }
    return 0;
}

/* Thinking step: go to a place (0: pick and set off, 1: on the way, 2: wait there). */
s32 func_00823FF0(DrawObjFull *obj) {
    s32 done = 0;
    s8 place;
    f32 pos[4];

    switch (obj->unkFFC[0]) {
    case 0:
        place = choose_weighted_admitted_room_node(obj, obj->unk100C, obj->unk1E2, 0);
        if (place == -1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        copy_single_room_node_xyz(pos, obj->unk1E2, place);
        if (set_single_actor_navigation_destination(obj, pos, obj->unk1E2) == -1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        set_single_actor_action_and_clear_substates(obj, 2);
        obj->unk1070 = 60;
        obj->unkFFC[0]++;
        break;
    case 1:
        obj->unk105A = advance_single_actor_navigation(obj);
        if (obj->unk105A < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (!(obj->unk1034 & 1) && positions_not_strictly_within_radius(400.0f, obj->unk38, obj->unk1010) == 0) {
            obj->unkFF2[0] = 0;
        }
        if (find_single_cross_room_link_by_triplet(obj->unk1058, D_0048AEB0[obj->unk1058], obj->unk100D) != 0) {
            if (obj->unk1E2 != obj->unk1058) {
                done = 1;
            }
        } else if (obj->unkFF8 == 0) {
            if (obj->unk105A == 1) {
                obj->unk1096 = 15;
                if (service_inventory_event_mask(obj) != 0) {
                    return 1;
                }
                obj->unkFFC[0]++;
                obj->unk1000[0] = roll_random_counter_times_30(1, 4);
            } else {
                done = 1;
            }
        }
        break;
    case 2:
        if (obj->unk1000[0] == 0) {
            done = 1;
        } else {
            obj->unk1000[0]--;
        }
        break;
    }
#ifdef VERSION_F2   /* File 2: holding 0x16, 0x100E follows the u16 at 0x10D6 */
    if (obj->unk54F == 0x16) {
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
/* @bug: mask is not set when unk1000[0] has just run out; test_single_actor_goal_interruption_mask gets what the register held. */
s32 run_reference_offset_follow_goal(DrawObjFull *obj) {
    s32 mask;
    DrawObjFull *p = &D_00476DD0[0];
    f32 dist = D_00386110[obj->kind][D_00476DD0[0].kind].dist;
    F3 pos;
    s32 out;
    s8 place;

    switch (obj->unkFFC[0]) {
    case 0:
        if (!(dist <= 300.0f) || obj->unk1E2 != p->unk1E2) {
            obj->unkFFC[1] = 0;
            pos = *(F3 *)p->unk38;
            if (obj->kind & 1) {
                pos.v[2] -= 100.0f;
            } else {
                pos.v[2] += 100.0f;
            }
            if (test_nav_segment_collision(p->unk38, pos.v, (u16 *)&out)) {
                pos = *(F3 *)p->unk38;
            }
            place = select_position_node_query_mode(p, pos.v, 2);
            if (room_node_has_action_twelve(obj, p->unk1E2, D_0048AEB0[p->unk1E2], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (find_single_cross_room_link_by_triplet(p->unk1E2, D_0048AEB0[p->unk1E2], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (obj->unk1E2 == p->unk1E2 && obj->unk100C == place) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            copy_single_room_node_xyz(pos.v, p->unk1E2, place);
            if (set_single_actor_navigation_destination(obj, pos.v, p->unk1E2) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 2);
                return 0;
            }
            set_single_actor_action_and_clear_substates(obj, 2);
            obj->unk1070 = 0x3C;
            obj->unk1000[0] = 0x12C;
        } else {
            obj->unkFFC[1] = 1;
            pos = *(F3 *)p->unk38;
            if (obj->kind & 1) {
                pos.v[2] -= 100.0f;
            } else {
                pos.v[2] += 100.0f;
            }
            if (test_nav_segment_collision(p->unk38, pos.v, (u16 *)&out)) {
                pos = *(F3 *)p->unk38;
            }
            place = select_position_node_query_mode(p, pos.v, 2);
            if (place == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (room_node_has_action_twelve(obj, p->unk1E2, D_0048AEB0[p->unk1E2], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (find_single_cross_room_link_by_triplet(p->unk1E2, D_0048AEB0[p->unk1E2], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (obj->unk100C == place) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            copy_single_room_node_xyz(pos.v, p->unk1E2, place);
            if (set_single_actor_navigation_destination(obj, pos.v, p->unk1E2) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 2);
                return 0;
            }
            set_single_actor_action_and_clear_substates(obj, 2);
            if (!(obj->unk1034 & 1)) {
                obj->unkFF2[0] = 0;
            }
            obj->unk1070 = 0x3C;
        }
        obj->unkFFC[0]++;
        break;
    case 1:
        if (obj->unkFFC[1] == 0 && obj->unk103A == 0 && dist <= 300.0f && !test_single_actor_busy_state(obj)) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 1;
        }
        obj->unk105A = advance_single_actor_navigation(obj);
        if (obj->unk105A < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (obj->unkFF8 == 0) {
            if (obj->unk105A == 1) {
                obj->unk1096 = 0xF;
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
    if (obj->unkFFC[1] == 0) {
        if (obj->unk1000[0] == 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        } else {
            if (obj->unk1E2 == D_003065AC[0]) {
                obj->unk1000[0]--;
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
   roll_random_counter_times_30's frames. 1 while service_inventory_event_mask takes over (or on giving up). */
s32 run_room_wander_follow_goal(DrawObjFull *obj) {
    DrawObjFull *p = &D_00476DD0[0];
    F3 pos;
    s8 place;
    s32 left;
    s32 room;

    switch (obj->unkFFC[0]) {
    case 0:
        if (obj->unk1E2 == p->unk1E2) {
            obj->unkFFC[1] = 0;
            place = choose_weighted_admitted_room_node(obj, obj->unk100C, obj->unk1E2, 1);
            if (place == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            copy_single_room_node_xyz(pos.v, obj->unk1E2, place);
            room = obj->unk1E2;
        } else {
            obj->unkFFC[1] = 1;
            pos = *(F3 *)p->unk38;
            place = select_position_node_query_mode(p, pos.v, 1);
            if (room_node_has_action_twelve(obj, p->unk1E2, D_0048AEB0[p->unk1E2], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (find_single_cross_room_link_by_triplet(p->unk1E2, D_0048AEB0[p->unk1E2], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            room = p->unk1E2;
        }
        if (set_single_actor_navigation_destination(obj, pos.v, room) == -1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 2);
            return 0;
        }
        set_single_actor_action_and_clear_substates(obj, 2);
        obj->unk1070 = 0x3C;
        obj->unkFFC[0]++;
        break;
    case 1:
        left = 0;
        if (obj->unk1E2 == p->unk1E2) {
            if (obj->unkFFC[1] == 1) {
                left = 1;
            }
        } else if (obj->unkFFC[1] == 0) {
            left = 1;
        }
        if (left) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 1;
        }
        obj->unk105A = advance_single_actor_navigation(obj);
        if (obj->unk105A < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (!(obj->unk1034 & 1) && !positions_not_strictly_within_radius(400.0f, obj->unk38, obj->unk1010)) {
            obj->unkFF2[0] = 0;     /* 0xFF2 */
        }
        if (obj->unkFF8 == 0) {
            if (obj->unk105A == 1) {
                obj->unk1096 = 0xF;
                if (service_inventory_event_mask(obj)) {
                    return 1;
                }
                obj->unkFFC[0]++;
                obj->unk1000[0] = roll_random_counter_times_30(1, 4);
                set_single_actor_action_and_clear_substates(obj, 1);
            } else {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            }
        }
        break;
    case 2:
        if (obj->unk1000[0] == 0) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        } else {
            obj->unk1000[0]--;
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
   80). Once it faces the player: 0 start_nearby_related_actor_request_and_clear_interaction_bytes_candidate, else holds the stick's second button. */
void maintain_reference_interaction(DrawObjFull *obj) {
    f32 dist = D_00386110[obj->kind][D_00476DD0[0].kind].dist;
    f32 limit;
    s32 r;
    DrawObjFull *p = D_00476DD0;
    s32 stop = 0;

    switch (obj->unk1008[3]) {
    case 0:
    default:
        if (!(p->unkBA0 & 8)) {
            stop = 1;
        }
        limit = 80.0f;
        break;
    case 1:
        if (!(p->unk54F == 0x30 && (p->unkBA4 & 0x1000000))) {
            stop = 1;
        }
        limit = 80.0f;
        break;
    case 2:
        if (p->unk54F != 0x25) {
            stop = 1;
        }
        limit = 100.0f;
        break;
#ifdef VERSION_F2   /* File 2: unk1008[3] 3, while the player isn't in danger */
    case 3:
        if (p->unkB9B != 2) {
            stop = 1;
        }
        limit = 80.0f;
        break;
#endif
    }
    if (obj->unk1E2 != p->unk1E2) {
        stop = 1;
    }
    if (!(dist <= limit)) {
        stop = 1;
    }
    if (stop) {
        set_single_actor_action_and_clear_substates(obj, 0);
        return;
    }
    obj->unk1038 = func_00340140(obj->unk38, p->unk38);
    r = derive_actor_steering_mode(obj, -2);
#ifdef VERSION_F2   /* File 2: then waits out the u16 at 0x10D6 before stopping; holding 0x16, it starts that
                       wait (600-1199 frames, half at 30 a second) instead of calling start_nearby_related_actor_request_and_clear_interaction_bytes_candidate */
    switch (obj->unk1008[0]) {
    case 0:
        if ((u16)((u16)((u16)D_00386110[obj->kind][p->kind].angle - obj->unk1038) + 0x4000) < 0x8000) {
            switch (obj->unk1008[3]) {
            case 0:
            case 3:
                if (obj->unk54F == 0x16) {
                    obj->unk1008[0]++;
                    FIELD(obj, u16, 0x10D6) = D_003137AC[0] != 0 ? ((random_number(1) & 0xFFFF) % 600 + 600) / 2
                                                                 : (random_number(1) & 0xFFFF) % 600 + 600;
                } else {
                    start_nearby_related_actor_request_and_clear_interaction_bytes_candidate(obj);
                }
                break;
            case 1:
            case 2:
            default:
                obj->unk1008[0]++;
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
    if ((u16)((u16)((u16)D_00386110[obj->kind][p->kind].angle - obj->unk1038) + 0x4000) < 0x8000) {
        switch (obj->unk1008[3]) {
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
   (unk1000[1]) is used up or something calls for attention (test_single_actor_goal_interruption_mask). */
s32 run_single_actor_timed_local_wander_goal(DrawObjFull *obj) {
    F3 pos;
    s8 place;

    switch (obj->unkFFC[0]) {
    case 0:
        obj->unkFFC[0]++;
        obj->unk1000[0] = 450;
        obj->unk1000[1] = D_00838D80[obj->unkB98];
        obj->unk1070 = 150;
        set_single_actor_action_and_clear_substates(obj, 1);
        break;
    case 1:
        if (obj->unk1000[0] != 0) {
            obj->unk1000[0]--;
            break;
        }
        obj->unkFFC[0]++;
#ifdef VERSION_F2
        if (obj->unk10D0[0] >= 0xFA) {   /* (0x10F8) */
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
#endif
    case 2:
        place = choose_weighted_admitted_room_node(obj, obj->unk100C, obj->unk1E2, 1);
        if (place == -1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        copy_single_room_node_xyz(pos.v, obj->unk1E2, place);
        if (set_single_actor_navigation_destination(obj, pos.v, obj->unk1E2) == -1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        set_single_actor_action_and_clear_substates(obj, 2);
        obj->unk1070 = 90;
        obj->unkFFC[0]++;
        break;
    case 3:
        obj->unk105A = advance_single_actor_navigation(obj);
        if (obj->unk105A < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (obj->unkFF8 == 0) {
            if (obj->unk105A == 1) {
                if (obj->unk1000[1] != 0) {
                    obj->unkFFC[0] = 1;
                    obj->unk1000[0] = roll_random_counter_times_30(1, 4);
                    set_single_actor_action_and_clear_substates(obj, 1);
                } else {
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                }
            } else {
                obj->unk1000[0] = roll_random_counter_times_30(1, 4);
                set_single_actor_action_and_clear_substates(obj, 1);
            }
        }
        break;
    }
    if (obj->unk1000[1] != 0) {
        obj->unk1000[1]--;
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

/* While in our room (not action 0x3B): turns until it faces away enough from player 0. */
void turn_actor_toward_reference_actor(DrawObjFull *obj) {
    DrawObjFull *me = &D_00476DD0[0];
    u16 a;

    if (obj->unk1E2 == D_00476DD0[0].unk1E2 && obj->unk54F != 0x3B) {
        switch (obj->unk1008[0]) {
        case 0:
            a = func_00340140(obj->unk38, me->unk38);
            if ((u16)((u16)((u16)obj->unk92 - a) + 0x4000) > 0x8000) {
                obj->unk1008[0]++;
                obj->unk1038 = a;
            } else {
                set_single_actor_action_and_clear_substates(obj, 0);
            }
            break;
        case 1:
            if ((u16)((u16)((u16)obj->unk92 - obj->unk1038) + 0x300) < 0x600) {
                set_single_actor_action_and_clear_substates(obj, 0);
            } else {
                apply_actor_steering_flags(obj, 2);
            }
            break;
        }
    }
}

/* Thinking step while down (action 0x3B): every 180 frames (first after 10) queue_single_actor_reaction_from_policy 2, then 3. */
s32 run_state3b_reaction_goal(DrawObjFull *obj) {
    if (obj->unk54F != 0x3B) {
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
        if (obj->unkFFC[0] == 0) {
            obj->unkFFC[0]++;
            obj->unk1000[0] = 10;
            obj->unk1000[1] = 180;
        }
        if (obj->unk1000[0] != 0) {
            obj->unk1000[0]--;
        } else {
            obj->unk1000[0] = obj->unk1000[1];
            if (obj->unkFFC[1] == 0) {
                obj->unkFFC[1]++;
                queue_single_actor_reaction_from_policy(obj, 2);
                return 0;
            } else {
                queue_single_actor_reaction_from_policy(obj, 3);
            }
        }
    }
    return 0;
}
