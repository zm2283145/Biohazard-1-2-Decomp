// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > finding_the_way.c */
/* SINGLE.BIN, the computer-controlled partner: the shortest way between two places of a room, and through the links
   from one room to another, over the ways it is able to take. */
#include "partner_ai.h"

s32 admit_single_cross_room_link_condition(DrawObjFull *obj, SglLink *l);
s8 select_single_cross_room_route(DrawObjFull *obj, s32 id, s32 room, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa,
                 f32 *pb, s16 *link);
s32 find_link_route_via_adjacency(DrawObjFull *obj, s32 from, s32 to, u8 *closed);
u8 get_single_cross_room_adjacency_byte(s32 i, s32 player);

#ifdef VERSION_F2   /* File 2 keeps collect_sorted_room_links's links in the type it writes */
typedef u16 LinkId;
#else
typedef u8 LinkId;  /* @bug collect_sorted_room_links writes u16s; File 1 reads them back as bytes */
#endif

s8 select_room_route_from_four_rankeds(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist);
s8 select_room_route_from_first_ranked(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist);
s8 select_lowest_bounded_cost_room_route(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist);
s32 admit_single_room_condition_record(DrawObjFull *obj, s32 n, s32 id);
extern s8 D_008A34C0[0x80];     /* the search's places: 1 visited/closed, -1 open */
f32 search_neighbor_room_costs(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next, f32 total);
extern u16 gRoomState[][6];

#pragma push
#pragma optimization_level 4
/* The links out of room id's variant that obj can take and a way reaches (dispatch_single_room_route_policy, from place
   to the link's place, or back with reverse): lists them nearest first with each way's next two places and
   their positions (not with noPaths); how many.
   Both games. */
s32 collect_sorted_room_links(DrawObjFull *obj, s32 id, s32 variant, s32 place, u16 *idx, s8 *na, s8 *nb, F3 *pa,
                  F3 *pb, u8 *used, s32 reverse, s32 noPaths) {
    f32 cost[16];
    F3 p;
    F3 q;
    f32 d;
    s16 link;
    s8 a;
    s8 b;
    u8 t;
    s32 i;
    s32 n;
    s32 j;
    s8 r;
    SglLink *l;

    n = 0;
    l = gPartnerBufs.links;
    for (i = 0; i < gPartnerBufs.size; i++, l++) {
        if (used[i] == 0 && l->room == id && l->variant == variant && admit_single_cross_room_link_condition(obj, l) != 0) {
            if (reverse == 0) {
                r = dispatch_single_room_route_policy(obj, id, place, l->place, &a, &b, (f32 *)&p, (f32 *)&q, &d, &link, 1);
            } else {
                r = dispatch_single_room_route_policy(obj, id, l->place, place, &a, &b, (f32 *)&p, (f32 *)&q, &d, &link, 1);
            }
            if (r != -1) {
                idx[n] = i;
                cost[n] = d;
                if (noPaths == 0) {
                    na[n] = a;
                    nb[n] = b;
                    pa[n] = p;
                    pb[n] = q;
                }
                n++;
            }
        }
    }
    if (n == 0) {
        return 0;
    }
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (cost[i] > cost[j]) {
                t = idx[i];
                d = cost[i];
                idx[i] = idx[j];
                cost[i] = cost[j];
                idx[j] = t;
                cost[j] = d;
                if (noPaths == 0) {
                    a = na[i];
                    b = nb[i];
                    p = pa[i];
                    q = pb[i];
                    na[i] = na[j];
                    nb[i] = nb[j];
                    pa[i] = pa[j];
                    pb[i] = pb[j];
                    na[j] = a;
                    nb[j] = b;
                    pa[j] = p;
                    pb[j] = q;
                }
            }
        }
    }
    return n;
}

/* collect_sorted_room_links with the listed indices kept as bytes.
   Both games. */
