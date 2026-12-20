// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > rooms > rooms.c */
/* GAME.BIN: the room's route nodes (32 at most, from the room data): each with up to four
   neighbours, and a matrix (n by n bytes) for routing between them. */

#include "common.h"
#include "gamedecl.h"
#include "vu0.h"

typedef struct {
    u8 used;            /* 0x00 */
    u8 nlinks;          /* 0x01 */
    s16 unk2;           /* 0x02 */
    f32 pos[3];         /* 0x04 */
    u8 unk10[4];
    s8 links[4];        /* 0x14: -1: none */
    u8 unk18[0x40 - 0x18];
} NavNode;              /* 0x40 */

typedef struct {
    s32 used;           /* 0x00 */
    f32 pos[3];         /* 0x04 */
    s32 links[4];       /* 0x10: -1: none */
    s32 unk20;
    s32 unk24;          /* 0x24 */
} NavNodeDef;

extern NavNode gRoomNavNodes[32];
extern u8 D_0070F140[32 * 32];

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
s8 Bone_InitTree(const f32 *pos, s8 group, s16 ang, s32 flags);
s32 func_00346C50(const f32 *a, const f32 *b);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 flGetHierarchySI(const f32 *pos, s8 group);
s8 count_distinct_signed_neighbor_indices(NavNode *n);

/* Nav_ReadNodes: route nodes, read nodes.
   Takes the nodes in f into nodes (and the n by n matrix after them into mat); returns how many
   there are.
   Both games. */
