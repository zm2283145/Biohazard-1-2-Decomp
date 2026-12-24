// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > aiming_and_keeping_distance.c */
/* SINGLE.BIN, the computer-controlled partner: the smallest steps of a fight: aiming and pulling the trigger, walking
   up to an enemy until it is within reach, and running from one. */
#include "partner_ai.h"
#include "vu0.h"

s32 dispatch_reason2_behavior(DrawObjFull *obj, s32 k);
s32 dispatch_reason3_behavior(DrawObjFull *obj, s32 k);
s32 wait_within_waypoint_radius(DrawObjFull *obj);

/* Runs step k of the table at 0x839CA0
   Both games. */
s32 dispatch_single_control_primitive_by_id(DrawObjFull *obj, s32 k) {
    return jtbl_00839CA0[k](obj, k);
}

/* Looks for the way on (advance_single_actor_navigation into unk105A): 3 when there is none; 4 when, waiting (unkFF6 3-5),
   the place it heads for is a room link; when the way is direct (1) and unkFF8 is 0, starts moving (unk1096
   15 frames; flag 8 when service_inventory_event_mask sets off) and 1; else 0.
   Both games. */
s32 poll_navigation_status(DrawObjFull *obj, s32 quick) {
    obj->navResult = advance_single_actor_navigation(obj);
    if (obj->navResult < 0) {
        return 3;
    }
    if (quick == 0) {
        switch (obj->prevGoal) {
        case 3:
        case 4:
        case 5:
            if (find_single_cross_room_link_by_triplet(obj->room, gRoomVariant[obj->room], obj->nextPlace) != NULL) {
                return 4;
            }
        }
    }
    if (obj->navResult == 1) {
        if (obj->aiStep == 0) {
            obj->inventoryEvents = 15;
            if (service_inventory_event_mask(obj)) {
                obj->aiFlags |= 8;
            }
            return 1;
        }
    }
    return 0;
}

extern f32 kTwoPi;          /* 2 pi */
extern s8 D_00838D60[][4];
extern u8 D_00839AB0[];
s16 func_00346C50(const f32 *a, const f32 *b);

/* Both games. */
static inline f32 AngleRad(s16 a) {
    return kTwoPi * (s32)(u16)a / 65536.0f;
}

/* The partner heads for a place by the watched enemy: kinds 0-2 and 4-6 by its danger distance 0-2,
   toward it or (4-6) away; kind 3 by the player's position, in the player's room. File 2's kind 7 walks
   straight to the player. 0 when it starts walking (step 2), 1 when there is no way or it is there.
   Both games. */
/* match: the point is zeroed through the array and the enemy's place added through its struct view (as the copies
   below use); with one view for both, the compiler keeps the addresses of at[1] and at[2]. */
s32 send_partner_near_enemy(DrawObjFull *obj, s32 kind) {
    DrawObjFull *t = obj->watched;
    f32 at[3];
    f32 to[3];
    s32 which;
    s32 away;
    s32 ang;
    s32 place;

    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        switch (kind) {
        case 0:
        default:
            away = 0;
            which = 0;
            break;
        case 4:
            away = 1;
            which = 0;
            break;
        case 1:
            away = 0;
            which = 1;
            break;
        case 5:
            away = 1;
            which = 1;
            break;
        case 2:
            away = 0;
            which = 2;
            break;
        case 6:
            away = 1;
            which = 2;
            break;
        }
        at[0] = 0;
        at[1] = 0;
        at[2] = 100.0f * (&D_00838D60[0][which])[D_00839AB0[t->kind] * 4];
        ang = func_00346C50(t->pos, obj->pos);
        if (away) {
            ang = (s16)(ang - 0x8000);
        }
        flvecRotY(at, AngleRad(ang));
        ((F3 *)at)->v[0] += t->pos[0];
        ((F3 *)at)->v[1] += t->pos[1];
        ((F3 *)at)->v[2] += t->pos[2];
        break;
    case 3:
        if (obj->room != gOptionsRoom[0]) {
            return 1;
        }
        *(F3 *)at = *(F3 *)gPlayers[0].pos;
        break;
#ifdef VERSION_F2
    case 7:
        if (obj->room != gOptionsRoom[0]) {
            return 1;
        }
        *(F3 *)at = *(F3 *)gPlayers[0].pos;
        if (set_single_actor_navigation_destination(obj, at, obj->room) == -1) {
            return 1;
        }
        set_single_actor_action_and_clear_substates(obj, 2);
        return 0;
#endif
    default:
        return 1;
    }
    place = find_clear_room_node_beyond_range(obj, at, which);
    if (place == -1) {
        return 1;
    }
    if (obj->waitPlace == place) {
        return 1;
    }
    copy_single_room_node_xyz(to, obj->room, place);
    if (set_single_actor_navigation_destination(obj, to, obj->room) == -1) {
        return 1;
    }
    set_single_actor_action_and_clear_substates(obj, 2);
    return 0;
}

