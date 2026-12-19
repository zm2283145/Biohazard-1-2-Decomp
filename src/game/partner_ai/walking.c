// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > walking.c */
/* SINGLE.BIN, the computer-controlled partner: setting off for a place, going from one place to the next, climbing and
   squeezing through on the way, and turning all that into the controller input of the frame. */
#include "partner_ai.h"

extern void (*jtbl_00839490[])(DrawObjFull *obj); /* the moving steps' movements (by unk1054) */
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b,
                  s32 *kind);
s32 check_yaw_opposite_heading(DrawObjFull *obj, s32 a, f32 r);
extern f32 gCameraPos[3];       /* the camera */
extern f32 gCameraTarget[3];       /* and what it looks at */

/* Each step of the partner's walk: on to the next place when it reaches the one it heads for
   (within 50, 100 when running); 1 when it has arrived, -1 when there is no way.
   Both games. */
s32 advance_single_actor_navigation(DrawObjFull *obj) {
    s32 res;
    f32 r;
    F3 a;
    F3 b;

    res = 0;
    if (obj->navResult != 0) {
        return obj->navResult;
    }
    if (obj->unk1064 != 0) {
        obj->unk1064 = 0;
        return refresh_single_actor_route_and_action(obj);
    }
    if (obj->motionKind == 0x1A) {
        r = 100.0f;
    } else if (obj->flags & 0x10000) {
        r = 100.0f;
    } else {
        r = 50.0f;
    }
    if (admit_single_room_node_edge(obj, obj->searchPlace, obj->nextPlace, obj->room) == 0) {
        return -1;
    }
    if (obj->room == gOptions.room && obj->unk10A9 != 0) {
        return -1;
    }
    if (obj->room != obj->goalRoom) {
        if (obj->nextPlace != obj->prevNextPlace && obj->waitPlace == obj->nextPlace) {
            res = refresh_single_actor_route_and_action(obj);
        }
    } else if (obj->goalPlace != obj->nextPlace) {
        if (obj->nextPlace == obj->waitPlace) {
            a = *(F3 *)obj->pos;
            b = *(F3 *)obj->nextPos;
            switch (obj->motionKind) {
            case 0x21:
            case 0x22:
            case 0x23:
            case 0x24:
                a.v[1] = 0.0f;
                b.v[1] = 0.0f;
                break;
            }
            if (positions_not_strictly_within_radius(r, a.v, b.v) == 0) {
                res = refresh_single_actor_route_and_action(obj);
            }
        }
    } else if (obj->goalPlace == obj->waitPlace) {
        a = *(F3 *)obj->pos;
        b = *(F3 *)obj->goalPos;
        switch (obj->motionKind) {
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x24:
            a.v[1] = 0.0f;
            b.v[1] = 0.0f;
            break;
        }
        if (positions_not_strictly_within_radius(r, a.v, b.v) == 0) {
            res = 1;
        }
    }
    if (obj->room == obj->goalRoom && obj->goalPlace == obj->nextPlace) {
        *(F3 *)obj->nextPos = *(F3 *)obj->goalPos;
        *(F3 *)obj->prevNextPos = *(F3 *)obj->goalPos;
        obj->nextPlace = obj->goalPlace;
        obj->prevNextPlace = obj->goalPlace;
    }
    return res;
}

/* The partner's next steps toward unk100D (select_actor_room_route), its place marked seen, and how it
   moves on the way (unk1056). -1: no way.
   Both games. */