s32 collect_sorted_room_link_bytes(DrawObjFull *obj, s32 id, s32 variant, s32 place, u8 *idx, s8 *na, s8 *nb, F3 *pa,
                  F3 *pb, u8 *used, s32 reverse, s32 noPaths) {
    f32 cost[16];
    F3 p;
    F3 q;
    f32 d;
    s16 link;
    s8 a;
    s8 b;
    u8 t;
    s32 i;
    s32 n;
    s32 j;
    s8 r;
    SglLink *l;

    n = 0;
    l = gPartnerBufs.links;
    for (i = 0; i < gPartnerBufs.size; i++, l++) {
        if (used[i] == 0 && l->room == id && l->variant == variant && admit_single_cross_room_link_condition(obj, l) != 0) {
            if (reverse == 0) {
                r = dispatch_single_room_route_policy(obj, id, place, l->place, &a, &b, (f32 *)&p, (f32 *)&q, &d, &link, 1);
            } else {
                r = dispatch_single_room_route_policy(obj, id, l->place, place, &a, &b, (f32 *)&p, (f32 *)&q, &d, &link, 1);
            }
            if (r != -1) {
                idx[n] = i;
                cost[n] = d;
                if (noPaths == 0) {
                    na[n] = a;
                    nb[n] = b;
                    pa[n] = p;
                    pb[n] = q;
                }
                n++;
            }
        }
    }
    if (n == 0) {
        return 0;
    }
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (cost[i] > cost[j]) {
                t = idx[i];
                d = cost[i];
                idx[i] = idx[j];
                cost[i] = cost[j];
                idx[j] = t;
                cost[j] = d;
                if (noPaths == 0) {
                    a = na[i];
                    b = nb[i];
                    p = pa[i];
                    q = pb[i];
                    na[i] = na[j];
                    nb[i] = nb[j];
                    pa[i] = pa[j];
                    pb[i] = pb[j];
                    na[j] = a;
                    nb[j] = b;
                    pa[j] = p;
                    pb[j] = q;
                }
            }
        }
    }
    return n;
}

#pragma pop

/* The partner's next two places (and points) toward unk100D in room `room` (another room:
   select_single_cross_room_route).
   Both games. */
s8 select_actor_room_route(DrawObjFull *obj, s32 unused, s32 room) {
    s8 r;
    f32 dist;

    if (obj->room == room) {
        r = dispatch_single_room_route_policy(obj, obj->room, obj->waitPlace, obj->goalPlace, &obj->nextPlace,
                          &obj->prevNextPlace, obj->nextPos, obj->prevNextPos, &dist, &obj->unk10AA, 0);
    } else {
        r = select_single_cross_room_route(obj, obj->room, obj->goalRoom, obj->waitPlace, obj->goalPlace,
                &obj->nextPlace,
                          &obj->prevNextPlace, obj->nextPos, obj->prevNextPos, &obj->unk10AA);
    }
    obj->searchPlace = obj->waitPlace;
    return r;
}

/* The partner's way from place `from` of room id to place `to` of another room: through a link of id's
   that leads into room and is a link's pair there, else through a pair the link table joins
   (find_link_route_via_adjacency). Gives the first two places and their positions and the link taken (-1: none);
   returns the first place.
   Both games. */