s32 Nav_ReadNodes(s32 *f, s32 unused, NavNode *nodes, s32 n, u8 *mat) {
    s32 cnt;
    s32 *off;
    u8 *base;
    u8 *m;
    u32 i;
    u32 j;
    s32 k;
    NavNodeDef *d;

    m = mat;
    off = f;
    cnt = *off++;
    if (cnt == 0) {
        return 0;
    }
    base = (u8 *)f;
    for (i = 0; i < cnt; i++, nodes++) {
        d = (NavNodeDef *)(base + *off++);
        if (d->used != 0) {
            nodes->used = 1;
            *(Vec3 *)nodes->pos = *(Vec3 *)d->pos;
            nodes->unk2 = d->unk24;
            for (j = 0, k = 0; j < 4; j++) {
#ifdef VERSION_F2
                if (d->links[j] >= 0 && (u32)d->links[j] < cnt) {
#else
                if (d->links[j] >= 0) {
#endif
                    nodes->links[k] = d->links[j];
                    k++;
                }
            }
            nodes->nlinks = k;
        }
    }
    memset(m, 0xFF, n * n);
    memcpy(m, base + *off, n * n);
    return cnt;
}

/* Nav_SetUp: route nodes, set up.
   Sets the room's nodes up from f.
   Both games. */
void Nav_SetUp(s32 *f, s32 x) {
    reset_runtime_route_point_records_and_count_candidate();
    gNavNodeCount = Nav_ReadNodes(f, x, gRoomNavNodes, 32, D_0070F140);
}

/* Nav_GetCount: route nodes, get count.
   How many route nodes there are.
   Both games. */
static s32 Nav_GetCount(void) {
    return gNavNodeCount;
}

/* Nav_GetNodes: route nodes, get nodes.
   The route nodes.
   Both games. */
static NavNode *Nav_GetNodes(void) {
    return gRoomNavNodes;
}

/* Nav_GetNextNode: route nodes, get next node.
   The next node on the way from node from to node to (0xFF: none).
   Both games. */
static s8 Nav_GetNextNode(s32 from, s32 to) {
    return *(s8 *)(from + (s32)&D_0070F140[to * 32]);
}

/* Node i's spot into out.
   Both games. */
void Nav_GetNodePos(f32 *out, s32 i) {
    NavNode *nodes = Nav_GetNodes();

    *(Vec3 *)out = *(Vec3 *)((NavNode *)((i << 6) + (s32)nodes))->pos;
}

/* How many different neighbours node n has.
   Both games. */
s8 count_distinct_signed_neighbor_indices(NavNode *n) {
    s8 cnt;
    s8 i;
    s8 j;
    s8 dup;

    cnt = 0;
    for (i = 0; i < (s8)n->nlinks; i++) {
        for (j = 0, dup = 0; j < i; j++) {
            if (n->links[i] == n->links[j]) {
                dup = 1;
                break;
            }
        }
        if (dup == 0) {
            cnt++;
        }
    }
    return cnt;
}

/* Nav_NearestNode: route nodes, nearest node.
   The node nearest pos.
   Both games. */
s8 Nav_NearestNode(const f32 *pos) {
    return Bone_InitTree(pos, -1, 0, 0);
}

/* The node nearest pos among those of one group.
   Both games. */
s8 flGetHierarchySI(const f32 *pos, s8 group) {
    return Bone_InitTree(pos, group, 0, 0);
}

/* The node nearest pos (in group, unless negative; the name Bone_InitTree is wrong, see bones.c). flags 2: one that can be seen from pos;
   flags 1: rather the nearest within 45 degrees of ang, if there is one.
   Both games. */
s8 Bone_InitTree(const f32 *pos, s8 group, s16 ang, s32 flags) {
    f32 d;
    s8 i;
    s8 best;
    s16 a;
    f32 bestd;
    f32 best2d;
    s8 best2;
    s32 cnt;
    s32 hit;
    NavNode *n;

    best = -1;
    best2 = -1;
    bestd = 10000;
    best2d = bestd;
    n = Nav_GetNodes();
    cnt = Nav_GetCount();
    for (i = 0; i < cnt; i++, n++) {
        if (n->used == 0) {
            continue;
        }
        if ((s8)n->nlinks <= 0) {
            continue;
        }
        if (group >= 0 && (u16)n->unk2 != group) {
            continue;
        }
        d = flvecCalcDistance(n->pos, pos);
        if (d < bestd) {
            if ((flags & 2) && Coll_IsBlockedOnGrid0(n->pos, pos, -1, 0, &hit) != 0) {
                continue;
            }
            best = i;
            bestd = d;
        }
        if ((flags & 1) && d < best2d) {
            a = (s16)func_00346C50(pos, n->pos) - ang;
            if (a > -0x2000 && a <= 0x1FFF) {
                best2d = d;
                best2 = i;
            }
        }
    }
    if (best2 > 0) {
        return best2;
    }
    best2 = best;
    return best2;
}

/* Nav_NeighbourToward: route nodes, neighbour toward.
   A neighbour of the node nearest pos to walk to (in group if not negative, within 45 degrees
   either side of ang if one is; at random, rather not back to node from unless a random 0-3 is
   under limit); its spot into out (or pos itself if no node is near).
   Both games. */
s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang) {
    s8 cnt2;
    s8 cand[4];
    s8 i;
    s8 r;
    s8 cand2[4];
    NavNode *n;
    s8 k;
    s16 a;
    NavNode *nodes;
    s8 cnt;

    cnt2 = 0;
    cnt = 0;
    k = flGetHierarchySI(pos, group);
    if (k >= 0) {
        nodes = Nav_GetNodes();
        n = &nodes[(s8)(s32)k];
        if (group >= 0) {
            memset(cand, 0xFF, 4);
            for (i = 0; i < (s8)n->nlinks; i++) {
                if ((u16)nodes[n->links[i]].unk2 == group) {
                    cand[cnt++] = n->links[i];
                }
            }
        } else {
            memset(cand, 0xFF, 4);
            cnt = n->nlinks;
            memcpy(cand, n->links, cnt);
        }
        for (i = 0; i < cnt; i++) {
            if (cand[i] >= 0) {
                a = (s16)func_00346C50(n->pos, nodes[cand[i]].pos) - ang;
                if (a > -0x4000 && a <= 0x3FFF) {
                    cand2[cnt2++] = cand[i];
                }
            }
        }
        if (from < 0) {
            if (cnt2 > 1) {
                r = cand2[(s8)((random_number(1) & 0xFFFF) % cnt2)];
            } else if (cnt2 == 1) {
                r = cand2[0];
            } else {
                r = cand[(s8)((random_number(1) & 0xFFFF) % cnt)];
            }
        } else if (count_distinct_signed_neighbor_indices(n) == 1) {
            r = n->links[0];
        } else {
            do {
                if (cnt == 1) {
                    r = cand[0];
                    break;
                }
                if (cnt > 1) {
                    if (cnt2 > 1) {
                        r = cand2[(s8)((random_number(1) & 0xFFFF) % cnt2)];
                    } else if (cnt2 == 1) {
                        r = cand2[0];
                        break;
                    } else {
                        r = cand[(s8)((random_number(1) & 0xFFFF) % cnt)];
                    }
                }
            } while (r == from && (s8)((random_number(1) & 0xFFFF) % 4) >= limit);
        }
        *(Vec3 *)out = *(Vec3 *)((NavNode *)((r << 6) + (s32)nodes))->pos;
    } else {
        *(Vec3 *)out = *(Vec3 *)pos;
        r = -1;
    }
    return r;
}

/* Nav_RandomNeighbour: route nodes, random neighbour.
   A neighbour of the node nearest pos to walk to, at random (rather not back to node from
   unless a random 0-3 is under limit); its spot into out (or pos itself if no node is near).
   Both games. */