s32 refresh_single_actor_route_and_action(DrawObjFull *obj) {
    u16 kind = 0;
    SglLink *l;
    s32 i;
    SglPlace *pl;
    s32 j;
    SglPlace *q;

    if (select_actor_room_route(obj, obj->goalPlace, obj->goalRoom) == -1) {
        return -1;
    }
    gPartnerRooms[obj->room].seen[obj->waitPlace] |= (u8)(1 << obj->kind);
    pl = &gPartnerRooms[obj->room].places[obj->waitPlace];
    for (i = 0; i < pl->n; i++) {
        if (pl->next[i] == obj->nextPlace) {
            kind = pl->kind[i];
            break;
        }
    }
    if (obj->unk10AA != -1) {
        l = &gPartnerBufs.links[obj->unk10AA];
        if (l->room == obj->room && l->place == obj->waitPlace) {
            for (i = 0; i < pl->n; i++) {
                q = &gPartnerRooms[obj->room].places[pl->next[i]];
                for (j = 0; j < q->n; j++) {
                    if (q->next[j] == obj->waitPlace) {
                        kind = q->kind[j];
                    }
                }
            }
        }
    }
    obj->unk1056 = kind;
    if (obj->room == obj->goalRoom && obj->goalPlace == obj->nextPlace) {
        *(F3 *)obj->nextPos = *(F3 *)obj->goalPos;
        *(F3 *)obj->prevNextPos = *(F3 *)obj->goalPos;
    }
    return 0;
}

/* Sets the partner off to pos in room `room`: its target place and the first steps (-1: no
   way).
   Both games. */
s32 set_single_actor_navigation_destination(DrawObjFull *obj, f32 *pos, s32 room) {
    s32 r;
    s32 turn;
    u16 a;
    u16 b;
    f32 rr;
    f32 v[4];

    obj->navResult = 0;
    obj->unk1064 = 0;
    obj->unk10AA = -1;
    *(F3 *)obj->goalPos = *(F3 *)pos;
    obj->goalRoom = room;
#ifdef VERSION_F2   /* File 2's find_nearest_group_zero_room_node takes a third argument */
    obj->goalPlace = find_nearest_group_zero_room_node(pos, room, 0);
#else
    obj->goalPlace = find_nearest_group_zero_room_node(pos, room);
#endif
    clear_link_visits_and_occupancy(obj->kind);
    r = refresh_single_actor_route_and_action(obj);
    if (r != -1) {
        switch (obj->motionKind) {
        case 0x1A:
            switch ((u8)obj->unk1056) {
            case 1:
            case 2:
            case 8:
            case 9:
                break;
            default:
                obj->unk1056 = 1;
                break;
            }
            break;
        case 0x27:
            switch ((u8)obj->unk1056) {
            case 6:
            case 7:
                break;
            default:
                obj->unk1056 = 6;
                break;
            }
            break;
        case 0x31:
            switch ((u8)obj->unk1056) {
            case 0xD:
                break;
            default:
                obj->unk1056 = 0xD;
                break;
            }
            break;
        }
        obj->moveWay = obj->unk1056;
        obj->navResult = 0;
        if (obj->room == gOptions.room) {
            if (find_single_cross_room_link_by_triplet(obj->room, gRoomVariant[obj->room], obj->waitPlace) == NULL) {
                copy_single_room_node_xyz(v, obj->room, obj->waitPlace);
                turn = 0;
                switch ((u8)obj->moveWay) {
                case 1:
                case 2:
                case 8:
                case 9:
                    if (obj->pos[1] < v[1]) {
                        if (obj->pos[1] < obj->nextPos[1]) {
                            turn = 1;
                        }
                    } else if (!(obj->pos[1] < obj->nextPos[1])) {
                        turn = 1;
                    }
                    break;
                default:
                    a = get_yaw_between_points(obj->pos, v);
                    b = get_yaw_between_points(obj->pos, obj->nextPos);
                    if ((u16)((u16)(a - b) + 0x4000) < 0x8000) {
                        if (obj->motionKind == 0x1A) {
                            rr = 100.0f;
                        } else if (obj->flags & 0x10000) {
                            rr = 100.0f;
                        } else {
                            rr = 50.0f;
                        }
                        if (positions_not_strictly_within_radius(rr, obj->pos, v) != 0) {
                            turn = 1;
                        }
                    }
                    break;
                }
                if (turn != 0) {
                    obj->prevNextPlace = obj->nextPlace;
                    *(F3 *)obj->prevNextPos = *(F3 *)obj->nextPos;
                    obj->nextPlace = obj->waitPlace;
                    *(F3 *)obj->nextPos = *(F3 *)v;
                }
            }
            if (obj->unk10A9 != 0) {
                return -1;
            }
        }
    }
    if (obj->room == obj->goalRoom && obj->goalPlace == obj->nextPlace) {
        *(F3 *)obj->nextPos = *(F3 *)obj->goalPos;
        *(F3 *)obj->prevNextPos = *(F3 *)obj->goalPos;
        obj->nextPlace = obj->goalPlace;
        obj->prevNextPlace = obj->goalPlace;
    }
    return r;
}