s8 select_single_cross_room_route(DrawObjFull *obj, s32 id, s32 room, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa,
                 f32 *pb, s16 *link) {
    s32 i;
    u16 out[16];
    s32 r;
    u16 in[16];
    s8 first[16];
    s32 m;
    s32 j;
    s8 second[16];
    F3 posA[16];
    s32 n;
    u8 *used;
    F3 posB[16];
    s32 k;
    u8 closed[0x200];
    SglLink *l;

    r = -1;
    if (obj->status & 8) {
        return r;
    }
    if (obj->status & PARTNER_NO_LINKS) {
        return r;
    }
    used = get_single_actor_cross_room_visit_mask(obj->kind);
    n = collect_sorted_room_links(obj, id, gRoomVariant[id], from, out, first, second, posA, posB, used, 0, 0);
    if (n == 0) {
        return r;
    }
    m = collect_sorted_room_links(obj, room, gRoomVariant[room], to, in, NULL, NULL, NULL, NULL, used, 1, 1);
    if (m == 0) {
        return r;
    }
    for (i = 0; i < n; i++) {
        l = &gPartnerBufs.links[out[i]];
        if (l->toRoom == room) {
            for (j = 0; j < m; j++) {
                if (l->pair == in[j]) {
                    r = i;
                    goto found;
                }
            }
        }
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            if (get_single_cross_room_adjacency_byte(out[i], in[j]) == 1) {
                l = &gPartnerBufs.links[out[i]];
                memcpy(closed, used, gPartnerBufs.size);
                for (k = 0; k < n; k++) {
                    closed[out[k]] = 1;
                }
                r = find_link_route_via_adjacency(obj, l->pair, in[j], closed);
                if (r != -1) {
                    r = i;
                    goto found;
                }
            }
        }
    }
found:
    *link = -1;
    if (r != -1) {
        k = out[r];
        l = &gPartnerBufs.links[k];
        *link = k;
        *na = first[r];
        *nb = second[r];
        *(F3 *)pa = posA[r];
        *(F3 *)pb = posB[r];
        r = first[r];
        if (l->place == r) {
            for (k = 0; k < n; k++) {
                used[out[k]] = 1;
            }
        }
    }
    return r;
}

#pragma push
#pragma optimization_level 4
/* The way from link from's room on to link to: a link out of it that obj can take whose other end is
   to, or else, through links the table joins to `to` (get_single_cross_room_adjacency_byte), from theirs; which of the room's
   links (-1: none). The links tried go into closed.
   Both games. */
s32 find_link_route_via_adjacency(DrawObjFull *obj, s32 from, s32 to, u8 *closed) {
    LinkId ids[16];
    SglLink *l;
    s32 i;
    s32 r;
    s32 n;

    r = -1;
    l = &gPartnerBufs.links[from];
    n = collect_sorted_room_links(obj, l->room, gRoomVariant[l->room], l->place, (u16 *)ids, NULL, NULL, NULL, NULL,
            closed, 0,
                      1);
    if (n == 0) {
        return r;
    }
    for (i = 0; i < n; i++) {
        if (ids[i] != from) {
            l = &gPartnerBufs.links[ids[i]];
            if (l->pair == to) {
                r = i;
                goto done;
            }
        }
    }
    for (i = 0; i < n; i++) {
        closed[ids[i]] = 1;
    }
    for (i = 0; i < n; i++) {
        if (ids[i] != from && get_single_cross_room_adjacency_byte(ids[i], to) == 1) {
            r = find_link_route_via_adjacency(obj, gPartnerBufs.links[ids[i]].pair, to, closed);
        }
    }
done:
    return r;
}

#pragma pop

/* The way from place `from` to place `to` of room id (mode 0, 1 or 2 picks the search): the
   next places and their points; *link gets the room link at `to` the partner may take (-1:
   none). -1 when there is none.
   Both games. */
s8 dispatch_single_room_route_policy(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *e, s16 *link, s32 mode) {
    s32 r;
    s32 i;
    SglLink *l;
#ifndef VERSION_F2_PAL
    u8 *rv;
#endif
    f32 v[4];

    if (from == to) {
        *na = from;
        *nb = from;
        copy_single_room_node_xyz(v, id, from);
        *(F3 *)pa = *(F3 *)v;
        *(F3 *)pb = *(F3 *)v;
        r = from;
    } else {
        if (find_single_cross_room_link_by_triplet(id, gRoomVariant[id], to) != 0 && admit_single_room_node_edge(obj,
                to, -1, id) == 0) {
            return -1;
        }
        if (mode == 0) {
            r = select_room_route_from_four_rankeds(obj, id, from, to, na, nb, pa, pb, e);
        } else if (mode == 1) {
            r = select_room_route_from_first_ranked(obj, id, from, to, na, nb, pa, pb, e);
        } else {
            r = select_lowest_bounded_cost_room_route(obj, id, from, to, na, nb, pa, pb, e);
        }
    }
    *link = -1;
    if (r != -1) {
        l = gPartnerBufs.links;
#ifdef VERSION_F2_PAL
#define rv (&D_0048AC10.roomVariant[id])
#else
        rv = &D_0048AC10.roomVariant[id];
#endif
        for (i = 0; i < gPartnerBufs.size; i++, l++) {
            if (l->room == id && l->variant == *rv && l->place == to) {
                if (admit_single_cross_room_link_condition(obj, l) == 1) {
                    *link = i;
                    break;
                }
            }
        }
    }
    return r;
}
#undef rv

