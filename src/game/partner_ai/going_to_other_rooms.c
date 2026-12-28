// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > going_to_other_rooms.c */
/* SINGLE.BIN, the computer-controlled partner: going through doors and passages, and what it does while it is in a room
   the player is not in, where its moves are only timed and not shown. */
#include "partner_ai.h"

void start_action_one_for_request(DrawObjFull *obj, u8 a);
void func_006CCDA0(DrawObjFull *obj);

#ifdef VERSION_F2
#define STATUS_HELD 0x40    /* the status bit skipping relocate_single_actor_to_admitted_plain_node_candidate (File 1: 0x20) */
#define STATUS_KEEP 0xD7FFE7FF
void func_00635950(DrawObjFull *obj);
#else
#define STATUS_HELD 0x20
#define STATUS_KEEP 0xDBD7FFFF
#endif

s32 query_or_execute_single_cross_room_action_candidate(DrawObjFull *obj, s32 how);
void apply_room_transition_effects(void *p, s32 room, s32 here);

/* Goes through the way's door or passage; through stays set when there is none (the original has the
   code once per kind of way). */
#define GO_THROUGH() \
    do { \
        through = 1; \
        if ((at = query_or_execute_single_cross_room_action_candidate(obj, 0)) != -1) { \
            through = 0; \
            apply_room_transition_effects(obj, room, at); \
            if (obj->hp != 0) { \
                query_or_execute_single_cross_room_action_candidate(obj, 1); \
                if (obj->navResult == 0 && obj->room == obj->goalRoom) { \
                    obj->navResult = 1; \
                    obj->moveWay = 0; \
                } \
            } else { \
                relocate_single_actor_to_admitted_plain_node_candidate(obj); \
                obj->navResult = 1; \
            } \
        } \
    } while (0)

s32 lookup_policy_value(s32 key, s32 a, s32 b, s32 col);
extern u16 gOptionsScenario[];
extern u8 gGameDifficulty[];
extern s8 D_0023B978[4];         /* by unk10A8: the step gate_actor_health_adjustment_and_refresh_remote_class_candidate counts */

#ifdef VERSION_F2
s32 gate_actor_health_adjustment_and_refresh_remote_class_candidate(DrawObjFull *o, s16 dmg, s32 a);
#else
s32 gate_actor_health_adjustment_and_refresh_remote_class_candidate(DrawObjFull *o, u16 dmg, s32 a);
#endif

/* Per key (a room and variant): rows of (a, b) with four values, ending with a == 0xFF. */
typedef struct {
    u8 a;
    u8 b;
#ifdef VERSION_F2
    u8 f2_unk2;
#endif
    u8 val[4];
} WayRow;

typedef struct {
    s32 key;            /* -1 ends */
    WayRow *rows;
} WayTable;

extern WayTable D_008391A0[];
void Actor_PlaceFromRoomData(DrawObjFull *obj, u16 room, u8 id, u8 kind);
void Player_RoomStartOwn(DrawObjFull *obj);

#ifndef VERSION_F2
u32 D_00838D90[44] = {
    0x00000001U, 0x01010000U, 0x04030201U, 0x03020002U, 0x00030504U, 0x02010100U, 0x00000004U, 0x00050000U,
    0x05040303U, 0x01000006U, 0x00070201U, 0x04030201U, 0x03020008U, 0x000A0503U, 0x00000000U, 0x0000000BU,
    0x000C0000U, 0x00000000U, 0x0000000DU, 0x000E0000U, 0x05040303U, 0x0000000FU, 0x00100000U, 0x04030000U,
    0x05040011U, 0x00120806U, 0x00000000U, 0x00000013U, 0x00140000U, 0x00000000U, 0x00000114U, 0x02140000U,
    0x00000000U, 0x00000015U, 0x01150000U, 0x00000000U, 0x00000016U, 0x00170000U, 0x00000000U, 0x00000018U,
    0x00190000U, 0x06050403U, 0x000000FFU, 0x00000000U,
};

u32 D_00838E40[40] = {
    0x0000001AU, 0x001B0000U, 0x05040302U, 0x0000001CU, 0x001D0000U, 0x04030201U, 0x0000001EU, 0x001F0200U,
    0x01010100U, 0x00000020U, 0x00210000U, 0x00000000U, 0x01000022U, 0x00230101U, 0x07060504U, 0x00000024U,
    0x00250000U, 0x00000000U, 0x02010026U, 0x00280403U, 0x04030201U, 0x03020029U, 0x002A0504U, 0x00000000U,
    0x0000002BU, 0x002C0000U, 0x03020000U, 0x0000002DU, 0x002E0000U, 0x00000000U, 0x0100002FU, 0x00300201U,
    0x04030201U, 0x00000031U, 0x00320000U, 0x05030201U, 0x00000033U, 0x00FF0300U, 0x00000000U, 0x00000000U,
};