/* Moving step: unk1054 follows unk1056 (when the step's state allows, clearing it), then the
   movement it says.
   Both games. */
void dispatch_single_waypoint_action(DrawObjFull *obj) {
    s32 i;

    if ((u8)obj->moveWay != (u8)obj->unk1056) {
        if (obj->unk103A == 0) {
            obj->moveWay = obj->unk1056;
            for (i = 0; i < 4; i++) {
                obj->moveSubStep[i] = 0;
            }
        }
    } else {
        obj->moveWay = obj->unk1056;
    }
    jtbl_00839490[(u8)obj->moveWay](obj);
}

/* Thinking step: going through the zone obj->unk1054 >> 8 names (a door or the like): (0, 1)
   until derive_actor_steering_mode gets it there, (2) by what classify_interaction_status_from_room_masks_and_scene_slot_state_candidate says of it (2 done, 3-5 ..., 1 / 6
   turn to it), into motion 10 or the 0x20000 state, (3) until it's through (or back to 2).
   Both games. */
void run_waypoint_region_actions_3_4(DrawObjFull *obj) {
    s32 r = -1;
    u16 dir;
    s32 k;
    Zone *z;
    s32 id;

    z = find_region_object_for_actor(obj, (obj->moveWay >> 8) & 0xFF);
    if (z == NULL) {
        return;
    }
    if (z->kind == 2) {
        id = z->u.id;
        dir = z->unk4C;
    } else {
        id = z->u.id;
        dir = *(s32 *)&z->unk56[2] - 0x8000;
    }
    k = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(id & 0xFFFF);
    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
        obj->unk103A = 1;
        /* fall through */
    case 1:
#ifdef VERSION_F2
        if (z->kind == 2 && k == 6) {
            obj->unk103A = 0;
        }
#endif
        r = derive_actor_steering_mode(obj, (obj->moveWay >> 8) & 0xFF);
        if (r == 0) {
            break;
        }
        obj->startPlace = obj->waitPlace;
        obj->moveSubStep[0]++;
        /* fall through */
    case 2:
        r = derive_actor_steering_mode(obj, (obj->moveWay >> 8) & 0xFF);
        switch (k) {
        case 2:
            set_single_actor_action_and_clear_substates(obj, 0);
            return;
        case 3:
        case 4:
        case 5:
            obj->unkFF2[1] = 1;
            break;
        case 1:
        case 6:
            obj->wantHeading = dir;
            r = 0;
            break;
        }
        if ((u8)obj->moveWay == 3) {
            if (obj->startPlace == obj->waitPlace) {
                break;
            }
            if (obj->motionKind != 10 && !(obj->flags & 0x20000)) {
                break;
            }
        } else if (obj->motionKind != 10 && !(obj->flags & 0x20000)) {
            break;
        }
        obj->unk103A = 0;
        obj->moveSubStep[0]++;
        /* fall through */
    case 3:
        if ((u8)obj->moveWay == 3) {
            if (obj->navResult == 1) {
                set_single_actor_action_and_clear_substates(obj, 0);
                return;
            }
        } else if (!(obj->flags & 0x10000)) {
            obj->moveSubStep[0] = 2;
        }
        break;
    }
    apply_actor_steering_flags(obj, r);
}

/* Whether something (of the kinds that can be opened or pushed) stands in the way to the next
   point, near enough (55) and check_yaw_opposite_heading says so.
   Both games. */