/* The room link at place `place` of room/variant, or NULL.
   Both games. */
SglLink *find_single_cross_room_link_by_triplet(s32 room, s32 variant, s32 place) {
    SglLink *l = gPartnerBufs.links;
    s32 i;

    for (i = 0; i < gPartnerBufs.size; i++, l++) {
        if (l->room == room && l->variant == variant && l->place == place) {
            return l;
        }
    }
    return NULL;
}

/* The room link at place `place` of room/variant that obj can take (admit_single_cross_room_link_condition), or NULL.
   Both games. */
SglLink *find_admitted_single_cross_room_link(DrawObjFull *obj, s32 room, s32 variant, s32 place) {
    s32 i;
    SglLink *l = gPartnerBufs.links;

    for (i = 0; i < gPartnerBufs.size; i++, l++) {
        if (l->room == room && l->variant == variant && l->place == place) {
            if (admit_single_cross_room_link_condition(obj, l) == 1) {
                return l;
            }
        }
    }
    return NULL;
}

/* Both games. */
s32 admit_single_cross_room_link_condition(DrawObjFull *obj, SglLink *l) {
    return admit_single_room_condition_record(obj, l->unk3, l->room);
}

/* Both games. */
s32 follow_first_ranked_room_route_recursive(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next,
                  f32 *dist) {
    s32 k = 0;
    s32 hop;
    s32 got;
    s32 found;
    u8 c;

    D_008A34C0[at] = 1;
    got = -1;
    found = got;
    for (; k < 1; k++) {
        c = gPartnerRooms[id].routes[at * 4 + k + to * gPartnerRooms[id].nplaces * 4];
        if (c == 0xFF) {
            continue;
        }
        hop = pl[at].next[c];
        if (hop < 0) {
            continue;
        }
        if (D_008A34C0[hop] != -1) {
            continue;
        }
        if (admit_single_room_node_edge(obj, at, hop, id) == 0) {
            continue;
        }
        *dist += pl[at].cost[k];
        if (to == hop) {
            got = hop;
            found = 1;
            break;
        }
        if (follow_first_ranked_room_route_recursive(obj, id, pl, hop, to, depth + 1, next, dist) != -1) {
            got = hop;
            found = 1;
            break;
        }
    }
    D_008A34C0[at] = -1;
    if (depth == 1) {
        *next = got;
    }
    return found;
}

/* Search 3 for the shortest way from `from` to `to`: each place `from` leads to, then search_neighbor_room_costs on.
   Both games. */
s8 select_lowest_bounded_cost_room_route(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist) {
    f32 best;
    s32 nb2 = -1;
    s32 hop;
    s32 r;
    s32 k;
    SglPlace *pl;
    s32 next;
    f32 d;

    best = 10000;
    r = nb2;
    pl = gPartnerRooms[id].places;
    if (from == to) {
        r = from;
    } else {
        for (k = 0; k < 4; k++) {
            hop = pl[from].next[k];
            if (hop < 0) {
                continue;
            }
            if (admit_single_room_node_edge(obj, from, hop, id) == 0) {
                continue;
            }
            if (hop == to) {
                r = hop;
                break;
            }
            memset(D_008A34C0, 0xFF, 0x80);
            D_008A34C0[from] = 1;
            d = search_neighbor_room_costs(obj, id, pl, hop, to, 1, &next, (u32)pl[from].cost[k]);
            if (!(best <= d)) {
                r = hop;
                best = d;
                nb2 = next;
            }
        }
    }
    if (r != -1) {
        *na = r;
        if (nb2 != -1) {
            *nb = nb2;
        } else {
            *nb = to;
        }
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
        *dist = best;
    } else {
        *na = from;
        *nb = from;
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
    }
    return r;
}

