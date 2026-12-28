// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > places_and_zones.c */
/* SINGLE.BIN, the computer-controlled partner: the places a room has for walking between, its zones (doors, switches,
   climbs), and which of them is nearest, free or out of an enemy's reach. */
#include "partner_ai.h"

typedef struct {
    SglPlace *places;
    u8 unk4[0xA4 - 4];
} SglRoomPlaces;                /* SglRoom from its places field */

extern SglRoomPlaces D_0084E2BC[];
s32 get_single_resource_variant_or_minus_one(s32 room, s32 variant);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
s32 collect_matching_region_objects(f32 r, DrawObjFull *obj, f32 *pos, Zone **out);
s32 Polygon_IsPointInsideOrNear(s32 (*pts)[2], const s32 *p, f32 r, s32 n); /* float first: loaded before n */
s32 Polygon_ContainsPointInt(s32 (*pts)[2], const s32 *p, s32 n);

#pragma push
#pragma optimization_level 4

f32 D_00839280[15][8] = {
    { 3.0f, 2.4f, 2.8f, 2.6f, 2.9f, 2.8f, 2.5f, 2.8f },
    { 2.9f, 2.9f, 2.9f, 2.9f, 2.9f, 2.9f, 2.9f, 2.9f },
    { 0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 1.0f, 1.0f, 1.0f },
    { 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.1f, 2.1f, 2.1f },
    { 1.5f, 1.5f, 1.5f, 1.5f, 1.5f, 1.3f, 1.3f, 1.3f },
    { 0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 1.0f, 1.0f, 1.0f },
    { 9.5f, 8.0f, 8.5f, 8.4f, 9.0f, 9.4f, 8.1f, 8.8f },
    { 1.8f, 1.8f, 1.8f, 1.8f, 1.8f, 1.8f, 1.8f, 1.8f },
    { 1.4f, 1.4f, 1.4f, 1.4f, 1.4f, 1.4f, 1.4f, 1.4f },
    { 1.5f, 1.5f, 1.5f, 1.5f, 1.5f, 1.5f, 1.5f, 1.5f },
    { 3.7f, 3.7f, 3.7f, 3.7f, 3.7f, 3.3f, 3.3f, 3.3f },
    { 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f },
    { 0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 0.9f, 0.9f, 0.9f },
    { 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 1.9f, 1.9f, 1.9f },
    { 2.2f, 2.2f, 2.2f, 2.2f, 2.2f, 1.2f, 1.2f, 1.2f },
};

/* Of room's places anyone may use within the watched enemy's danger distance `which` of obj, the
   nearest to pos that nothing hides from it (-1: none).
   Both games. */
s8 find_clear_room_node_beyond_range(DrawObjFull *obj, const f32 *pos, s32 which) {
    s32 nplaces;
    s32 r;
    s32 room;
    SglPlace *pl;
    s32 j;
    s32 ids[0x80];
    f32 dist[0x80];
    s32 hit;
    s32 k;              /* the last pass counts on its own */
    f32 range;
    s32 t;
    s32 i;
    s32 count;
    f32 d;

    /* indexed as one column of D_00838D60 (the original adds `which` first) */
    range = 100.0f * (&D_00838D60[0][which])[D_00839AB0[obj->watched->kind] * 4];
    room = obj->room;
    count = 0;
    pl = gPartnerRooms[room].places;
    nplaces = gPartnerRooms[room].nplaces;
    for (i = 0; i < nplaces; i++, pl++) {
        if (pl->used != 0 && pl->who == 0 && flvecCalcDistance(pl->pos, obj->pos) >= range) {
            d = flvecCalcDistance(pl->pos, pos);
            ids[count] = i;
            dist[count] = d;
            count++;
        }
    }
    if (count == 0) {
        return -1;
    }
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (dist[i] > dist[j]) {
                t = ids[i];
                d = dist[i];
                dist[i] = dist[j];
                ids[i] = ids[j];
                dist[j] = d;
                ids[j] = t;
            }
        }
    }
    r = -1;
    for (k = 0; k < count; k++) {
        if (Coll_IsBlockedOnGrid0(gPartnerRooms[room].places[ids[k]].pos, pos, -1, 0, &hit) == 0) {
            r = ids[k];
            break;
        }
    }
    return r;
}

#pragma pop

#pragma push
#pragma opt_strength_reduction off
/* Whether place `place` of room id has a way of kind 12.
   Both games. */