s32 test_near_selected_waypoint_collision(DrawObjFull *obj) {
    s32 r = 0;
    s32 kind;
    f32 normal[3];
    f32 v[4];
    f32 hit[4];

    v[0] = obj->nextPos[0];
    v[2] = obj->nextPos[2];
    v[1] = 10.0f + obj->pos[1];
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(obj->pos, v, hit,
            normal, -1, 0, &kind) != 0) {
        switch ((u16)kind) {
        case 0x4:
        case 0x10:
        case 0x8:
        case 0x20:
        case 0x40:
        case 0x100:
        case 0x80:
#ifdef VERSION_F2   /* File 2: and only when it faces within 0xE39 of the heading kept at 0x1038 */
            if (flvecCalcDistance(obj->pos, hit) < 55.0f &&
                flAbs((s16)(obj->unk92 - obj->wantHeading)) <= 0xE39 && check_yaw_opposite_heading(obj, 0x2000,
                        50.0f) != 0) {
#else
        case 0x800:
        case 0x200:
            if (flvecCalcDistance(obj->pos, hit) < 55.0f && check_yaw_opposite_heading(obj, 0x2000, 50.0f) != 0) {
#endif
                r = 1;
            }
            break;
        }
    }
    return r;
}

/* The heading the partner should take (unk1038): toward its next point (sw -1), or at the
   zone of switch sw (its own heading for kinds 0/1/2/6, else toward it); 0 when it may walk
   on, 2 when it must turn first, -1 otherwise. sw -2: whether it faces unk1038 already.
   Both games. */
s32 derive_actor_steering_mode(DrawObjFull *obj, s32 sw) {
    s32 r = -1;
    Zone *z;
    u16 a;
    u16 d;
    f32 rr;
    f32 c[3];
    f32 p[3];

    if (sw == -1) {
        obj->wantHeading = get_yaw_between_points(obj->pos, obj->nextPos);
        r = 0;
    } else if (sw == -2) {
        if ((u16)((u16)((u16)obj->unk92 - obj->wantHeading) + 0x800) < 0x1000) {
            r = -1;
        } else {
            r = 2;
        }
    } else {
        z = find_region_object_for_actor(obj, sw);
        switch (z->kind) {
        default:
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            a = get_yaw_between_points(obj->pos, obj->nextPos);
            break;
        case 1:
            a = FIELD(z, s32, 0x58) - 0x8000;
            break;
        case 0:
            a = FIELD(z, s32, 0x58) - 0x8000;
            break;
        case 2:
            a = FIELD(z, u16, 0x4C);
            break;
        case 6:
            a = FIELD(z, u16, 0x48);
            break;
        }
        d = (u16)obj->unk92 - a;
        if (find_region_for_actor_condition(obj, D_0084E0A0, D_0023C264, sw) != 0) {
            r = -1;
            obj->unkFF2[1] = 1;
            if ((u16)(d + 0x1000) > 0x2000) {
                obj->wantHeading = a;
                r = 2;
            }
        } else {
            c[0] = (z->corner[0][0] + z->corner[1][0] + z->corner[2][0] + z->corner[3][0]) >> 2;
            c[2] = (z->corner[0][1] + z->corner[1][1] + z->corner[2][1] + z->corner[3][1]) >> 2;
            c[1] = z->top;
#ifdef VERSION_F2   /* File 2 always turns to the target; the distance it still takes is unused */
            switch (z->kind) {
            default:
            case 0:
            case 2:
            case 3:
            case 4:
            case 5:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
                break;
            case 1:
            case 6:
                p[0] = z->corner[0][0];
                p[2] = z->corner[0][1];
                p[1] = c[1];
                flvecCalcDistance(c, p);
                break;
            }
            obj->wantHeading = get_yaw_between_points(obj->pos, obj->nextPos);
            r = 0;
#else
            switch (z->kind) {
            default:
            case 0:
            case 2:
            case 3:
            case 4:
            case 5:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
                rr = 30.0f;
                break;
            case 1:
            case 6:
                rr = 0.0f;
                p[0] = z->corner[0][0];
                p[2] = z->corner[0][1];
                p[1] = c[1];
                rr += flvecCalcDistance(c, p);
                break;
            }
            if (positions_not_strictly_within_radius(rr, obj->pos, c) != 0) {
                obj->wantHeading = get_yaw_between_points(obj->pos, obj->nextPos);
                r = 0;
            } else {
                obj->wantHeading = get_yaw_between_points(obj->pos, c);
                r = 2;
                obj->unkFF2[1] = 1;
            }
#endif
        }
    }
    if (test_near_selected_waypoint_collision(obj) != 0) {
        obj->unkFF2[1] = 1;
#ifdef VERSION_F2
        if (obj->motionKind == 0x16) {
            obj->unkFF2[0] = 1;
        }
#endif
    }
    return r;
}