/* The search's walk from place at toward to (four links a place): the length of the shortest way found
   (10000: none), its first step in *next at depth 1.
   Both games. */
f32 search_neighbor_room_costs(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next, f32 total) {
    f32 r;
    f32 best = 10000;
    s32 k;
    f32 d;
    s32 hop;
    s32 n = 0;
    s32 got = -1;

    D_008A34C0[at] = 1;
    for (k = 0; k < 4; k++) {
        hop = pl[at].next[k];
        if (hop < 0) {
            continue;
        }
        if (D_008A34C0[hop] != -1) {
            continue;
        }
        if (admit_single_room_node_edge(obj, at, hop, id) == 0) {
            continue;
        }
        n++;
        d = total + pl[at].cost[k];
        if (to == hop) {
            best = d;
            got = hop;
            break;
        }
        r = search_neighbor_room_costs(obj, id, pl, hop, to, depth + 1, next, d);
        if (!(best <= r)) {
            best = r;
            got = hop;
        }
    }
    D_008A34C0[at] = -1;
    if (n == 0) {
        best = 10000;
    }
    if (depth == 1) {
        *next = got;
    }
    return best;
}

/* Both games. */
s8 select_room_route_from_four_rankeds(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist) {
    s32 nb2 = -1;
    s32 hop;
    s32 r;
    s32 k;
    u8 c;
    SglPlace *pl;
    s32 i;
    s32 next;

    r = nb2;
    pl = gPartnerRooms[id].places;
    if (from == to) {
        r = from;
    } else {
        for (k = 0; k < 4; k++) {
            c = gPartnerRooms[id].routes[from * 4 + k + to * gPartnerRooms[id].nplaces * 4];
            if (c == 0xFF) {
                continue;
            }
            hop = pl[from].next[c];
            if (hop < 0) {
                continue;
            }
            if ((1 << obj->kind) & gPartnerRooms[id].seen[hop]) {
                continue;
            }
            if (admit_single_room_node_edge(obj, from, hop, id) == 0) {
                continue;
            }
            *dist = pl[from].cost[k];
            if (hop == to) {
                r = hop;
                break;
            }
            for (i = 0; i < 128; i++) {
                if ((1 << obj->kind) & gPartnerRooms[id].seen[i]) {
                    D_008A34C0[i] = 1;
                } else {
                    D_008A34C0[i] = -1;
                }
            }
            D_008A34C0[from] = 1;
            if (follow_first_ranked_room_route_recursive(obj, id, pl, hop, to, 1, &next, dist) != -1) {
                nb2 = next;
                r = hop;
                break;
            }
        }
    }
    if (r != -1) {
        *na = r;
        if (nb2 != -1) {
            *nb = nb2;
        } else {
            *nb = to;
        }
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
    } else {
        *na = from;
        *nb = from;
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
    }
    return r;
}

/* The depth-first part of search 1: from place `at` on to `to`; *next gets the second step
   (at depth 1), *dist adds up. 1 when found, -1 not.
   Both games. */