/* The moving step: runs the table entry for the thinking step's next state (unk103B), then ends it (flag 4).
   Both games. */
void run_action3_behavior_dispatch(DrawObjFull *obj) {
    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
        obj->moveSubStep[1] = 0;
        obj->moveSubStep[2] = 0;
        obj->moveSubStep[3] = 0;
    case 1:
        switch (obj->unk103B) {
        case 1:
        case 4:
        case 5:
        case 6:
            if (dispatch_single_control_primitive_by_id(obj, obj->unk103F)) {
                obj->moveSubStep[0] = 0xFF;
            }
            break;
        case 2:
            if (dispatch_reason2_behavior(obj, obj->unk103F)) {
                obj->moveSubStep[0] = 0xFF;
            }
            break;
        case 3:
            if (dispatch_reason3_behavior(obj, obj->unk103F)) {
                obj->moveSubStep[0] = 0xFF;
            }
            break;
        default:
            obj->moveSubStep[0] = 0xFF;
            break;
        }
        break;
    default:
        obj->moveSubStep[0] = 0xFF;
        break;
    }
    if (obj->moveSubStep[0] == 0xFF) {
        obj->aiFlags |= 4;
        obj->unk103B = 0;
        set_single_actor_action_and_clear_substates(obj, 0);
        obj->moveSubStep[0] = 0;
    }
}

/* Not done.
   Both games. */
s32 control_primitive0_stub(void) {
    return 0;
}

/* Sub-step: holds button 0x400 until action 0x80, then until the second action step or a weapon without
   flag 2.
   Both games. */