/* Turns the partner's wanted heading (unk1038) into controller input for this frame, by steering mode how, then adds
   the buttons its action asks for.
   Both games. */
void apply_actor_steering_flags(DrawObjFull *obj, s32 how) {
    u16 d; u16 h;
    u16 cam;

    switch (how) {
    case -1:
        break;
    default:
    case 0:
        h = obj->wantHeading;
        d = (u16)obj->unk92 - h;
        if ((u16)(d - 0x7800) < 0x1000) {
            if (obj->motionKind != 5) {
                obj->ctrl.cur |= 2;
                obj->ctrl.cur |= 0x10;
                obj->ctrl.pressed |= 0x10;
            }
        } else if ((u16)(d + 0x3000) > 0x6000) {
            if (d < 0x8001) {
                obj->ctrl.cur |= 8;
            }
            if (d > 0x8000) {
                obj->ctrl.cur |= 4;
            }
        } else {
            cam = func_00346C50(gCameraPos, gCameraTarget);
            obj->ctrl.rangle = obj->wantHeading - cam;
            obj->ctrl.rmag = 0x7F;
        }
        break;
    case 1:
        if (obj->wantHeading == 1) {
            obj->ctrl.cur |= 1;
        } else if (obj->wantHeading == 2) {
            obj->ctrl.cur |= 2;
        }
        break;
    case 2:
        h = obj->wantHeading;
        d = (u16)obj->unk92 - h;
        if ((u16)(d + 0x100) > 0x200) {
            if (d < 0x8001) {
                obj->ctrl.cur |= 8;
            } else {
                obj->ctrl.cur |= 4;
            }
        }
        break;
    case 3:
        if (obj->wantHeading == 0) {
            obj->ctrl.cur |= 4;
        } else {
            obj->ctrl.cur |= 8;
        }
        break;
    case 4:
        h = obj->wantHeading;
        d = (u16)obj->unk92 - h;
        if ((u16)(d - 0x7800) < 0x1000) {
            if (obj->motionKind != 5) {
                obj->ctrl.cur |= 2;
                obj->ctrl.cur |= 0x10;
                obj->ctrl.pressed |= 0x10;
            }
        } else {
            if ((u16)(d + 0x800) < 0x1000) {
                obj->ctrl.cur |= 1;
            }
            if (d < 0x8001) {
                obj->ctrl.cur |= 8;
            }
            if (d > 0x8000) {
                obj->ctrl.cur |= 4;
            }
        }
        break;
    }
    if ((s8)obj->unkFF2[0] == 1) {
        obj->ctrl.cur |= 0x10;
        obj->ctrl.pressed |= 0x10;
    }
    if ((s8)obj->unkFF2[1] == 1) {
        obj->ctrl.cur |= 0x20;
        obj->ctrl.pressed |= 0x20;
    }
    obj->ctrl.released = 0;
}

/* Movement 0: stop (or wait for the way).
   Both games. */
void steer_single_waypoint_default_action(DrawObjFull *obj) {
    if (obj->navResult == 1) {
        set_single_actor_action_and_clear_substates(obj, 0);
    } else {
        apply_actor_steering_flags(obj, derive_actor_steering_mode(obj, -1));
    }
}

/* A thinking step through a switch: walk to it (unk1054 >> 8), wait to reach the start, note a free
   switch zone in the way and turn to climb, then go.
   Both games. */