s32 follow_ranked_room_route(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next,
                  f32 *dist) {
    s32 k = 0;
    s32 hop;
    s32 got;
    s32 found;
    u8 c;

    D_008A34C0[at] = 1;
    got = -1;
    found = got;
    for (; k < 1; k++) {
        c = gPartnerRooms[id].routes[at * 4 + k + to * gPartnerRooms[id].nplaces * 4];
        if (c == 0xFF) {
            continue;
        }
        hop = pl[at].next[c];
        if (hop < 0) {
            continue;
        }
        if (D_008A34C0[hop] != -1) {
            continue;
        }
        if (admit_single_room_node_edge(obj, at, hop, id) == 0) {
            continue;
        }
        *dist += pl[at].cost[k];
        if (to == hop) {
            got = hop;
            found = 1;
            break;
        }
        if (follow_ranked_room_route(obj, id, pl, hop, to, depth + 1, next, dist) != -1) {
            got = hop;
            found = 1;
            break;
        }
    }
    D_008A34C0[at] = -1;
    if (depth == 1) {
        *next = got;
    }
    return found;
}

/* Search 1 for the way from `from` to `to`: the first route step, then follow_ranked_room_route on.
   Both games. */
s8 select_room_route_from_first_ranked(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist) {
    s32 nb2 = -1;
    s32 hop;
    s32 r;
    s32 k;
    u8 c;
    SglPlace *pl;
    s32 i;
    s32 next;

    r = nb2;
    pl = gPartnerRooms[id].places;
    if (from == to) {
        r = from;
    } else {
        for (k = 0; k < 1; k++) {
            c = gPartnerRooms[id].routes[from * 4 + k + to * gPartnerRooms[id].nplaces * 4];
            if (c == 0xFF) {
                continue;
            }
            hop = pl[from].next[c];
            if (hop < 0) {
                continue;
            }
            if ((1 << obj->kind) & gPartnerRooms[id].seen[hop]) {
                continue;
            }
            if (admit_single_room_node_edge(obj, from, hop, id) == 0) {
                continue;
            }
            *dist = pl[from].cost[k];
            if (hop == to) {
                r = hop;
                break;
            }
            for (i = 0; i < 128; i++) {
                if ((1 << obj->kind) & gPartnerRooms[id].seen[i]) {
                    D_008A34C0[i] = 1;
                } else {
                    D_008A34C0[i] = -1;
                }
            }
            D_008A34C0[from] = 1;
            if (follow_ranked_room_route(obj, id, pl, hop, to, 1, &next, dist) != -1) {
                nb2 = next;
                r = hop;
                break;
            }
        }
    }
    if (r != -1) {
        *na = r;
        if (nb2 != -1) {
            *nb = nb2;
        } else {
            *nb = to;
        }
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
    } else {
        *na = from;
        *nb = from;
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
    }
    return r;
}

/* Bit b of w. (Through an inline the test stays a branch, as in the original, instead of
   folding into a set-if.)
   Both games. */
static inline s32 BitOf(u16 w, s32 b) {
    return w & (1 << b);
}

/* Switch n of room id if it concerns the partner (kind 1: by who), else -1.
   Both games. */
s32 resolve_actor_applicable_room_condition(DrawObjFull *obj, s32 n, s32 id) {
    SglSwitch *sw;
    SglRoom *rm;
    s32 r = -1;

    rm = &gPartnerRooms[id];
    sw = &rm->sw[n];

    if (sw->on != 0) {
        switch (sw->kind) {
        default:
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            r = n;
            break;
        case 1:
            switch (sw->who) {
            default:
            case 0:
            case 1:
                r = n;
                break;
            case 2:
                if (sw->whoArg == obj->character) {
                    r = n;
                }
                break;
            case 3:
                if (sw->whoArg == obj->kind) {
                    r = n;
                }
                break;
            case 4:
                if (obj->isNpc != 0) {
                    r = n;
                }
                break;
            case 5:
                if (obj->isNpc != 0 && sw->whoArg == obj->character) {
                    r = n;
                }
                break;
            case 6:
                if (obj->isNpc != 0 && sw->whoArg == obj->kind) {
                    r = n;
                }
                break;
            case 7:
            case 8:
                break;
            }
#ifdef VERSION_F2_PAL
            return r;   /* match: this leaves two delay slots empty */
#else
            break;
#endif
        }
    }
    return r;
}

/* Whether switch n of room id lets the partner through.
   Both games. */