u32 D_00838EE0[48] = {
    0x00000002U, 0x00030000U, 0x00000000U, 0x00000004U, 0x00050000U, 0x02010100U, 0x00000006U, 0x00070000U,
    0x04030201U, 0x00000008U, 0x00090000U, 0x05030000U, 0x0000000AU, 0x000B0000U, 0x00000000U, 0x0201010BU,
    0x000C0403U, 0x07060403U, 0x0000000DU, 0x000E0000U, 0x04030200U, 0x03020010U, 0x00160504U, 0x00000000U,
    0x00000018U, 0x00190403U, 0x00000000U, 0x0201001AU, 0x001B0302U, 0x00000000U, 0x0302001CU, 0x001D0605U,
    0x01010100U, 0x0000001EU, 0x001F0000U, 0x02010100U, 0x00000020U, 0x01200000U, 0x00000000U, 0x00000021U,
    0x01210000U, 0x00000000U, 0x00000022U, 0x00230000U, 0x00000000U, 0x000000FFU, 0x00000000U, 0x00000000U,
};

u32 D_00838FA0[48] = {
    0x00000001U, 0x00020000U, 0x00000000U, 0x02010003U, 0x00040403U, 0x04030201U, 0x02010005U, 0x00060503U,
    0x04040201U, 0x00000007U, 0x00080000U, 0x06030300U, 0x02000009U, 0x000A0403U, 0x05030201U, 0x0403000DU,
    0x000F0605U, 0x05050200U, 0x00000012U, 0x00130000U, 0x02010100U, 0x00000014U, 0x00150000U, 0x04030201U,
    0x02010016U, 0x00170402U, 0x05040302U, 0x04030117U, 0x00180605U, 0x05040302U, 0x03020118U, 0x00190504U,
    0x00000000U, 0x03020119U, 0x001A0504U, 0x00000000U, 0x0000001BU, 0x011B0000U, 0x05040302U, 0x0000001CU,
    0x011C0000U, 0x00000000U, 0x0201001EU, 0x011E0403U, 0x04030201U, 0x00000020U, 0x00FF0000U, 0x00000000U,
};

u32 D_00839060[80] = {
    0x00000001U, 0x00020000U, 0x06050402U, 0x03020003U, 0x00040504U, 0x00000000U, 0x00000005U, 0x00060000U,
    0x07060503U, 0x00000007U, 0x00080000U, 0x04030201U, 0x00000009U, 0x000A0000U, 0x07060504U, 0x0000000BU,
    0x00240000U, 0x00000000U, 0x05030025U, 0x00260706U, 0x00000000U, 0x02010032U, 0x00330303U, 0x03030201U,
    0x04020034U, 0x00360505U, 0x05050302U, 0x01000037U, 0x00380201U, 0x00000000U, 0x01000039U, 0x003A0201U,
    0x04040302U, 0x0100003BU, 0x003C0101U, 0x00000000U, 0x0100003DU, 0x003E0302U, 0x04030201U, 0x0100003FU,
    0x00410201U, 0x00000000U, 0x00000046U, 0x00470000U, 0x04030201U, 0x00000048U, 0x00490000U, 0x00000000U,
    0x0000004AU, 0x004C0000U, 0x00000000U, 0x0000004DU, 0x004E0000U, 0x00000000U, 0x01000050U, 0x00510302U,
    0x05040201U, 0x00000052U, 0x00530302U, 0x04030201U, 0x02010054U, 0x00550403U, 0x02020000U, 0x00000056U,
    0x00570000U, 0x03020200U, 0x02000058U, 0x00590302U, 0x06050402U, 0x0100005BU, 0x005D0201U, 0x00000000U,
    0x0000005EU, 0x005F0000U, 0x00000000U, 0x00000060U, 0x00610000U, 0x00000000U, 0x00000062U, 0x00FF0000U,
};

WayTable D_008391A0[6] = {
    { 1, (WayRow *)D_00838D90 },
    { 2, (WayRow *)D_00838E40 },
    { 28, (WayRow *)D_00838EE0 },
    { 35, (WayRow *)D_00838FA0 },
    { 41, (WayRow *)D_00839060 },
    { -1, NULL },
};
#endif