s8 Nav_RandomNeighbour(f32 *out, const f32 *pos, s8 from, s32 limit) {
    s8 r;
    NavNode *n;
    NavNode *nodes;
    s8 k;

    k = Nav_NearestNode(pos);
    if (k >= 0) {
        nodes = Nav_GetNodes();
        n = &nodes[(s8)(s32)k];
        if (from < 0) {
            r = n->links[(s8)((random_number(1) & 0xFFFF) % (s8)n->nlinks)];
        } else if (count_distinct_signed_neighbor_indices(n) == 1) {
            r = n->links[0];
        } else {
            do {
                r = n->links[(s8)((random_number(1) & 0xFFFF) % (s8)n->nlinks)];
            } while (r == from && (s8)((random_number(1) & 0xFFFF) % 4) >= limit);
        }
        *(Vec3 *)out = *(Vec3 *)((NavNode *)((r << 6) + (s32)nodes))->pos;
    } else {
        *(Vec3 *)out = *(Vec3 *)pos;
        r = -1;
    }
    return r;
}

/* Nav_NextPoint: route nodes, next point.
   The next point on the way from b to a (through the room's nodes): the next node's spot, or a
   itself; the next node (-1 none).
   Both games. */
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b) {
    s8 from;
    NavNode *nodes = Nav_GetNodes();
    s8 to;
    u8 next;

    from = Nav_NearestNode(b);
    to = Nav_NearestNode(a);

    if (from < 0 || to < 0) {
        *(Vec3 *)out = *(Vec3 *)a;
        return -1;
    }
    if (from == to) {
        *(Vec3 *)out = *(Vec3 *)a;
        return to;
    }
    next = Nav_GetNextNode(from, to);
    if (next == 0xFF) {
        *(Vec3 *)out = *(Vec3 *)a;
        return -1;
    }
    *(Vec3 *)out = *(Vec3 *)((NavNode *)((next << 6) + (s32)nodes))->pos;
    return (s8)next;
}

/* As Nav_NextPoint for o (an object, its spot at +0x38): a itself if o can see it from the same
   node, and the node o is at if it can see the next one.
   Both games. */
s8 resolve_actor_route_goal(u8 *o, s32 unused, f32 *out, f32 *a, f32 *b) {
    f32 p[3];
    s32 hit;
    s8 from;
    s8 to;
    u8 next;
    NavNode *nodes = Nav_GetNodes();

    from = Nav_NearestNode(b);
    to = Nav_NearestNode(a);

    if (from < 0 || to < 0) {
        *(Vec3 *)out = *(Vec3 *)a;
        return -1;
    }
    if (from == to) {
        if (Coll_IsBlockedOnGrid0((f32 *)(o + 0x38), a, 0x20FFFF, 0, &hit) == 0) {
            *(Vec3 *)out = *(Vec3 *)a;
        } else {
            Nav_GetNodePos(out, to);
        }
        return to;
    }
    next = Nav_GetNextNode(from, to);
    Nav_GetNodePos(p, next);
    if (Coll_IsBlockedOnGrid0((f32 *)(o + 0x38), p, 0x20FFFF, 0, &hit) != 0) {
        next = from;
    }
    if (next == 0xFF) {
        *(Vec3 *)out = *(Vec3 *)a;
        return -1;
    }
    *(Vec3 *)out = *(Vec3 *)((NavNode *)((next << 6) + (s32)nodes))->pos;
    return (s8)next;
}

/* resolve_actor_route_goal without its unused argument.
   Both games. */
s8 resolve_actor_route_goal_with_trace(u8 *o, f32 *out, f32 *a, f32 *b) {
    f32 p[3];
    s32 hit;
    s8 from;
    s8 to;
    u8 next;
    NavNode *nodes = Nav_GetNodes();

    from = Nav_NearestNode(b);
    to = Nav_NearestNode(a);

    if (from < 0 || to < 0) {
        *(Vec3 *)out = *(Vec3 *)a;
        return -1;
    }
    if (from == to) {
        if (Coll_IsBlockedOnGrid0((f32 *)(o + 0x38), a, 0x20FFFF, 0, &hit) == 0) {
            *(Vec3 *)out = *(Vec3 *)a;
        } else {
            Nav_GetNodePos(out, to);
        }
        return to;
    }
    next = Nav_GetNextNode(from, to);
    Nav_GetNodePos(p, next);
    if (Coll_IsBlockedOnGrid0((f32 *)(o + 0x38), p, 0x20FFFF, 0, &hit) != 0) {
        next = from;
    }
    if (next == 0xFF) {
        *(Vec3 *)out = *(Vec3 *)a;
        return -1;
    }
    *(Vec3 *)out = *(Vec3 *)((NavNode *)((next << 6) + (s32)nodes))->pos;
    return (s8)next;
}