s32 admit_single_room_condition_record(DrawObjFull *obj, s32 n, s32 id) {
    SglSwitch *sw = gPartnerRooms[id].sw + n;

    switch (sw->kind) {
    case 0:
    case 2:
        if (resolve_actor_applicable_room_condition(obj, n, id) == -1) {
            return 0;
        }
        if (BitOf(gRoomState[id][0], sw->id)) {
            return 0;
        }
        break;
    case 1:
    case 6:
    case 13:
        if (resolve_actor_applicable_room_condition(obj, n, id) == -1) {
            return 0;
        }
        break;
    case 7:
        switch (sw->id2) {
        case 19:
        case 20:
            if (resolve_actor_applicable_room_condition(obj, n, id) == -1) {
                return 0;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 40:
#ifdef VERSION_F2   /* File 2 has four more switches */
        case 41:
        case 42:
        case 43:
        case 44:
#endif
            break;
        }
        break;
    case 3:
    case 4:
    case 5:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    }
    return 1;
}

/* Whether the partner may go from place `from` to `to` (-1: just whether it may leave `from`)
   in room id: the way's kind, its conditions, and the place's switch.
   Both games. */
s32 admit_single_room_node_edge(DrawObjFull *obj, s32 from, s32 to, s32 id) {
    s32 slot = -1;
    s32 sw = 0;
    SglPlace *pl;
    s32 i;
    u32 w;
    u8 c;

    if (from == to) {
        return 1;
    }
    pl = &gPartnerRooms[id].places[from];
    if (to == -1) {
        sw = 1;
    } else {
        for (i = 0; i < 4; i++) {
            if (pl->next[i] == to) {
                slot = i;
                break;
            }
        }
        if (slot == -1) {
            return 0;
        }
        switch ((u8)pl->kind[slot]) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
        case 12:
        case 13:
            if (obj->status & 8) {
                return 0;
            }
            if (obj->status & PARTNER_NO_LINKS) {
                return 0;
            }
            sw = 1;
            break;
        case 10:
            if (obj->status & 8) {
                return 0;
            }
            if (obj->status & PARTNER_NO_LINKS) {
                return 0;
            }
            sw = 1;
            goto check;
        case 0:
        default:
            break;
        }
        w = pl->keys[slot];
            for (i = 0; i < 4; i++) {
            c = w >> (i * 8);
            switch (c) {
            case 0:
                break;
            case 1:
            case 3:
                if (gPartnerRooms[id].ids[i] == 0) {
                    return 0;
                }
                break;
            case 2:
                if (gPartnerRooms[id].ids[i] != 0) {
                    return 0;
                }
                break;
            }
        }
    }
check:
    if (sw != 0) {
        if (pl->sw != -1 && admit_single_room_condition_record(obj, pl->sw, id) == 0) {
            return 0;
        }
    }
    return 1;
}

/* Player n's buffer.
   Both games. */
u8 *get_single_actor_cross_room_visit_mask(s32 n) {
    return gPartnerBufs.buf + n * gPartnerBufs.size;
}

/* Clears player n's buffer and its bit in every room's places.
   Both games. */
void clear_link_visits_and_occupancy(s32 n) {
    s32 i;
    u8 *p;
    s32 k;
    u8 mask;
    s32 room;

    p = get_single_actor_cross_room_visit_mask(n);
    for (i = 0; (u32)i < gPartnerBufs.size; i++) {
        *p++ = 0;
    }
    mask = ~(1 << n);
    for (i = 0; i < 128; i++) {
#ifdef VERSION_F2_PAL
        for (k = 0; k < 128; k++) {
#else
        for (k = 127; k >= 0; k--) {
#endif
            gPartnerRooms[i].seen[k] &= mask;
        }
    }
}

/* A player's byte for link i (the link buffers).
   Both games. */
u8 get_single_cross_room_adjacency_byte(s32 i, s32 player) {
    return gPartnerBufs.unk8[i + player * gPartnerBufs.size];
}