void run_waypoint_actions_1_2_8_9(DrawObjFull *obj) {
    s32 r = -1;
    s32 i;
    u8 how;             /* unk1054's low byte */

    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
        obj->unk103A = 1;
        /* fallthrough */
    case 1:
        if (obj->motionKind == 0x1A) {
            obj->moveSubStep[0]++;
        } else {
            r = derive_actor_steering_mode(obj, (u8)(obj->moveWay >> 8));
            if (r == -1) {
                obj->unkFF2[1] = 1;     /* 0xFF3 */
            } else if (obj->stuckTime >= 0x1E) {
                obj->unk1064 = 1;
            }
            break;
        }
        /* fallthrough */
    case 2:
        if (obj->motionKind != 0x1A) {
            obj->moveSubStep[0]++;
        } else {
            how = obj->moveWay;
            switch (how) {
            case 1:
            case 2:
                if (how != (u8)obj->unk1056 || obj->navResult == 1) {
                    for (i = 0; i < D_0023C264; i++) {
                        if (D_0084E0A0[i]->kind == 6) {
                            switch (D_0084E0A0[i]->unk4C) {
                            case 0:
                            case 1:
                            case 2:
                                obj->unkFF2[1] = 1;
                                break;
                            }
                        }
                    }
                }
                /* fallthrough */
            case 8:
            case 9:
                obj->wantHeading = 0;
                break;
            default:
                obj->wantHeading = 0;
                break;
            }
            if (obj->pos[1] < obj->nextPos[1]) {
                obj->wantHeading = 1;
            } else {
                obj->wantHeading = 2;
            }
            r = 1;
            break;
        }
        /* fallthrough */
    case 3:
        if (obj->navResult == 1) {
            set_single_actor_action_and_clear_substates(obj, 0);
        } else {
            obj->unk103A = 0;
            obj->moveSubStep[0]++;
        }
        break;
    case 4:
        set_single_actor_action_and_clear_substates(obj, 0);
        break;
    }
    apply_actor_steering_flags(obj, r);
}

/* An empty thinking step.
   File 1 only. */
void single_actor_idle_action_noop(DrawObjFull *obj) {
}

/* Moving step: takes the zone of way unk1054's high byte and moves by it; gives up when there is none.
   Both games. */
void run_waypoint_condition_action_5(DrawObjFull *obj) {
    Zone *z = find_region_object_for_actor(obj, (obj->moveWay >> 8) & 0xFF);
    s32 r;

    if (z == NULL) {
        set_single_actor_action_and_clear_substates(obj, 0);
        return;
    }
    /* match: a switch with default first leaves the original's unfilled delay slots; if/else fills them. */
    switch (z->unk31) {
    default:
        r = derive_actor_steering_mode(obj, -1);
        break;
    case 0:
        r = derive_actor_steering_mode(obj, (obj->moveWay >> 8) & 0xFF);
        if (r == -1) {
            obj->unkFF2[1] = 1;
        }
        break;
    }
    apply_actor_steering_flags(obj, r);
}

/* Moving step through a zone with action 0x27 (turning to face unk101C once in it).
   Both games. */
void run_single_waypoint_actions_six_seven(DrawObjFull *obj) {
    s32 how = -1;

    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
        obj->unk103A = 1;
    case 1:
        if (obj->motionKind == 0x27) {
            obj->moveSubStep[0]++;
        } else {
            how = derive_actor_steering_mode(obj, (obj->moveWay >> 8) & 0xFF);
            if (how == -1) {
                obj->unkFF2[1] = 1;
            }
            break;
        }
    case 2:
        if (obj->motionKind == 0x27) {
            if ((u16)((u16)obj->unk92 - get_yaw_between_points(obj->pos, obj->nextPos)) > 0x8000) {
                obj->wantHeading = 0;
            } else {
                obj->wantHeading = 1;
            }
            obj->unkFF2[0] = 0;
            how = 3;
        } else if (obj->navResult == 1) {
            set_single_actor_action_and_clear_substates(obj, 0);
        } else {
            obj->unk103A = 0;
            obj->wantHeading = get_yaw_between_points(obj->pos, obj->nextPos);
            how = 0;
        }
        break;
    }
    apply_actor_steering_flags(obj, how);
}

/* Moving step through a zone, ending when the way is direct.
   Both games. */
void run_single_waypoint_action_ten(DrawObjFull *obj) {
    s32 how = -1;

    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
    case 1:
        how = derive_actor_steering_mode(obj, (obj->moveWay >> 8) & 0xFF);
        if (how == -1) {
            obj->unkFF2[1] = 1;
        }
        if (obj->navResult == 1) {
            set_single_actor_action_and_clear_substates(obj, 0);
        }
        break;
    }
    apply_actor_steering_flags(obj, how);
}

/* Moving step through a zone.
   Both games. */