s32 room_node_has_action_twelve(DrawObjFull *obj, s32 id, s32 unused, s32 place) {
    s32 i;
    SglPlace *pl;

    pl = &D_0084E2BC[id].places[place];
    if (pl->n > 0) {
        for (i = 0; i < pl->n; i++) {
            if (*(u8 *)&pl->kind[i] == 12) {
                return 1;
            }
        }
    }
    return 0;
}

#pragma pop

/* 0 when pos is within r of to.
   Both games. */
s32 positions_not_strictly_within_radius(f32 r, f32 *pos, f32 *to) {
    return !(flvecCalcDistance(pos, to) < r);
}

/* The room's zone that resolve_actor_applicable_room_condition's choice n names (by unk3F, + 1); NULL if none.
   Both games. */
Zone *find_region_object_for_actor(DrawObjFull *obj, s32 n) {
    Zone *found = NULL;
    Zone *z;

    n = resolve_actor_applicable_room_condition(obj, n, obj->room);
    for (z = gZoneList; z != NULL; z = z->next) {
        if ((s8)z->unk3F == n + 1) {
            found = z;
            break;
        }
    }
    return found;
}

/* The same among zones[0..n).
   Both games. */
Zone *find_region_for_actor_condition(DrawObjFull *obj, Zone **zones, s32 n, s32 sw) {
    Zone *found = NULL;
    s32 i;

    sw = resolve_actor_applicable_room_condition(obj, sw, obj->room);
    for (i = 0; i < n; i++) {
        Zone *z = zones[i];
        if ((s8)z->unk3F == sw + 1) {
            found = z;
            break;
        }
    }
    return found;
}

/* How many places room id has.
   Both games. */
s32 get_single_room_node_count(s32 id) {
    return gPartnerRooms[id].nplaces;
}

/* A place of room `room` to go to (not `not`; with check 1 only ones find_single_cross_room_link_by_triplet allows) that
   the partner can reach, picked at random by the places' weights; -1 none.
   Both games. */
s8 choose_weighted_admitted_room_node(DrawObjFull *obj, s32 not, s32 room, s32 check) {
    s32 i;
    s32 n;
    s32 total;
    SglPlace *p;
    s32 off;
    SglPlace *base;
#ifndef VERSION_F2_PAL
    u8 *rv;
    s32 *np;
#endif
    u8 *wt;
    s32 j;
    u8 *wts;
    s32 *pi;
    s32 a;
    s32 b;
    s32 pick;
    s32 place;
    s32 r;
    s8 h;
    s8 g;
    s16 f;
    f32 e;
    f32 c[3];
    f32 d[3];
    s32 list[0x80];

    clear_link_visits_and_occupancy(obj->kind);
    off = get_single_resource_variant_or_minus_one(obj->room, gRoomVariant[obj->room]);
    n = 0;
    total = 0;
    base = gPartnerRooms[room].places;
    i = 0;
#ifdef VERSION_F2_PAL
#define rv (&D_0048AC10.roomVariant[room])
#define np (&gPartnerRooms[room].nplaces)
#else
    rv = &D_0048AC10.roomVariant[room];
    np = &gPartnerRooms[room].nplaces;
#endif
    for (p = base; i < *np; i++, p++) {
        if (p->used != 0) {
            wt = (u8 *)(off + (s32)p + 0x20);
            if (*wt != 0) {
                if (check == 1 && find_single_cross_room_link_by_triplet(room, *rv, i) != 0) {
                    continue;
                }
                if (dispatch_single_room_route_policy(obj, obj->room, obj->waitPlace, i, &h, &g, c, d, &e, &f,
                        1) != -1 &&
                    not != i) {
                    list[n++] = i;
                    total += *wt;
                }
            }
        }
    }
    if (n == 0) {
        return -1;
    }
    for (i = 0, wts = (u8 *)base + off; i < n - 1; i++) {
        pi = &list[i];
        for (j = i + 1; j < n; j++) {
            a = *pi;
            b = list[j];
            if (wts[a * 0x40 + 0x20] < wts[b * 0x40 + 0x20]) {
                *pi = b;
                list[j] = a;
            }
        }
    }
    r = random_number(1) & 0xFFFF;
    if (total != 0 && r != 0) {
        total = r % total;
    }
    pick = 0;
    r = 0;          /* match: the roll's variable sums the weights */
    for (i = 0; i < n; i++) {
        place = list[i];
        r += ((u8 *)&base[place] + off)[0x20];
        if (total <= r) {
            pick = place;
            break;
        }
    }
    return pick;
}
#undef rv
#undef np

/* Place `place` of room id's: its point.
   Both games. */