/* A partner entering (in our scenario's room) or leaving the room; mode 1 also resets its AI
   (func_006CCDA0).
   Both games. */
void refresh_single_actor_active_room_transition_candidate(DrawObjFull *obj, s32 mode) {
#ifdef VERSION_F2   /* File 2 also calls func_00635950 at the end, and tests other status bits */
    /* match: the saved flag held as u16 (passed on unwidened) and the room read first */
    u16 old = obj->unk105B;
    u16 room = obj->room;

    if (room != gOptions.room) {
#else
    u8 old = obj->unk105B;

    if (obj->room != gOptions.room) {
#endif
        obj->unk105B = 1;
        if ((u8)old == 0) {
            obj->unk1060 = 0x1C2;
            if (!(obj->status & STATUS_HELD)) {
                relocate_single_actor_to_admitted_plain_node_candidate(obj);
            }
            clear_substates_and_snap_to_node(obj);
        }
    } else {
        obj->unk105B = 0;
        if ((u8)old == 1) {
            if (mode == 0) {
                if (!(obj->status & STATUS_HELD)) {
                    relocate_single_actor_to_admitted_plain_node_candidate(obj);
                }
                start_action_one_for_request(obj, obj->motionKind);
            } else {
                clear_single_actor_action_substates(obj, old);
            }
        }
    }
    if (mode == 1) {
        func_006CCDA0(obj);
        if (obj->navResult == 1) {
            set_single_actor_action_and_clear_substates(obj, 0);
        }
    }
    obj->unk1064 = 1;
    obj->unk103A = 0;
    obj->unkBD0 = 0;
    obj->status &= STATUS_KEEP;
    obj->unk548 &= ~1;
    obj->tilt = 0.0f;
    obj->motion = 0;
#ifdef VERSION_F2
    func_00635950(obj);
#endif
}

/* The moving step: waits the move's frames (estimate_actor_travel_units) out, arrives on unk101C's point at unk100E,
   and for a door (unk1054 4, 5, 8, 9, 11, 12) goes through it (query_or_execute_single_cross_room_action_candidate), then takes the way on's
   kind.
   Both games. */
void advance_off_room_waypoint_timer(DrawObjFull *obj) {
    s32 room;
    s32 through = 0;
    s32 at;
    SglPlace *pl;
    s32 i;

    if (obj->moveSubStep[0] == 0) {
        *(s32 *)obj->unk105C = estimate_actor_travel_units(obj, obj->motionKind, obj->pos, obj->nextPos);
        obj->moveSubStep[0]++;
    }
    if (*(s32 *)obj->unk105C <= 0) {
        obj->moveSubStep[0] = 0;
        *(F3 *)obj->pos = *(F3 *)obj->nextPos;
        obj->waitPlace = obj->nextPlace;
        if (obj->room == obj->goalRoom && obj->waitPlace == obj->goalPlace) {
            obj->navResult = 1;
        }
        room = obj->room;
        switch ((u8)obj->moveWay) {
        case 4:
        case 5:
        case 8:
        case 9:
            GO_THROUGH();
            break;
        case 11:
        case 12:
            GO_THROUGH();
            break;
        }
        if (obj->navResult != 1) {
            pl = &gPartnerRooms[obj->room].places[obj->waitPlace];
            for (i = 0; i < pl->n; i++) {
                if (pl->next[i] == obj->prevNextPlace) {
                    obj->moveWay = pl->kind[i];
                    break;
                }
            }
        }
    } else {
        (*(s32 *)obj->unk105C)--;
    }
    if (obj->navResult == 1 && !through) {
        set_single_actor_action_and_clear_substates(obj, 0);
    }
}

/* Sets the action that goes with moving step 2 (by unk1054's low byte).
   Both games. */
void synthesize_off_room_state_code(DrawObjFull *obj) {
    if (obj->aiStep != 2) {
        obj->motionKind = 0;
        return;
    }
    switch ((u8)obj->moveWay) {
    default:
        if ((s8)obj->unkFF2[0] == 0) {
            obj->motionKind = 1;
        } else {
            obj->motionKind = 3;
        }
        break;
    case 1:
    case 2:
    case 8:
    case 9:
        obj->motionKind = 0x1A;
        break;
    case 6:
    case 7:
        obj->motionKind = 0x27;
        break;
    case 13:
        obj->motionKind = 0x31;
        break;
    }
}

/* A random number below n (0 when n is).
   Both games. */
static inline s32 RandBelow(s32 n) {
    if (n != 0) {
        s32 r = random_number(1) & 0xFFFF;

        if (r != 0) {
            n = r % n;
        } else {
            n = 0;
        }
    }
    return n;
}

/* The partner on entering room (unless it is the room we're in and unk1060 holds it): takes a random
   few of its things there, loses a random amount of health, and sorts out the item in its hand.
   Both games. */
/* match: the object taken from a void * and declared second, which gives it s0 and the count s1. */
void apply_room_transition_effects(void *p, s32 room, s32 here) {
    s32 n;
    DrawObjFull *obj = p;
    s32 v;
    s32 step;

    if (gOptionsRoom[0] == here && obj->unk1060 != 0) {
        return;
    }
    n = lookup_policy_value(gOptionsScenario[0], room, gRoomVariant[room], gGameDifficulty[0]) * 2 + 1;
    if ((v = RandBelow(n)) > 1) {
        repeat_item_operation_bounded(obj, v - 1);
    }
    step = D_0023B978[(u8)obj->unk10A8];
    if ((n = RandBelow(n)) > 1) {
        gate_actor_health_adjustment_and_refresh_remote_class_candidate(obj, (n - 1) * step, 0);
    }
    service_inventory_auto_actions(obj);
    if ((s8)select_single_current_inventory_item(obj, (u8 *)&obj->wantItem)) {
        change_single_actor_current_item(obj, (u8)obj->wantItem);
    }
    if ((s8)select_item_partner_action(obj, &obj->handItem, &obj->itemPlace)) {
        apply_item_partner_operation(obj, obj->itemPlace);
    }
}

/* Asks collect_sorted_room_link_bytes for a way from the nearest place; moves to the link it gives (1: no way).
   Both games. */
s32 start_route_to_unvisited_link(DrawObjFull *obj, s32 unused) {
    F3 pos;
    u8 link[16];
#ifdef VERSION_F2
    s8 place = find_group_zero_node_with_segment_filter(obj->pos, obj->room, 0);
#else
    s8 place = find_group_zero_node_with_segment_filter(obj->pos, obj->room);
#endif
    u8 *buf = get_single_actor_cross_room_visit_mask(obj->kind);
    SglLink *l;

    if (!collect_sorted_room_link_bytes(obj, obj->room, gRoomVariant[obj->room], place, link, 0, 0, 0, 0, buf, 0, 1)) {
        return 1;
    }
    l = &gPartnerBufs.links[link[0]];
    copy_single_room_node_xyz(pos.v, l->room, l->place);
    if (set_single_actor_navigation_destination(obj, pos.v, l->room) == -1) {
        return 1;
    }
    set_single_actor_action_and_clear_substates(obj, 2);
    return 0;
}

/* The value in column col of the first row from r that is for (a, b); 0 when there is none.
   Both games. */
/* match: kept apart as an inline; written in one body, 0xFF isn't loaded once before the loop */
static inline s32 WayValue(WayRow *r, s32 a, s32 b, s32 col) {
    while (r->a != 0xFF) {
        if (r->a == a && r->b == b) {
            return r->val[col];
        }
        r++;
    }
    return 0;
}

/* The value in column col for (a, b) under key; 0 when there is none.
   Both games. */
s32 lookup_policy_value(s32 key, s32 a, s32 b, s32 col) {
    WayTable *t;
    WayRow *r = NULL;

    for (t = D_008391A0; t->key != -1; t++) {
        if (t->key == key) {
            r = t->rows;
            break;
        }
    }
    if (r == NULL) {
        return 0;
    }
    return WayValue(r, a, b, col);
}

/* match: only -O4 hoists this function's loop values as the original does. */
#pragma push
#pragma optimization_level 4
/* What the way into place of room is: 4, 5, 8, 9 or 11 from the ways of the places it leads to, else by its
   switch; -1 when nothing.
   Both games. */
s32 classify_single_node_reverse_edge_action(s32 room, s32 place) {
    s32 i;
    s32 j;
    s32 r = -1;
    SglPlace *p = &gPartnerRooms[room].places[place];
    SglPlace *q;
    SglSwitch *sw;
    s32 kind;

    if (p->n <= 0) {
        return -1;
    }
    for (i = 0; i < p->n; i++) {
        if (r != -1) {
            break;
        }
        q = &gPartnerRooms[room].places[p->next[i]];
        if (q->n > 0) {
            for (j = 0; j < q->n; j++) {
                if (q->next[j] == place) {
                    kind = q->kind[j];
                    switch ((u8)kind) {
                    case 4:
                    case 5:
                    case 8:
                    case 9:
                        r = kind;
                        break;
                    case 11:
                    case 12:
                        return 11;
                    /* the jump table covers 0 to 13 */
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 6:
                    case 7:
                    case 10:
                    case 13:
                        break;
                    }
                }
            }
        }
    }
    if (r == -1 && p->sw != -1) {
        sw = &gPartnerRooms[room].sw[p->sw];
        switch (sw->kind) {
        case 0:
            return 4;
        case 1:
            return 5;
        case 6:
            switch (sw->id2) {
            case 4:
                return 8;
            case 5:
                r = 9;
                break;
            }
            break;
        }
    }
    return r;
}
#pragma pop

/* Takes the way from the partner's place by what it is (classify_single_node_reverse_edge_action: 4 and 5 doors, 8 and 9 passages,
   11 a pair of places): how 1 goes through it into the other room, how 0 only asks. The room it leads to,
   -1 when it can't.
   Both games. */
s32 query_or_execute_single_cross_room_action_candidate(DrawObjFull *obj, s32 how) {
    s32 room;
    s32 id;
#ifdef NETFRONT_REGIONAL
    s32 type = 0;
#else
    s32 type;
#endif
    s32 at;
    SglLink *l;
    s32 dest;

    if (obj->status & 8) {
        return -1;
    }
    if (obj->status & PARTNER_NO_LINKS) {
        return -1;
    }
#ifdef VERSION_F2
    switch ((u8)classify_single_node_reverse_edge_action(obj->room, find_nearest_group_zero_room_node(obj->pos,
            obj->room, 0))) {
#else
    switch ((u8)classify_single_node_reverse_edge_action(obj->room, find_nearest_group_zero_room_node(obj->pos,
            obj->room))) {
#endif
    default:
        return -1;
    case 8:
        l = find_admitted_single_cross_room_link(obj, obj->room, gRoomVariant[obj->room], obj->waitPlace);
        if (l == NULL) {
            return -1;
        }
        type = 4;
        room = l->toRoom;
        id = l->unk8 | 0x80;
        at = l->toPlace;
        break;
    case 9:
        l = find_admitted_single_cross_room_link(obj, obj->room, gRoomVariant[obj->room], obj->waitPlace);
        if (l == NULL) {
            return -1;
        }
        room = l->toRoom;
        id = l->unk8;
        at = l->toPlace;
        type = 4;
        break;
    case 4:
        l = find_admitted_single_cross_room_link(obj, obj->room, gRoomVariant[obj->room], obj->waitPlace);
        if (l == NULL) {
            return -1;
        }
        room = l->toRoom;
        id = l->unk8;
        at = l->toPlace;
        if (room == gOptionsRoom[0]) {
            switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u16)id)) {
#ifdef VERSION_F2
            default:        /* File 2 also turns down any other status */
#endif
            case 2:
            case 3:
            case 5:
                return -1;
            case 1:
            case 4:
                type = 1;
                break;
            case 6:
                type = 5;
                break;
            }
        }
        break;
    case 5:
        l = find_admitted_single_cross_room_link(obj, obj->room, gRoomVariant[obj->room], obj->waitPlace);
        if (l == NULL) {
            return -1;
        }
        room = l->toRoom;
        id = l->unk8;
        at = l->toPlace;
        type = 2;
        break;
    case 11:
        dest = get_actor_destination_node(obj);
        l = find_admitted_single_cross_room_link(obj, obj->room, gRoomVariant[obj->room], dest);
        if (l == NULL) {
            return -1;
        }
        room = l->toRoom;
        id = l->unk8;
        at = find_chained_action_twelve_neighbor(obj, room, l->toPlace);
        type = 6;
        break;
    }
    switch (how) {
    case 0:
        break;
    case 1:
        obj->waitPlace = at;
        Actor_PlaceFromRoomData(obj, room, id, type);
        if (type == 6 && obj->room == obj->goalRoom) {
            obj->navResult = 1;
        }
        if (obj->room == gOptionsRoom[0]) {
            Player_RoomStartOwn(obj);
        } else {
            copy_single_room_node_xyz(obj->pos, obj->room, obj->waitPlace);
        }
        func_006CCDA0(obj);
        obj->moveWay = 0;
        break;
    }
    return room;
}