void run_waypoint_actions_11_12(DrawObjFull *obj) {
    s32 how = -1;

    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
    case 1:
        how = derive_actor_steering_mode(obj, (obj->moveWay >> 8) & 0xFF);
        if (how == -1) {
            obj->unkFF2[1] = 1;
        }
        break;
    }
    apply_actor_steering_flags(obj, how);
}

/* run_single_waypoint_actions_six_seven with action 0x31.
   Both games. */
void run_single_waypoint_action_thirteen(DrawObjFull *obj) {
    s32 how = -1;

    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
        obj->unk103A = 1;
    case 1:
        if (obj->motionKind == 0x31) {
            obj->moveSubStep[0]++;
        } else {
            how = derive_actor_steering_mode(obj, (obj->moveWay >> 8) & 0xFF);
            if (how == -1) {
                obj->unkFF2[1] = 1;
            }
            break;
        }
    case 2:
        if (obj->motionKind == 0x31) {
            if ((u16)((u16)obj->unk92 - get_yaw_between_points(obj->pos, obj->nextPos)) > 0x8000) {
                obj->wantHeading = 0;
            } else {
                obj->wantHeading = 1;
            }
            obj->unkFF2[0] = 0;
            how = 3;
        } else if (obj->navResult == 1) {
            set_single_actor_action_and_clear_substates(obj, 0);
        } else {
            obj->unk103A = 0;
            obj->wantHeading = get_yaw_between_points(obj->pos, obj->nextPos);
            how = 0;
        }
        break;
    }
    apply_actor_steering_flags(obj, how);
}

/* Ends the moving step: clears its state and, unless flag 0x20, puts the partner at its place.
   Both games. */
void clear_substates_and_snap_to_node(DrawObjFull *obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        obj->moveSubStep[i] = 0;
    }
    obj->unk103A = 0;
#ifdef VERSION_F2
    if (!(obj->status & 0x40)) {
#else
    if (!(obj->status & 0x20)) {
#endif
        copy_single_room_node_xyz(obj->pos, obj->room, obj->waitPlace);
    }
}

/* Back to moving step 0.
   Both games. */
void reset_single_actor_action_to_zero(DrawObjFull *obj) {
    set_single_actor_action_and_clear_substates(obj, 0);
}

#pragma push
#pragma optimization_level 4
/* Sends the partner to the nearest other place without a switch that it can reach, and starts it
   walking there; not from a place whose own mark (unk3C) holds it.
   Both games. */
void relocate_single_actor_to_admitted_plain_node_candidate(DrawObjFull *obj) {
    SglPlace *pl;
    s32 i;
    s32 j;
    s32 count;
    s8 first;
    s8 second;
    s16 link;
    f32 d;
    F3 posA;
    F3 posB;
    s8 ids[0x80];
    f32 cost[0x80];

    pl = &gPartnerRooms[obj->room].places[obj->waitPlace];
    if (pl->sw == -1) {
        switch (*(s32 *)pl->unk3C) {
        case 3:
        case 4:
        case 0x81:
            break;
        default:
            switch (*(s32 *)pl->unk3C) {
            case 0:
            case 1:
            case 2:
            case 0x80:
                return;
            }
            break;
        }
    }
    count = 0;
    for (i = 0; i < gPartnerRooms[obj->room].nplaces; i++) {
        if (i != obj->waitPlace && gPartnerRooms[obj->room].places[i].sw == -1) {
            if (dispatch_single_room_route_policy(obj, obj->room, obj->waitPlace, i, &first, &second, (f32 *)&posA,
                    (f32 *)&posB,
                              &d, &link, 1) != -1) {
                ids[count] = i;
                cost[count] = d;
                count++;
            }
        }
    }
    if (count == 0) {
        return;
    }
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (cost[i] > cost[j]) {
                first = ids[i];
                d = cost[i];
                ids[i] = ids[j];
                cost[i] = cost[j];
                ids[j] = first;
                cost[j] = d;
            }
        }
    }
    obj->waitPlace = ids[0];
    copy_single_room_node_xyz(obj->pos, obj->room, obj->waitPlace);
    set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    set_single_actor_action_and_clear_substates(obj, 0);
    obj->motionKind = 0;
}

#pragma pop