void copy_single_room_node_xyz(f32 *out, s32 id, s32 place) {
    *(F3 *)out = *(F3 *)gPartnerRooms[id].places[place].pos;
}

#pragma push
#pragma optimization_level 4
/* The nearest place of the room (for who, any when < 0) to pos; with flags & 1 the nearest that
   test_nav_segment_collision says is free to reach. File 2 with flags & 2 compares heights among places within 50 of
   pos on the floor plan, and ranks the others last.
   Both games. */
s8 sort_nearest_active_room_nodes(f32 *pos, s8 who, s32 room, s32 flags) {
    SglPlace *p;
    s32 n;
    s32 i;
    s32 cnt;
    s32 best;
    s32 j;
    s32 idx[0x80];
    f32 d[0x80];
    s32 out;
    f32 t;
#ifndef VERSION_F2_PAL
    SglPlace **pl;
#endif
#ifdef VERSION_F2
    s32 byHeight;
#endif

    best = -1;
    p = gPartnerRooms[room].places;
    n = gPartnerRooms[room].nplaces;
    cnt = 0;
#ifdef VERSION_F2
    byHeight = flags & 2;
#endif
    for (i = 0; i < n; i++, p++) {
        if (p->used != 0 && (who < 0 || p->who == who)) {
#ifdef VERSION_F2
            if (byHeight) {
                Vec3 at = *(Vec3 *)p->pos;
                Vec3 from = *(Vec3 *)pos;

                at.y = 0.0f;
                from.y = 0.0f;
                if (!(flvecCalcDistance((f32 *)&at, (f32 *)&from) <= 50.0f)) {
                    t = 100000;
                } else {
                    t = flAbs(p->pos[1] - pos[1]);
                }
            } else {
                t = flvecCalcDistance(p->pos, pos);
            }
#else
            t = flvecCalcDistance(p->pos, pos);
#endif
            idx[cnt] = i;
            d[cnt] = t;
            cnt++;
        }
    }
    for (i = 0; i < cnt - 1; i++) {
        for (j = i + 1; j < cnt; j++) {
            if (!(d[i] <= d[j])) {
                t = d[i];
                best = idx[i];
                d[i] = d[j];
                idx[i] = idx[j];
                d[j] = t;
                idx[j] = best;
            }
        }
    }
    if (flags & 1) {
#ifdef VERSION_F2_PAL
#define pl (&gPartnerRooms[room].places)
#else
        pl = &gPartnerRooms[room].places;
#endif
        for (i = 0; i < cnt; i++) {
            if (test_nav_segment_collision(pos, (*pl)[idx[i]].pos, (u16 *)&out) == 0) {
                best = idx[i];
                break;
            }
        }
    } else {
        best = idx[0];
    }
    return best;
}
#undef pl

#pragma pop

#ifdef VERSION_F2
/* File 2 only. */
s8 find_group_zero_node_with_segment_filter(f32 *pos, s32 id, s32 how) {
    s32 flags = 1;

    if (how == 1) {
        flags |= 2;
    }
    return sort_nearest_active_room_nodes(pos, 0, id, flags);
}
#else
/* File 1 only. */
s8 find_group_zero_node_with_segment_filter(f32 *pos, s32 id) {
    return sort_nearest_active_room_nodes(pos, 0, id, 1);
}
#endif

#ifdef VERSION_F2
/* File 2 only. */
s8 find_nearest_group_zero_room_node(f32 *pos, s32 id, s32 how) {
    s32 flags = 0;

    if (how == 1) {
        flags |= 2;
    }
    return sort_nearest_active_room_nodes(pos, 0, id, flags);
}
#else
/* File 1 only. */
s8 find_nearest_group_zero_room_node(f32 *pos, s32 id) {
    return sort_nearest_active_room_nodes(pos, 0, id, 0);
}
#endif

/* Whether the way from `from` to `to` (10 up, `to` 20 up) is blocked by something other than
   the kinds a partner can pass (hit gets what it hit).
   Both games. */
s32 test_nav_segment_collision(f32 *from, f32 *to, u16 *hit) {
    f32 a[4];
    f32 b[4];

    *(F3 *)a = *(F3 *)from;
    *(F3 *)b = *(F3 *)to;
    a[1] += 10.0f;
    b[1] = a[1];
    b[1] += 10.0f;
    if (Coll_IsBlockedOnGrid0(a, b, 0x1FFFF, 0, (s32 *)hit) != 0) {
        switch (*hit) {
        case 0x4:
        case 0x10:
        case 0x8:
        case 0x20:
        case 0x40:
        case 0x100:
        case 0x80:
#ifdef VERSION_F2   /* File 2's kinds: 0x1000 and 0x8000 */
        case 0x1000:
        case 0x8000:
#else
        case 0x800:
        case 0x200:
        case 0x1000:
#endif
            break;
        default:
            return 1;
        }
    }
    return 0;
}