s32 hold_control_400_until_state_change(DrawObjFull *obj) {
    switch (obj->moveSubStep[2]) {
    case 0:
        obj->moveSubStep[2]++;
    case 1:
        obj->ctrl.cur |= 0x400;
        if (obj->motionKind == 0x80) {
            obj->moveSubStep[2]++;
        }
        break;
    case 2:
        obj->ctrl.cur |= 0x400;
        if (obj->act[1] == 1) {
            obj->moveSubStep[2] = 0xFF;
        }
        if (!(gWeapons[(u16)obj->weaponKind].flags & 2)) {
            obj->moveSubStep[2] = 0xFF;
        }
        break;
    default:
        obj->moveSubStep[2] = 0xFF;
        break;
    }
    if (obj->moveSubStep[2] == 0xFF) {
        obj->ctrl.cur |= 0x400;
        obj->moveSubStep[2] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: waits for action 0.
   Both games. */
s32 wait_single_actor_dynamic_state_zero(DrawObjFull *obj) {
    switch (obj->moveSubStep[2]) {
    case 0:
        obj->moveSubStep[2]++;
    case 1:
        if (obj->motionKind != 0) {
            break;
        }
    default:
        obj->moveSubStep[2] = 0xFF;
        break;
    }
    if (obj->moveSubStep[2] == 0xFF) {
        obj->moveSubStep[2] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: table entries 1, then 2 unk1042 times, then 3.
   Both games. */
s32 sequence_control_prepare_repeat(DrawObjFull *obj) {
    switch (obj->moveSubStep[1]) {
    case 0:
        obj->moveSubStep[1]++;
    case 1:
        if (dispatch_single_control_primitive_by_id(obj, 1)) {
            obj->moveSubStep[1]++;
        }
        break;
    case 2:
        if (obj->unk1042 == 0) {
            obj->moveSubStep[1]++;
            break;
        }
        if (dispatch_single_control_primitive_by_id(obj, 2)) {
            if (obj->unk1042 == 0) {
                obj->moveSubStep[1]++;
                break;
            }
            obj->unk1042--;
        }
        break;
    case 3:
        if (dispatch_single_control_primitive_by_id(obj, 3)) {
            obj->moveSubStep[1]++;
        }
        break;
    default:
        obj->moveSubStep[1] = 0xFF;
        break;
    }
    if (obj->moveSubStep[1] == 0xFF) {
        obj->moveSubStep[1] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: walks up to the watched character (backing off when it is behind); 2 when it is within reach.
   Both games. */
s32 approach_target_until_near(DrawObjFull *obj) {
    DrawObjFull *t = obj->watched;
    f32 dx;
    f32 dz;
    s16 a;

    if (t == NULL) {
        return 2;
    }
    switch (obj->moveSubStep[2]) {
    case 0:
        obj->moveSubStep[2]++;
    case 1:
        if (single_target_within_descriptor_reach(obj)) {
            obj->moveSubStep[2] = 0xFF;
            break;
        }
        dx = t->pos[0] - obj->pos[0];
        dz = t->pos[2] - obj->pos[2];
        if (dx * dx + dz * dz < 100.0f) {
            return 2;
        }
        if (obj->motionKind != 5) {
            a = func_00346C50(obj->pos, t->pos);
            if ((u16)(a - obj->unk92 + 0x4000) >= 0x8000) {
                obj->ctrl.prev[0] = 0;
                obj->ctrl.cur = 0x12;
                obj->ctrl.pressed = 0x12;
            } else {
                obj->ctrl.cur |= 0x11;
                obj->unk92 = a;
            }
        }
        break;
    default:
        obj->moveSubStep[2] = 0xFF;
        break;
    }
    if (obj->moveSubStep[2] == 0xFF) {
        obj->moveSubStep[2] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: table entry 5 (2: give up the whole step), entry 1, entry 2 unk1042 times, entry 3.
   Both games. */
s32 sequence_approach_and_control(DrawObjFull *obj) {
    switch (obj->moveSubStep[1]) {
    case 0:
        obj->moveSubStep[1]++;
    case 1:
        switch (dispatch_single_control_primitive_by_id(obj, 5)) {
        case 0:
            break;
        case 1:
            obj->moveSubStep[1]++;
            break;
        case 2:
        default:
            obj->moveSubStep[0] = 0xFF;
            obj->moveSubStep[1] = 0xFF;
            break;
        }
        break;
    case 2:
        if (dispatch_single_control_primitive_by_id(obj, 1)) {
            obj->moveSubStep[1]++;
        }
        break;
    case 3:
        if (obj->unk1042 == 0) {
            obj->moveSubStep[1]++;
            break;
        }
        if (dispatch_single_control_primitive_by_id(obj, 2)) {
            if (obj->unk1042 == 0) {
                obj->moveSubStep[1]++;
                break;
            }
            obj->unk1042--;
        }
        break;
    case 4:
        if (dispatch_single_control_primitive_by_id(obj, 3)) {
            obj->moveSubStep[1] = 0xFF;
        }
        break;
    default:
        obj->moveSubStep[1] = 0xFF;
        break;
    }
    if (obj->moveSubStep[1] == 0xFF) {
        obj->moveSubStep[1] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: entry 1, hold the aim until in reach (single_target_within_descriptor_reach) or the time limit (unk1046) ends, entry 2
   unk1042 times, entry 3.
   Both games. */
s32 sequence_timed_control_repeat(DrawObjFull *obj) {
    switch (obj->moveSubStep[1]) {
    case 0:
        obj->moveSubStep[1]++;
    case 1:
        if (dispatch_single_control_primitive_by_id(obj, 1)) {
            obj->moveSubStep[1]++;
        }
        break;
    case 2:
        obj->ctrl.cur |= 0x400;
        obj->ctrl.pressed |= 0x800;
        if (single_target_within_descriptor_reach(obj)) {
            obj->moveSubStep[1]++;
            break;
        }
        if (*(u16 *)obj->unk1046 == 0) {
            obj->moveSubStep[1] = 4;
            break;
        }
        (*(u16 *)obj->unk1046)--;
        break;
    case 3:
        if (obj->unk1042 == 0) {
            obj->moveSubStep[1]++;
            break;
        }
        if (dispatch_single_control_primitive_by_id(obj, 2)) {
            if (obj->unk1042 == 0) {
                obj->moveSubStep[1]++;
                break;
            }
            obj->unk1042--;
        }
        break;
    case 4:
        if (dispatch_single_control_primitive_by_id(obj, 3)) {
            obj->moveSubStep[1]++;
        }
        break;
    default:
        obj->moveSubStep[1] = 0xFF;
        break;
    }
    if (obj->moveSubStep[1] == 0xFF) {
        obj->moveSubStep[1] = 0;
        return 1;
    }
    return 0;
}

/* Not done.
   Both games. */
s32 reason3_behavior_stub(void) {
    return 0;
}

/* Sub-step: runs away from the watched thing while it is within 1000.
   Both games. */
s32 move_single_actor_away_from_target(DrawObjFull *obj) {
    DrawObjFull *t = obj->watched;

    if (t == NULL) {
        obj->moveSubStep[1] = 0xFF;
    }
    switch (obj->moveSubStep[1]) {
    case 0:
        obj->moveSubStep[1]++;
        obj->unk92 = func_00346C50(obj->pos, t->pos) + 0x8000;
    case 1:
        if (gPlayerRelations[obj->kind][t->index].dist > 1000.0f) {
            obj->moveSubStep[1] = 0xFF;
        } else {
            obj->ctrl.cur |= 0x11;
            obj->unk92 = func_00346C50(obj->pos, t->pos) + 0x8000;
        }
        break;
    default:
        obj->moveSubStep[1] = 0xFF;
        break;
    }
    if (obj->moveSubStep[1] == 0xFF) {
        obj->moveSubStep[1] = 0;
        return 1;
    }
    return 0;
}

/* Nothing to do: done.
   Both games. */
s32 reason3_behavior2_complete(void) {
    return 1;
}

/* Nothing to do: done.
   Both games. */
s32 reason3_behavior3_complete(void) {
    return 1;
}

/* Nothing to do: done.
   Both games. */
s32 reason3_behavior4_complete(void) {
    return 1;
}

/* Not done.
   Both games. */
s32 single_reason_two_behavior_pending_stub(void) {
    return 0;
}

/* wait_within_waypoint_radius.
   Both games. */
s32 reason2_behavior1_arrival_thunk(DrawObjFull *obj) {
    return wait_within_waypoint_radius(obj);
}

/* Sub-step: until within 50 of unk101C.
   Both games. */
s32 wait_within_waypoint_radius(DrawObjFull *obj) {
    switch (obj->moveSubStep[1]) {
    case 0:
        obj->moveSubStep[1]++;
    case 1:
        if (!positions_not_strictly_within_radius(50.0f, obj->pos, obj->nextPos)) {
            obj->moveSubStep[1] = 0xFF;
        }
        break;
    default:
        obj->moveSubStep[1] = 0xFF;
        break;
    }
    if (obj->moveSubStep[1] == 0xFF) {
        obj->moveSubStep[1] = 0;
        return 1;
    }
    return 0;
}

/* Runs entry k of the table at 0x839CC0.
   Both games. */
s32 dispatch_reason2_behavior(DrawObjFull *obj, s32 k) {
    return jtbl_00839CC0[k](obj, k);
}

/* Runs entry k of the table at 0x839CF0.
   Both games. */
s32 dispatch_reason3_behavior(DrawObjFull *obj, s32 k) {
    return jtbl_00839CF0[k](obj, k);
}

/* 1 for type other than 0, or with nothing in hand while the next state is 6.
   Both games. */
s32 single_actor_special_reason_or_slot_flag(DrawObjFull *obj) {
    if (obj->type != 0) {
        return 1;
    }
    if (obj->handItem == 0 && obj->unk103B == 6) {
        return 1;
    }
    return 0;
}

/* Control primitives and the two groups of movement behaviours. */
PartnerStep jtbl_00839CA0[] = {
    (PartnerStep)control_primitive0_stub,
    (PartnerStep)hold_control_400_until_state_change,
    (PartnerStep)run_control_400_trigger_repeat,
    (PartnerStep)wait_single_actor_dynamic_state_zero,
    (PartnerStep)sequence_control_prepare_repeat,
    (PartnerStep)approach_target_until_near,
    (PartnerStep)sequence_approach_and_control,
    (PartnerStep)sequence_timed_control_repeat,
};

PartnerStep jtbl_00839CC0[] = {
    (PartnerStep)single_reason_two_behavior_pending_stub,
    (PartnerStep)reason2_behavior1_arrival_thunk,
    (PartnerStep)wait_within_waypoint_radius,
    (PartnerStep)single_reason_two_behavior_pending_stub,
    (PartnerStep)single_reason_two_behavior_pending_stub,
    (PartnerStep)single_reason_two_behavior_pending_stub,
    (PartnerStep)single_reason_two_behavior_pending_stub,
    (PartnerStep)single_reason_two_behavior_pending_stub,
    (PartnerStep)single_reason_two_behavior_pending_stub,
    (PartnerStep)single_reason_two_behavior_pending_stub,
};

PartnerStep jtbl_00839CF0[] = {
    (PartnerStep)reason3_behavior_stub,
    (PartnerStep)move_single_actor_away_from_target,
    (PartnerStep)reason3_behavior2_complete,
    (PartnerStep)reason3_behavior3_complete,
    (PartnerStep)reason3_behavior4_complete,
    (PartnerStep)reason3_behavior_stub,
    (PartnerStep)reason3_behavior_stub,
    (PartnerStep)reason3_behavior_stub,
    (PartnerStep)reason3_behavior_stub,
    (PartnerStep)reason3_behavior_stub,
};