extern f32 D_00839280[][8];     /* by the partner's motion row and its unkB98: how far it gets a frame */
extern u8 gOptionsHalfRate[];

/* How many frames motion takes the partner from `from` to `to`, by its speed for the motion's row
   (rows 0-6 also by unkB9B); half as many while gOptionsHalfRate.
   match: each condition switch names Fine and Caution beside its default; with that the compiler keeps the
   test for Caution that the original has.
   Both games. */
u32 estimate_actor_travel_units(DrawObjFull *obj, s32 motion, const f32 *from, const f32 *to) {
    f32 d;
    f32 t;
    f32 speed;
    s32 row;

    d = flvecCalcDistance(from, to);
    switch (motion) {
    case 1:
        switch (obj->condition) {
        case 0:
        case 1:
        default:
            row = 0;
            break;
        case 2:
            row = 1;
            break;
        case 3:
            row = 2;
            break;
        }
        break;
    case 2:
        switch (obj->condition) {
        case 0:
        case 1:
        default:
            row = 3;
            break;
        case 2:
            row = 4;
            break;
        case 3:
            row = 5;
            break;
        }
        break;
    case 3:
        switch (obj->condition) {
        case 0:
        case 1:
        default:
            row = 6;
            break;
        case 2:
            row = 1;
            break;
        case 3:
            row = 2;
            break;
        }
        break;
    case 0x1A:
        row = 7;
        break;
    case 0x22:
        row = 8;
        break;
    case 0x23:
        row = 9;
        break;
    case 0x24:
        row = 0xA;
        break;
    case 0x27:
        row = 0xB;
        break;
    case 0x31:
        row = 0xC;
        break;
    case 0x2E:
        row = 0xD;
        break;
    case 0x2F:
        row = 0xE;
        break;
    default:
        row = 0;
        break;
    }
    speed = D_00839280[row][obj->character];
    if (gOptionsHalfRate[0] != 0) {
        t = d / speed / 2.0f;
    } else {
        t = d / speed;
    }
    return t;
}

/* collect_matching_region_objects at a point by the partner (by its action: where it stands, or ahead).
   Both games. */
s32 collect_actor_current_or_forward_regions(DrawObjFull *obj, Zone **a) {
    s32 r;
    f32 v[3];
    u8 m;

    switch (obj->motionKind) {
    default:
        m = 1;
        break;
    case 0x1A:
        m = 0;
        break;
    }
    switch (m) {
    case 0:
        v[0] = obj->pos[0];
        v[1] = obj->pos[1];
        v[2] = obj->pos[2];
        r = collect_matching_region_objects(50.0f, obj, v, a);
        break;
    case 1:
        v[0] = obj->pos[0] + (46.0f + obj->unk1B4[0]) * func_003400C0(obj->unk92);
        v[2] = obj->pos[2] + (46.0f + obj->unk1B4[0]) * func_00340100(obj->unk92);
        v[1] = obj->pos[1];
        r = collect_matching_region_objects(50.0f, obj, v, a);
        break;
    case 2:
        v[0] = obj->pos[0] + 46.0f * func_003400C0(obj->unk92);
        v[2] = obj->pos[2] + 46.0f * func_00340100(obj->unk92);
        v[1] = obj->pos[1];
        break;
    case 3:
        v[0] = obj->pos[0] + obj->unk1B4[0] * func_003400C0(obj->unk92);
        v[2] = obj->pos[2] + obj->unk1B4[0] * func_00340100(obj->unk92);
        v[1] = obj->pos[1];
        r = collect_matching_region_objects(60.0f, obj, v, a);
        break;
    }
    return r;
}

/* The zones (on, and not unk3D) at pos (kind 0x85: at the partner; 0x80/0x81 within r) whose
   top is near pos's height, into out by priority (unk32); how many.
   Both games. */
s32 collect_matching_region_objects(f32 r, DrawObjFull *obj, f32 *pos, Zone **out) {
    s32 ok;
    Zone *z;
    s32 n = 0;
    s32 p[2];
    s32 q[2];
    f32 y;
    f32 top;
    s32 i;
    s32 j;
    Zone **pi;
    Zone *a;
    Zone *b;

    z = gZoneList;
    p[0] = pos[0];
    p[1] = pos[2];
    while (z != NULL) {
        if (z->on == 0) {
            z = z->next;
        } else if (z->unk3D != 0) {
            z = z->next;
        } else {
            switch (z->kind) {
            case 0x80:
            case 0x81:
                if (Polygon_IsPointInsideOrNear(z->corner, p, r, 4) == 0) {
                    z = z->next;
                    continue;
                }
                break;
            case 0x85:
                q[0] = obj->pos[0];
                q[1] = obj->pos[2];
                if (Polygon_ContainsPointInt(z->corner, q, 4) == 0) {
                    z = z->next;
                    continue;
                }
                break;
            default:
                if (Polygon_ContainsPointInt(z->corner, p, 4) == 0) {
                    z = z->next;
                    continue;
                }
                break;
            }
            top = z->top;
            y = pos[1];
            ok = 0;
            if (!(top <= y)) {
                if (top <= 200.0f + y) {
                    ok = 1;
                }
            } else if (top < y) {
                if (!((f32)z->bottom < y)) {
                    ok = 1;
                }
            } else {
                ok = 1;
            }
            if (ok != 0) {
                out[n++] = z;
            }
            z = z->next;
        }
    }
    for (i = 0; i < n - 1; i++) {
        pi = &out[i];   /* match: a local declared before a and b, so the three take the original's registers */
        for (j = i + 1; j < n - 1; j++) {
            a = *pi;
            b = out[j];
            if (a->unk32 > b->unk32) {
                *pi = b;
                out[j] = a;
            }
        }
    }
    return n;
}

/* The place (of the room's, for id unk1E2) at pos: by mode 2, 1 or (0) as the partner's state
   says.
   Both games. */
s32 select_position_node_query_mode(DrawObjFull *obj, f32 *pos, s32 mode) {
    s32 m = 0;
#ifdef VERSION_F2
    s32 how = obj->motionKind == 0x1A;
#define PLACE_HOW , how
#else
#define PLACE_HOW
#endif
    s32 r;

    switch (mode) {
    case 0:
    default:
        if (obj->unk105B == 0) {
            if (test_single_actor_busy_state(obj)) {
                m = 1;
            }
        } else {
            m = 1;
        }
        break;
    case 1:
        m = 1;
        break;
    case 2:
        m = 2;
        break;
    }
    switch (m) {
    default:
        r = (s8)find_group_zero_node_with_segment_filter(pos, obj->room PLACE_HOW);
        if (r < 0) {
            r = (s8)find_nearest_group_zero_room_node(pos, obj->room PLACE_HOW);
        }
        break;
    case 1:
        r = (s8)find_nearest_group_zero_room_node(pos, obj->room PLACE_HOW);
        if (r < 0) {
            obj->waitPlace = find_group_zero_node_with_segment_filter(pos, obj->room PLACE_HOW);
        }
        break;
    case 2:
        r = (s8)find_group_zero_node_with_segment_filter(pos, obj->room PLACE_HOW);
        break;
    }
    return r;
}
#undef PLACE_HOW

/* The place after place's first way on, along its kind 12 way; -1 when there is none.
   Both games. */
s32 find_chained_action_twelve_neighbor(DrawObjFull *obj, s32 room, s32 place) {
    SglPlace *places = gPartnerRooms[room].places;
    SglPlace *p = &places[place];
    s32 r;
    s32 i;
    s32 next;

    if (p->n <= 0) {
        return -1;
    }
    next = p->next[0];
    r = -1;
    if (next == -1) {
        return -1;
    }
    p = &places[next];
    if (p->n <= 0) {
        return -1;
    }
    for (i = 0; i < p->n; i++) {
        if ((u8)p->kind[i] == 0xC) {
            r = p->next[i];
        }
    }
    return r;
}

/* The place the partner heads for: its own in this room, else the link's (unk10AA).
   Both games. */
s32 get_actor_destination_node(DrawObjFull *obj) {
    if (obj->room == obj->goalRoom) {
        return obj->goalPlace;
    }
    /* match: the address as integers keeps the original's operand order. */
    return ((SglLink *)((s32)gPartnerBufs.links + obj->unk10AA * (s32)sizeof(SglLink)))->place;
}

/* That place's position.
   File 1 only. */
void copy_actor_destination_xyz(f32 *out, DrawObjFull *obj) {
    copy_single_room_node_xyz(out, obj->room, get_actor_destination_node(obj));
}
