// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > not sorted yet > collision_and_npc_movement.c */
/* Collision tests against the room, and how computer-run characters move. A catch-all file whose subjects are not
 * split yet.
 *
 * Collision: casting a segment through the first grid
 * (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate) or the second
 * (query_grid_b_first_list_with_triangle_segment_hit_candidate), asking whether a segment is blocked
 * (Coll_IsBlockedOnGrid0, Coll_IsLineBlocked), the cells a segment crosses (Coll_Grid0CellsOnSegment,
 * Coll_Grid1CellsOnSegment) and
 * sliding along the room's boxes (constrain_xz_movement_by_room_grid_footprint_and_bounded_slide_candidate). Zones:
 * Zone_Trigger, Zone_Contains, Zone_CheckFloorSwitches.
 *
 * Computer-run characters: update_command_actor_terminal_flags_then_secondary_or_FB7_dispatch_candidate runs one
 * each frame. Its way of moving is Npc_StepWay, which calls one function per way: 0 stand (Npc_WayStand),
 * 1 walk to a point (Npc_WayWalkTo), and ways 2 to 15 in other files. Also here: breathing (Char_Breathe), the
 * collision sphere (Char_MoveCollSphere),
 * the queue of character requests (register_hit_entry) and the frame a stride motion starts on
 * (Char_GetStrideFrame). */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "scene.h"
#include "ver.h"
#include "vu0.h"
#include "gamedecl.h"
#include "doormot.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"

extern DrawObjFull *D_0023BDAC;     /* 0x1F0-byte objects in use */
extern DrawObjFull *D_0023BDE8;     /* 0xC0-byte objects in use */

typedef struct {
    u32 unk0;           /* cell width */
    u32 unk4;           /* cell depth */
    u32 ny;             /* 0x08: cells along x */
    u32 nx;             /* 0x0C: cells along z */
    u32 unk10;          /* origin x */
    u32 unk14;          /* origin z */
    s32 **cells;        /* 0x18 */
    u8 *list;           /* 0x1C */
} CollGrid;

typedef struct {
    CollGrid g[2];
    s32 unk40[2];
} CollGrids;

/* A triangle: its kind (low byte), sub-kind and id, three vertices, the plane (normal, d). */
typedef struct {
    u32 info;
    f32 v[3][3];        /* 0x04 */
    f32 n[3];           /* 0x28 */
    f32 d;              /* 0x34 */
} CollTri;

typedef struct {
    f32 x, y, z;
} Vec3f;

/* The room objects' grid (gRoomGrid: cells of 50, from x, z) and the objects (0x3C each). */
typedef struct {
    f32 x;              /* 0x0 */
    f32 y;              /* 0x4 */
    f32 z;              /* 0x8 */
    s16 w;              /* 0xC: cells along x */
    s16 d;              /* 0xE: along z */
} ObjGrid;

typedef struct {
    u8 unk0[0x18];
    s8 x;               /* 0x18: its cell */
    s8 z;               /* 0x19 */
    u8 unk1A[5];
    s8 w;               /* 0x1F: its size in cells */
    s8 floor;           /* 0x20 */
    s8 d;               /* 0x21 */
    u8 unk22[0x3C - 0x22];
} GridObj;

/* A cell of the objects' grid. */
typedef struct {
    s8 x;
    u8 unk1[3];
    s8 z;
    u8 unk5[3];
} GridCell;

/* The probes of constrain_xz_movement_by_room_grid_footprint_and_bounded_slide_candidate round the next cell boundary: blocked (2 and up) or not. */
#define GRID_BLOCKED(c, q, floor) (RoomObj_ProbeGridFor(c, q, floor) >= 2)

/* The head every character and thing shares. */
typedef struct {
    s8 active;
    s8 visible;
    u8 type;            /* 0x2: 0 a player, 2 an enemy */
    u8 unk3[0x141 - 0x3];
    u8 unk141;          /* 0x141: (a state) */
    u8 unk142;
    u8 unk143;          /* 0x143: flags */
} HitHead;

extern CollGrids gCollGrids;
extern ObjGrid gRoomGrid;
extern GridObj gRoomObjects[];
s32 Coll_SegmentCrossTriangle(CollTri *t, const f32 *from, const f32 *to, f32 *hit, u8 *flag);
s32 filter_collision_record_by_type_masks(CollTri *t, u32 want, u32 skip, s32 open);
s32 Coll_FindNearestTriHit(s32 *cell, const f32 *from, const f32 *to, f32 *hit, s32 a, u8 *kind);

void PointToPoint(f32 *out, const f32 *a, const f32 *b);
s8 RoomObj_GetCell(GridCell *c, const f32 *p);
s8 RoomObj_ProbeGrid(GridCell *c, const f32 *p);
s8 RoomObj_ProbeGridFor(GridCell *c, const f32 *p, s8 floor);
void RoomObj_FindUnder(s8 *floor, const f32 *p);
s32 Coll_IsPointInTriangle(CollTri *t, const f32 *p);
s32 convert_collision_header_to_type_bit(u32 info);

/* The step that moves o to to in frames frames (none when it's further than 500: it is put
   there). */
typedef struct {
    f32 v[3];
} MoveVec;

/* Requests for this frame (32 at most): a character and what to do for it. */
typedef struct {
    s16 b;              /* 0x0 */
    s16 a;              /* 0x2 */
    DrawObjFull *o;     /* 0x4 */
} CharRequest;

/* The breathing curve: (value, time) keys, ended by a time of -1. */
typedef struct {
    f32 val;
    f32 t;
} BreathKey;

/* The model's animation and two of its bones (0x60, 0x68). */
typedef struct {
    void *anim;
    u8 *unk4;           /* 0x04: the root bone */
    u8 unk8[0x54 - 8];
    u8 *unk54;          /* 0x54: the head bone */
    u8 unk58[8];
    u8 *unk60;
    u8 unk64[4];
    u8 *unk68;
} ModelBones;

typedef struct {
    u8 unk0[8];
    f32 scale;          /* 0x08 */
    u8 unkC[8];
} NpcModelScale;        /* 0x14 */

/* Per weapon (0x44 bytes): what it allows, and how it sits in the hand. */
typedef struct {
    u32 flags;          /* 0x00: 1 aiming, 4 its run */
    u8 unk4;
    u8 hold;            /* 0x05: how it is held (0xC: two-handed, its own way in motion 0x80) */
    u8 unk6[0xA];
    f32 ofs[2][3];      /* 0x10: in the hand (own, shared motions) */
    u16 rot[2][4];      /* 0x28: its turn in the hand (0x10000 a turn) */
    u8 unk38[0xC];
} WeaponInfo;

/* The motion layers as Char_StepWalkLayer sees them (cf. objmot_f2.c ObjLayer at 0x1E4). */
typedef struct {
    u8 unk0[0x1E4];
    f32 frame0;         /* 0x1E4: the first layer's frame */
    f32 len0;           /* 0x1E8: the first layer's length */
    u8 unk1EC[0x1F1 - 0x1EC];
    s8 flags0;          /* 0x1F1 */
    u8 unk1F2[0x364 - 0x1F2];
    f32 frame;          /* 0x364: the extra layer's frame */
    f32 len;            /* 0x368: its length */
    u8 unk36C[0x4FC - 0x36C];
    f32 root[3];        /* 0x4FC */
} MotLayers;

/* The task that hides the item being taken in hand (Char_StepTakeInHand) for timer frames. */
typedef struct {
    s8 active;          /* 0x00 */
    u8 unk1[7];
    u8 state;           /* 0x08: 0xFF ends it */
    u8 unk9[3];
    s16 timer;          /* 0x0C */
    u8 unkE[0x28 - 0xE];
    DrawObjFull *owner; /* 0x28 */
} HandTask;
extern s8 D_0048BF88[];
extern u8 D_00470090[0x6D40];
extern CharRequest D_00386650[32];
extern BreathKey D_006D75A0[];  /* the own models' */
extern BreathKey D_006D75D0[];  /* the shared models' */
extern NpcModelScale gNpcModelTable[];  /* per NPC model (from 1) */
extern f32 D_00239E8C;
extern f32 D_00239E90;
extern WeaponInfo gWeapons[];

void register_hit_entry(DrawObjFull *o, s32 a, s32 b);
void Char_SaveStart(DrawObjFull *o);
s32 Polygon_ContainsPointInt();
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(Zone *z);
s32 Polygon_IsPointInsideOrNear(s32 (*pts)[2], const s32 *p, s32 n, f32 r);
s32 admit_collision_proxy_by_actor_class_policy_and_local_identity_candidate(Zone *z, DrawObjFull *o);
s32 RoomObj_IsAtPushSide(Character *o, u8 item);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
void Char_MoveCollSphere(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void update_command_actor_terminal_flags_then_secondary_or_FB7_dispatch_candidate(DrawObjFull *o);
void Char_TakePendingHit(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_RunSecondaryAction(DrawObjFull *o);
void Npc_StepWay(DrawObjFull *o);
void Npc_WayStand(DrawObjFull *o);
void Npc_WayWalkTo(DrawObjFull *o);
void tick_FB7_two_point_approach_using_substate_six_candidate(DrawObjFull *o);
void tick_FB7_three_explicit_yaw_alignment_and_control_request_completion_candidate(DrawObjFull *o);
void tick_FB7_four_substate_F_approach_until_full_distance_below_fifty_candidate(DrawObjFull *o);
void tick_FB7_five_substate_10_approach_until_full_distance_below_fifty_candidate(DrawObjFull *o);
void tick_FB7_six_interaction_request_and_substate_completion_candidate(DrawObjFull *o);
void tick_FB7_seven_reverse_point_approach_then_face_away_candidate(DrawObjFull *o);
void tick_FB7_eight_action_one_48_or_49_with_command_halfword_candidate(DrawObjFull *o);
void tick_FB7_nine_enter_action_two_and_acknowledge_dispatch_phase_candidate(DrawObjFull *o);
void tick_FB7_ten_action_two_refresh_then_wait_for_substate_one_candidate(DrawObjFull *o);
void tick_FB7_eleven_action_two_substate_seven_until_return_to_action_one_candidate(DrawObjFull *o);
void tick_FB7_twelve_or_fourteen_repeated_target_action_two_sequence_candidate(DrawObjFull *o);
void tick_FB7_thirteen_align_explicit_command_yaw_and_clear_acknowledgement_candidate(DrawObjFull *o);
void tick_FB7_fifteen_classify_command_yaw_then_point_steer_substate_six_candidate(DrawObjFull *o);
u8 Char_GetStepToward(DrawObjFull *o, f32 *to, s16 tol);
f32 Char_GetFloorDistance(DrawObjFull *o, f32 *to);
void Char_TurnToward(DrawObjFull *o, s32 a);
void Char_RunKindStep(DrawObjFull *o);
s16 func_346C50(f32 *from, f32 *to);
f32 Char_MapFrameToMotion(DrawObjFull *o, u16 id, s32 c);
f32 Char_GetStrideFrame(DrawObjFull *o, u16 motion);
void Player_StepHeldStill(DrawObjFull *o);
#ifdef NON_MATCHING /* first draft; 73 instructions differ (original: 204) */

/* Per character: the frame ranges of one motion and where they carry over to in another. */
typedef struct {
    s16 *ranges; /* (from, to) frame pairs: a range in the old motion, then its new frames */
    s32 n;
} PhaseMap;

extern PhaseMap *D_006EFA60[4][4]; /* fine and caution, by walking/running motion pair */

extern PhaseMap *D_00719F00[4][4]; /* danger */

f32 Char_GetMotionEndFrame(DrawObjFull *o, u16 id, s32 c);
#endif
void Eff_SpawnAtItemSlotOffset(ItemObj *o, s32 a, s32 b);
s32 Coll_Grid0CellsOnSegment(const f32 *from, const f32 *to, s32 **out);
s32 Coll_CellTriangleBlocksSegment(CollTri **list, const f32 *from, const f32 *to, u32 kind, u32 a, s32 *which);

/* Draws each active, visible entry of the second list of actors.
   Both games. */
void Actor_DrawSecondaryList(void) {
    DrawObjFull *o;

    for (o = D_0023BDE8; o != NULL; o = o->next) {
        if ((o->active & o->visible) && o->draw != NULL) {
            o->draw(o);
        }
    }
}

/* Sets a reaction flag on a hit actor with the chance (in 100) that the hit's data gives.
   Both games. */
void Hit_RollReactionFlag(HitHead *o, void *hit) {
    s32 rate = FIELD(FIELD(hit, void *, 0x14), u8, 0x1A);

    if (random_number(1) % 100 < rate) {
        o->unk143 |= 4;
    }
}

/* Changes reaction 3 of an enemy or an actor of type 3 into reaction 9.
   Both games. */
void Hit_ChangeReaction3To9(HitHead *o) {
    switch (o->type) {
    case 2:
    case 3:
        break;
    default:
        return;
    }
    switch (o->unk141) {
    case 3:
        o->unk141 = 9;
        break;
    }
}

/* Counts the triangles of one cell (of the wanted kinds) that the segment from-to crosses, and gives the nearest
   hit with its normal and kind (0xFF for none).
   Both games. */
s32 Coll_NearestTriangleHitInCell(CollTri **list, const f32 *from, f32 *to, f32 *hit, f32 *normal, u32 mask, s32 b, s32 *kind) {
    f32 p[3];
    u8 flag;
    s32 i = 0;
    s32 n = 0;
    CollTri *t;
    f32 best = 0.0f;
    f32 d;

    *kind = 0xFF;
    for (; (t = list[i]) != (CollTri *)-1; i++) {
        if (!filter_collision_record_by_type_masks(t, mask, b, 0)) {
            continue;
        }
        flag = 0;
        if (!Coll_SegmentCrossTriangle(t, from, to, p, &flag)) {
            continue;
        }
        if (n) {
            d = flvecCalcDistance(from, p);
            if (!(best <= d)) {
                best = d;
                normal[0] = t->n[0];
                normal[1] = t->n[1];
                normal[2] = t->n[2];
                hit[0] = p[0];
                hit[1] = p[1];
                hit[2] = p[2];
                *kind = convert_collision_header_to_type_bit(t->info);
            }
        } else {
            normal[0] = t->n[0];
            normal[1] = t->n[1];
            normal[2] = t->n[2];
            hit[0] = p[0];
            hit[1] = p[1];
            hit[2] = p[2];
            best = flvecCalcDistance(from, hit);
            *kind = convert_collision_header_to_type_bit(t->info);
        }
        n++;
    }
    return n;
}

#pragma push

#pragma optimization_level 4

/* Coll_SegmentCrossTriangle: collision, segment cross triangle.
   Whether the segment from-to crosses the triangle; hit gets the crossing (nudged past it). Only
   triangles facing the segment count, unless *flag is set (then set again).
   Both games. */
s32 Coll_SegmentCrossTriangle(CollTri *t, const f32 *from, const f32 *to, f32 *hit, u8 *flag) {
    u8 back = 0;
    s32 res = 0;
    f32 e[4];
    f32 a[4];
    f32 b[4];
    f32 v[4];
    f32 n[4];
    f32 k;
    f32 den;

    v[0] = t->v[0][0] - from[0];
    v[1] = t->v[0][1] - from[1];
    v[2] = t->v[0][2] - from[2];
    n[0] = t->n[0];
    n[1] = t->n[1];
    n[2] = t->n[2];
    k = flvecInnerProduct(v, n);
    if (*flag == 0) {
        if (k > 0.0f) {
            return 0;
        }
    } else {
        back = 1;
    }
    e[0] = to[0] - from[0];
    e[1] = to[1] - from[1];
    e[2] = to[2] - from[2];
    k = flvecInnerProduct(e, n);
    if (*flag == 0) {
        if (k > 0.0f) {
            return 0;
        }
    } else {
        back = 1;
    }
    e[1] = to[1] - from[1];
    k = -(t->d + (t->n[0] * from[0] + t->n[1] * from[1] + t->n[2] * from[2]));
    den = t->n[0] * e[0] + t->n[1] * e[1] + t->n[2] * e[2];
    if (den) {
        k = k / den;
    }
    hit[0] = from[0] + e[0] * k;
    hit[1] = from[1] + e[1] * k;
    hit[2] = from[2] + e[2] * k;
    a[0] = from[0] - hit[0];
    a[1] = from[1] - hit[1];
    a[2] = from[2] - hit[2];
    b[0] = to[0] - hit[0];
    b[1] = to[1] - hit[1];
    b[2] = to[2] - hit[2];
    flvecNormalize(a);
    flvecNormalize(b);
    if (flvecInnerProduct(b, a) < 0.0f && Coll_IsPointInTriangle(t, hit)) {
        res++;
        Vec3_AddScaledDirection(D_00239CA8, a, hit, hit);
    }
    *flag = back;
    return res;
}

#pragma pop

/* Finds the nearest hit along from-to on the first collision grid and the room objects' triangles (of the wanted
   kinds); returns 1 when there is one, with the hit, its normal and kind.
   Both games. */
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind) {
    s32 *cells[256];
    Vec3 end;
    Vec3 tmp;
    s32 k;
    s32 n;
    s32 r = 0;
    s32 i;

    end = *(Vec3 *)to;
    *kind = 0;
    n = Coll_Grid0CellsOnSegment(from, &end.x, cells);
    cells[n] = D_0070E6D0;
    for (i = 0; i < n + 1; i++) {
        if (Coll_NearestTriangleHitInCell((CollTri **)cells[i], from, &end.x, &tmp.x, normal, mask, b, &k)) {
            r = 1;
            *(Vec3 *)hit = tmp;
            end = tmp;
            *kind = k;
        }
    }
    return r;
}

/* Coll_Grid0CellsOnSegment: collision, grid 0 cells on segment.
   Lists the cells of the first collision grid that the segment from-to crosses, in order and without repeats,
   stepping 0.4 of a cell; the list ends with 0.
   Both games. */
s32 Coll_Grid0CellsOnSegment(const f32 *from, const f32 *to, s32 **out) {
    f32 step;
    s32 cx;
    f32 v[3];
    s32 n = 0;
    f32 x;
    f32 z;
    f32 p[3];
    s32 cz;
    f32 s;
    f32 len;
    s32 *cell;

    *out = 0;
    v[0] = (u32)gCollGrids.g[0].unk0;
    v[2] = (u32)gCollGrids.g[0].unk4;
    v[1] = 0.0f;
    step = flvecCalcLength(v) / 2.5f;
    x = from[0];
    z = from[2];
    v[0] = to[0] - x;
    v[2] = to[2] - from[2];
    len = flvecCalcLength(v);
    flvecNormalize(v);
    s = 0.0f;
    for (;;) {
        Vec3_Scale(p, v, s);
        cx = (u32)((s32)(x + p[0]) - gCollGrids.g[0].unk10) / (u32)gCollGrids.g[0].unk0;
        cz = (u32)((s32)(z + p[2]) - gCollGrids.g[0].unk14) / (u32)gCollGrids.g[0].unk4;
        if (cx < 0 || cz < 0 || cx >= gCollGrids.g[0].ny || cz >= gCollGrids.g[0].nx) {
            break;
        }
        cell = gCollGrids.g[0].cells[cz + cx * gCollGrids.g[0].nx];
        if (*out != cell) {
            *out = cell;
            n++;
            out++;
            *out = 0;
        }
        if (s == len) {
            break;
        }
        s += step;
        if (!(s <= len)) {
            s = len;
        }
    }
    return n;
}

/* Coll_IsBlockedOnGrid0: collision, is blocked on grid 0.
   Tells whether anything on the first collision grid, or among the room objects' triangles, blocks the segment
   from-to.
   Both games. */
s8 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 kind, s32 a, s32 *which) {
    s32 *cells[256];
    s32 n;
    s32 i;

    n = Coll_Grid0CellsOnSegment(from, to, cells);
    cells[n] = D_0070E6D0;
    for (i = 0; i < n + 1; i++) {
        if (Coll_CellTriangleBlocksSegment((CollTri **)cells[i], from, to, kind, a, which)) {
            return 1;
        }
    }
    return 0;
}

/* Coll_CellTriangleBlocksSegment: collision, cell triangle blocks segment.
   Tells whether a triangle of a cell's list (of the wanted kinds) blocks the segment from-to; gives the blocker's
   kind (0xFF for none).
   Both games. */
s32 Coll_CellTriangleBlocksSegment(CollTri **list, const f32 *from, const f32 *to, u32 kind, u32 a, s32 *which) {
    f32 hit[3];
    u8 flag;
    s32 i;
    CollTri *t;

    *which = 0xFF;
    for (i = 0; (t = list[i]) != (CollTri *)-1; i++) {
        if (filter_collision_record_by_type_masks(t, kind, a, 0)) {
            flag = 0;
            if (Coll_SegmentCrossTriangle(t, from, to, hit, &flag)) {
                *which = convert_collision_header_to_type_bit(t->info);
                return 1;
            }
        }
    }
    return 0;
}

/* Coll_GetPairKind: collision, get pair kind.
   What kind of pair a and b are: 0 player on enemy, 1 enemy on player, 2 two players, 3 two
   enemies; 0x63 anything else.
   Both games. */
s32 Coll_GetPairKind(HitHead *a, HitHead *b) {
    if (a == NULL) {
        return 0x63;
    }
    if (a->type == 0 && b->type == 2) {
        return 0;
    }
    if (a->type == 2 && b->type == 0) {
        return 1;
    }
    if (a->type == 0 && b->type == 0) {
        return 2;
    }
    if (a->type == 2 && b->type == 2) {
        return 3;
    }
    return 0x63;
}

/* Moves a point from one place toward another against the room's boxes (doors, crates): the result stops at the
   boxes' sides (radius 49.5) or, where floors lie above 50, slides along them cell by cell (radius 20). A draft:
   815 of the original's 994 instructions differ.
   File 1 only. */
#ifdef NON_MATCHING /* not matching: 815 instructions differ (original: 994) */
void constrain_xz_movement_by_room_grid_footprint_and_bounded_slide_candidate(f32 *to, f32 *from, f32 *out) {
    f32 lim[4];
    Vec3f d0;
    f32 e[3];
    f32 q[3];
    f32 p[3];
    f32 dir[3];
    GridCell cell;
    s8 floor;
    s8 lift;
    s8 tries;
    s8 i;
    s8 side;
    s8 k;
    GridObj *o;
    f32 r;
    f32 best;
    f32 dd;
    f32 sx;
    f32 sz;
    f32 bx;
    f32 bz;
    f32 tx;
    f32 tz;
    f32 dz0;
    s32 n;
    s32 zfirst;
    s32 hit;

    tries = 0;
    lift = 0;
    r = 49.5f;
    floor = -1;
    if (gRoomObjectsPlaced == 0) {
        *(Vec3f *)out = *(Vec3f *)to;
        return;
    }
    if (D_0023BF48 != 0 && !(from[1] - gRoomGrid.y <= 50.0f) && RoomObj_GetCell(&cell, from) == 1) {
        lift = 1;
        r = 20.0f;
    }
    PointToPoint(dir, to, from);
    dir[1] = 0.0f;
    if (flvecCalcLength(dir) == 0.0f) {
        *(Vec3f *)out = *(Vec3f *)to;
        return;
    }
    flvecNormalize(dir);
    e[0] = from[0] + dir[0] * r;
    e[1] = from[1];
    e[2] = from[2] + dir[2] * r;
    if (RoomObj_ProbeGrid(&cell, e) >= 2) {
        best = 10000;
        *(Vec3f *)out = *(Vec3f *)to;
        side = -1;
        k = RoomObj_AtCell(cell.x, cell.z);
        if (k < 0) {
            return;
        }
        o = &gRoomObjects[k];
        lim[0] = gRoomGrid.z + 50.0f * o->z - (1.0f + r);
        lim[1] = (1.0f + r) + (gRoomGrid.z + 50.0f * (o->z + o->d));
        lim[2] = gRoomGrid.x + 50.0f * o->x - (1.0f + r);
        lim[3] = (1.0f + r) + (gRoomGrid.x + 50.0f * (o->x + o->w));
        for (i = 0; i < 4; i++) {
            if (i < 2) {
                dd = flAbs(lim[i] - from[2]);
            } else {
                dd = flAbs(lim[i] - from[0]);
            }
            if (!(best <= dd)) {
                best = dd;
                side = i;
            }
        }
        if (side >= 0 && side < 2) {
            out[2] = lim[side];
        } else if (side >= 2 && side < 4) {
            out[0] = lim[side];
        }
        return;
    }
    if (lift == 0) {
        *(Vec3f *)out = *(Vec3f *)to;
        return;
    }
    if (to[0] + r < gRoomGrid.x || !(to[0] - r < gRoomGrid.x + 50.0f * gRoomGrid.w) || to[2] + r < gRoomGrid.z ||
        !(to[2] - r < gRoomGrid.z + 50.0f * gRoomGrid.d)) {
        if (lift != 0 && RoomObj_ProbeGrid(&cell, to) == 3) {
            *(Vec3f *)out = *(Vec3f *)from;
        } else {
            *(Vec3f *)out = *(Vec3f *)to;
        }
        return;
    }
    *(Vec3f *)p = *(Vec3f *)from;
    d0 = *(Vec3f *)dir;
    sx = 0.0f;
    sz = 0.0f;
    if (!(dir[0] <= 0.0f)) {
        sx = r;
    }
    if (dir[0] < 0.0f) {
        sx = -r;
    }
    if (!(dir[2] <= 0.0f)) {
        sz = r;
    }
    if (dir[2] < 0.0f) {
        sz = -r;
    }
    q[2] = 0.0f;
    q[0] = 0.0f;
    e[2] = 0.0f;
    e[0] = 0.0f;
    e[1] = q[1] = from[1];
    RoomObj_FindUnder(&floor, from);
    dz0 = d0.z;
    do {
        bz = 0.0f;
        tz = 1000.0f;
        bx = 0.0f;
        tx = 1000.0f;
        if (!(dir[0] <= 0.0f)) {
            n = (s32)((p[0] + r - gRoomGrid.x) / 50.0f) + 1;
            if (p[0] + r < gRoomGrid.x) {
                n--;
            }
            bx = gRoomGrid.x + 50.0f * n;
            tx = (bx - (p[0] + r)) / dir[0];
        } else if (dir[0] < 0.0f) {
            n = (s32)((p[0] - r - gRoomGrid.x) / 50.0f);
            if (p[0] - r < gRoomGrid.x) {
                n--;
            }
            bx = gRoomGrid.x + 50.0f * n;
            tx = (bx - (p[0] - r)) / dir[0];
        }
        if (!(dir[2] <= 0.0f)) {
            n = (s32)((p[2] + r - gRoomGrid.z) / 50.0f) + 1;
            if (p[2] + r < gRoomGrid.z) {
                n--;
            }
            bz = gRoomGrid.z + 50.0f * n;
            tz = (bz - (p[2] + r)) / dir[2];
        } else if (dir[2] < 0.0f) {
            n = (s32)((p[2] - r - gRoomGrid.z) / 50.0f);
            if (p[2] - r < gRoomGrid.z) {
                n--;
            }
            bz = gRoomGrid.z + 50.0f * n;
            tz = (bz - (p[2] - r)) / dir[2];
        }
        if (!(tx < 0.0f) && !(tz < 0.0f)) {
            zfirst = 1;
            if (tx < tz) {
                zfirst = 0;
            }
        } else if (tx < 0.0f) {
            tx = 1000.0f;
            zfirst = 1;
        } else if (tz < 0.0f) {
            zfirst = 0;
            tz = 1000.0f;
        }
        if (tx == 1000.0f && tz == 1000.0f) {
            break;
        }
        if (!(zfirst & 1)) {
            /* the next x boundary first */
            e[0] = bx - sx;
            e[2] = p[2] + dir[2] * ((e[0] - p[0]) / dir[0]);
            if ((!(dir[0] <= 0.0f) && !(e[0] < to[0])) || (dir[0] < 0.0f && e[0] <= to[0])) {
                *(Vec3f *)out = *(Vec3f *)to;
                return;
            }
            q[0] = bx + d0.x;
            q[2] = sz + (e[2] + dz0);
            hit = GRID_BLOCKED(&cell, q, floor);
            if (!hit) {
                q[2] = e[2] + dz0;
                hit = GRID_BLOCKED(&cell, q, floor);
            }
            if (!hit) {
                q[2] = e[2] + dz0 - sz;
                hit = GRID_BLOCKED(&cell, q, floor);
            }
            if (!hit) {
                q[2] = sz + (e[2] + dz0);
                q[0] -= sx;
                hit = GRID_BLOCKED(&cell, q, floor);
            }
            if (!hit) {
                q[0] -= sx;
                hit = GRID_BLOCKED(&cell, q, floor);
            }
            if (hit) {
                p[0] = e[0] - d0.x;
                q[0] = bx - d0.x;
                q[2] = to[2] + sz;
                hit = GRID_BLOCKED(&cell, q, floor);
                if (!hit) {
                    q[0] -= sx;
                    hit = GRID_BLOCKED(&cell, q, floor);
                }
                if (!hit) {
                    q[0] -= sx;
                    hit = GRID_BLOCKED(&cell, q, floor);
                }
                if (!hit) {
                    p[2] = to[2];
                } else if ((!(dir[2] <= 0.0f) && bz < to[2]) || (dir[2] < 0.0f && !(bz <= to[2]))) {
                    p[2] = bz;
                } else {
                    p[2] = e[2];
                }
                break;
            }
        } else {
            /* the next z boundary first */
            e[2] = bz - sz;
            e[0] = p[0] + dir[0] * ((e[2] - p[2]) / dir[2]);
            if ((!(dir[2] <= 0.0f) && !(e[2] < to[2])) || (dir[2] < 0.0f && e[2] <= to[2])) {
                *(Vec3f *)out = *(Vec3f *)to;
                return;
            }
            q[2] = bz + dz0;
            q[0] = sx + (e[0] + d0.x);
            hit = GRID_BLOCKED(&cell, q, floor);
            if (!hit) {
                q[0] = e[0] + d0.x;
                hit = GRID_BLOCKED(&cell, q, floor);
            }
            if (!hit) {
                q[0] = e[0] + d0.x - sx;
                hit = GRID_BLOCKED(&cell, q, floor);
            }
            if (!hit) {
                q[0] = sx + (e[0] + d0.x);
                q[2] -= sz;
                hit = GRID_BLOCKED(&cell, q, floor);
            }
            if (!hit) {
                q[2] -= sz;
                hit = GRID_BLOCKED(&cell, q, floor);
            }
            if (hit) {
                p[2] = e[2] - dz0;
                q[2] = bz - dz0;
                q[0] = to[0] + sx;
                hit = GRID_BLOCKED(&cell, q, floor);
                if (!hit) {
                    q[2] -= sz;
                    hit = GRID_BLOCKED(&cell, q, floor);
                }
                if (!hit) {
                    q[2] -= sz;
                    hit = GRID_BLOCKED(&cell, q, floor);
                }
                if (!hit) {
                    p[0] = to[0];
                } else if ((!(dir[0] <= 0.0f) && bx < to[0]) || (dir[0] < 0.0f && !(bx <= to[0]))) {
                    p[0] = bx;
                } else {
                    p[0] = e[0];
                }
                break;
            }
        }
        /* nothing in the way: to, unless that goes back past from */
        *(Vec3f *)p = *(Vec3f *)to;
        if ((!(dir[0] <= 0.0f) && p[0] <= from[0]) || (dir[0] < 0.0f && !(p[0] < from[0]))) {
            *(Vec3f *)p = *(Vec3f *)from;
            break;
        }
        if ((!(dir[2] <= 0.0f) && p[2] <= from[2]) || (dir[2] < 0.0f && !(p[2] < from[2]))) {
            *(Vec3f *)p = *(Vec3f *)from;
            break;
        }
    } while (++tries < 4);
    *(Vec3f *)out = *(Vec3f *)p;
}
#endif

/* Coll_Grid1CellsOnSegment: collision, grid 1 cells on segment.
   The cells of grid 1 the segment from-to crosses (in x/z), in order, without repeats; out ends
   with 0.
   Both games. */
s32 Coll_Grid1CellsOnSegment(const f32 *from, const f32 *to, s32 **out) {
    f32 step;
    s32 cx;
    f32 v[3];
    s32 n = 0;
    f32 x;
    f32 z;
    f32 p[3];
    s32 cz;
    f32 s;
    f32 len;
    s32 *cell;

    *out = 0;
    v[0] = (u32)gCollGrids.g[1].unk0;
    v[2] = (u32)gCollGrids.g[1].unk4;
    v[1] = 0.0f;
    step = flvecCalcLength(v) / 2.0f;
    x = from[0];
    z = from[2];
    v[0] = to[0] - x;
    v[2] = to[2] - from[2];
    len = flvecCalcLength(v);
    flvecNormalize(v);
    s = 0.0f;
    for (;;) {
        Vec3_Scale(p, v, s);
        cx = (u32)((s32)(x + p[0]) - gCollGrids.g[1].unk10) / (u32)gCollGrids.g[1].unk0;
        cz = (u32)((s32)(z + p[2]) - gCollGrids.g[1].unk14) / (u32)gCollGrids.g[1].unk4;
        if (cx < 0 || cz < 0 || cx >= gCollGrids.g[1].ny || cz >= gCollGrids.g[1].nx) {
            break;
        }
        cell = gCollGrids.g[1].cells[cz + cx * gCollGrids.g[1].nx];
        if (*out != cell) {
            *out = cell;
            n++;
            out++;
            *out = 0;
        }
        if (s == len) {
            break;
        }
        s += step;
        if (!(s <= len)) {
            s = len;
        }
    }
    return n;
}

/* Coll_AnyTriangleBlocksSegment: collision, any triangle blocks segment.
   Tells whether any triangle of a cell's list blocks the segment from-to; kind 0xFF means any kind and skip is a
   kind to ignore.
   Both games. */
s32 Coll_AnyTriangleBlocksSegment(CollTri **list, const f32 *from, const f32 *to, s32 kind, s32 skip) {
    f32 hit[3];
    u8 flag;
    s32 i;
    CollTri *t;

    for (i = 0; (t = list[i]) != (CollTri *)-1; i++) {
        flag = 1;
        if (skip != *(u8 *)&t->info && (kind == 0xFF || kind == *(u8 *)&t->info)) {
            if (Coll_SegmentCrossTriangle(t, from, to, hit, &flag)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Casts the segment from-to through the second collision grid and stops at the first cell that has a hit; returns
   how many cells hit.
   Both games. */
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(const f32 *from, const f32 *to, f32 *hit, s32 a, s32 unused4, s32 unused5, u8 *kind) {
    /* match: the loop is written with gotos because that form compiles to the original. */
    s32 *cells[256];
    s32 hits;
    s32 n;
    s32 i;

    hits = 0;
    n = Coll_Grid1CellsOnSegment(from, to, cells);
    i = 0;
    goto test;
loop:
    if (Coll_FindNearestTriHit(cells[i], from, to, hit, a, kind)) {
        i = n;
        hits++;
    }
    i++;
test:
    if (i < n) {
        goto loop;
    }
    return hits;
}

/* Coll_IsLineBlocked: collision, is line blocked.
   Whether anything of kind (0xFF: any) other than skip blocks the line from-to.
   Both games. */
s32 Coll_IsLineBlocked(const f32 *from, const f32 *to, s32 kind, s32 skip) {
    s32 *cells[256];
    s32 n;
    s32 i;

    n = Coll_Grid1CellsOnSegment(from, to, cells);
    for (i = 0; i < n; i++) {
        if (Coll_AnyTriangleBlocksSegment((CollTri **)cells[i], from, to, kind, skip)) {
            return 1;
        }
    }
    return 0;
}

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);

/* Which side of zone's box (its corners' x and z extent) a character at pos facing yaw reaches first: 2 or 8 for the
   high or low x side, 1 or 4 for the high or low z side. out gets pos with that side's coordinate moved 50 inside it.
   A side the facing does not reach counts as 1000 away.
   Both games. */
u8 choose_forward_xz_rectangle_exit_side_and_inset_target_candidate(f32 *pos, s32 yaw, Zone *zone, f32 *out) {
    f32 minX;
    f32 maxX;
    f32 minZ;
    f32 maxZ;
    f32 v;
    f32 m[16];
    f32 dir[3];
    f32 ahead[3];
    u8 sideX;
    u8 sideZ;
    f32 x;
    f32 z;
    f32 dx;
    f32 dz;
    f32 tx;
    f32 tz;
    f32 ax;
    f32 az;
    s32 i;

    *(Vec3 *)out = *(Vec3 *)pos;
    minX = maxX = zone->corner[0][0];
    minZ = maxZ = zone->corner[0][1];
    for (i = 1; i < 4; i++) {
        if (minX > zone->corner[i][0]) {
            minX = zone->corner[i][0];
        }
        if (maxX < zone->corner[i][0]) {
            maxX = zone->corner[i][0];
        }
        if (minZ > zone->corner[i][1]) {
            minZ = zone->corner[i][1];
        }
        if (maxZ < zone->corner[i][1]) {
            maxZ = zone->corner[i][1];
        }
    }
    ahead[0] = 0.0f;
    ahead[1] = 0.0f;
    ahead[2] = 1.0f;
    func_00340310(0, yaw, 0, (Mat44 *)m);
    flvecApplyMat33(dir, ahead, m);
    dx = 0.0f;
    dz = 0.0f;
    ax = dir[0];
    if (ax > 0.0f) {
        sideX = 2;
        dx = maxX - pos[0];
        x = maxX - 50.0f;
    }
    if (ax < 0.0f) {
        sideX = 8;
        dx = minX - pos[0];
        x = 50.0f + minX;
    }
    az = dir[2];
    if (az > 0.0f) {
        sideZ = 1;
        dz = maxZ - pos[2];
        z = maxZ - 50.0f;
    }
    if (az < 0.0f) {
        sideZ = 4;
        dz = minZ - pos[2];
        z = 50.0f + minZ;
    }
    tx = 1000.0f;
    tz = tx;
    if (az) {
        tz = dz / az;
    }
    if (ax) {
        tx = dx / ax;
    }
    if (tz > tx) {
        out[0] = x;
        return sideX;
    }
    out[2] = z;
    return sideZ;
}

void Vec3_Scale(f32 *out, const f32 *v, f32 s);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
#ifdef VERSION_F2
/* File 2's game segment links the submain routine under its name */
#define func_00341050 Segment_IsNearPoint
#endif
s32 func_00341050(f32 r, const f32 *a, const f32 *b, const f32 *p, f32 *out);

/* Like Coll_NearestTriangleHitInCell for a sphere of the given radius moving from-to: a triangle of the wanted
   kinds counts when the segment crosses it, when the segment to radius behind it (along its normal) does, or when
   one of its edges comes within radius of to. Gives the nearest hit, its normal and kind (0xFF for none), and
   returns how many triangles counted.
   Both games. */
s32 Coll_NearestTriangleHitWithRadius(f32 radius, CollTri **list, const f32 *from, f32 *to, f32 *hit, f32 *normal, u32 mask, u32 b, s32 *kind) {
    f32 p[3];
    f32 q[3];
    u8 flag;
    s32 same;
    s32 j;
    s32 found;
    s32 i;
    s32 n = 0;
    CollTri *t;
    f32 (*v)[3];
    f32 best = 0.0f;
    f32 back;
    f32 d;

    *kind = 0xFF;
    same = 0;
    if (from[0] == to[0] && from[1] == to[1] && from[2] == to[2]) {
        same = 1;
    }
    back = -1.0f * radius;
    for (i = 0; (t = list[i]) != (CollTri *)-1; i++) {
        found = 0;
        if (!filter_collision_record_by_type_masks(t, mask, b, 0)) {
            continue;
        }
        if (!same) {
            flag = 0;
            if (Coll_SegmentCrossTriangle(t, from, to, p, &flag)) {
                found = 1;
            }
        }
        if (!found) {
            Vec3_Scale(q, t->n, back);
            func_003404F0(q, q, to);
            flag = 0;
            if (Coll_SegmentCrossTriangle(t, from, q, p, &flag)) {
                found = 1;
            }
        }
        if (!found) {
            v = t->v;
            for (j = 0; j < 3; j++) {
                if (func_00341050(radius, v[j], v[(j + 1) % 3], to, p) == 1) {
                    found = 1;
                    break;
                }
            }
        }
        if (!found) {
            continue;
        }
        if (n) {
            d = flvecCalcDistance(from, p);
            if (!(best <= d)) {
                best = d;
                normal[0] = t->n[0];
                normal[1] = t->n[1];
                normal[2] = t->n[2];
                hit[0] = p[0];
                hit[1] = p[1];
                hit[2] = p[2];
                *kind = convert_collision_header_to_type_bit(t->info);
            }
        } else {
            normal[0] = t->n[0];
            normal[1] = t->n[1];
            normal[2] = t->n[2];
            hit[0] = p[0];
            hit[1] = p[1];
            hit[2] = p[2];
            best = flvecCalcDistance(from, hit);
            *kind = convert_collision_header_to_type_bit(t->info);
        }
        n++;
    }
    return n;
}

#ifdef NON_MATCHING   /* 8 of 271 words differ: the original computes &p.z before half and moves `to` into its
                         argument before r in the last call (instruction order only) */
s32 Coll_CellQuarter(const f32 *p);
s32 Coll_IsOverGrid0(const f32 *p);
s32 *Coll_GetGrid0Triangles(const f32 *p);
extern f32 D_006DB1C0[][2];

/* As Coll_NearestTriangleHitWithRadius over the first grid's cells along from-to, the 2 by 2 cells round `to` (the
   quarter it is in picks which, when r is under a cell) and the objects' triangles; stops at the first list with a
   hit and returns 1 then.
   Both games. */
s32 query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate(f32 r, const f32 *from, f32 *to, f32 *hit, f32 *normal, u32 mask, u32 b, s32 *kind) {
    s32 *cells[256];
    Vec3 p;
    f32 *ox;
    f32 *oz;
    s32 n;
    s32 quad;
    s32 count = 0;
    s32 size;
    s32 half;
    s32 i;
    s32 j;

    n = Coll_Grid0CellsOnSegment(from, to, cells);
    if (gCollGrids.g[0].unk0 <= gCollGrids.g[0].unk4) {
        size = (s32)(2.0f * r / (f32)gCollGrids.g[0].unk0) + 2;
    } else {
        size = (s32)(2.0f * r / (f32)gCollGrids.g[0].unk4) + 2;
    }
    if (size == 2) {
        quad = Coll_CellQuarter(to);
    }
    ox = &D_006DB1C0[quad][0];
    oz = &D_006DB1C0[quad][1];
    i = 0;
    half = size / 2;
    for (; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            p = *(Vec3 *)to;
            if (size == 2) {
                p.x += (f32)gCollGrids.g[0].unk0 * *ox;
                p.z += (f32)gCollGrids.g[0].unk4 * *oz;
            } else {
                p.x -= (f32)half * (f32)gCollGrids.g[0].unk0;
                p.z -= (f32)half * (f32)gCollGrids.g[0].unk4;
            }
            p.x += (f32)(gCollGrids.g[0].unk0 * i);
            p.z += (f32)(gCollGrids.g[0].unk4 * j);
            if (Coll_IsOverGrid0(&p.x) == 1) {
                cells[n++] = Coll_GetGrid0Triangles(&p.x);
            }
        }
    }
    cells[n] = D_0070E6D0;
    for (i = 0; i < n + 1; i++) {
        if (Coll_NearestTriangleHitWithRadius(r, (CollTri **)cells[i], from, to, hit, normal, mask, b, kind)) {
            i = n + 1;
            count++;
        }
    }
    return count;
}
#endif

/* Returns the entry of the room data's second table for a room model (below 32); 0 for a higher number.
   Both games. */
u8 resolve_resource_byte_id_table32(u8 model) {
    if (model >= 0x20) {
        return 0;
    }
    return (*(u8 **)(gOptions.script + 0x8004))[model];
}

/* The floor switches (zones of kind 0x85 whose switch is armed) a character steps on.
   Both games. */
void Zone_CheckFloorSwitches(DrawObjFull *o) {
    s32 hit;
    s32 xz[2];
    f32 y;
    f32 top;
    Zone *z;

    if (gFreeZoneCount == 0x80) {
        return;
    }
    z = gZoneList;
    xz[0] = o->pos[0];
    xz[1] = o->pos[2];
    while (z != NULL) {
        if (z->kind == 0x85) {
            if (D_00470090[VER(0x4731, 0x4F41) + z->u.def[16] * 0x60] == 2 && Polygon_ContainsPointInt(z, xz, 4) == 1) {
                top = z->top;
                y = o->pos[1];
                hit = 0;
                if (!(top <= y)) {
                    if (top <= y + 200.0f) {
                        hit = 1;
                    }
                } else if (top < y) {
                    if (!(z->bottom < y)) {
                        hit = 1;
                    }
                } else {
                    hit = 1;
                }
                if (hit) {
                    z->who = o;
                    dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(z);
                }
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
}

/* Draws each active, visible shot.
   Both games. */
void Shot_DrawAll(void) {
    DrawObjFull *o;

    for (o = D_0023BDAC; o != NULL; o = o->next) {
        if (o->active & o->visible) {
            o->draw(o);
        }
    }
}

/* Death (health 0: falls, action 4), then the action's step: actions 3 and up (dying, down)
   on their own, else the usual movement. */

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Runs a computer-run character each frame: starts its down action when its health is 0, takes any pending hit,
   then runs its current action or, while it is free, the step of its way of moving.
   File 1 only. */
void update_command_actor_terminal_flags_then_secondary_or_FB7_dispatch_candidate(DrawObjFull *o) {
    if (o->hp == 0) {
        switch (o->act[0]) {
        case 3:
        case 4:
        case 5:
            break;
        default:
            if (o->flags & 2) {
                o->status |= 0x60;
                Char_DropHeldItems(o, 0);
                o->motionKind = 0xA0;
                o->act[0] = 4;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            } else {
                Char_DropHeldItems(o, 0);
                o->motionKind = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            }
            break;
        }
    }
    Player_StepHeldStill(o);
    Char_TakePendingHit(o);
    if (o->act[0] >= 3) {
        o->status |= 0x100000;
        Char_RunSecondaryAction(o);
        if (o->act[0] < 3) {
            o->wayStep = 0;
            o->unkFB9[0] = 0;
            o->unkFB9[1] = 0;
            o->unkFB9[2] = 0;
        }
        return;
    } else {
        o->status &= ~0x100000;
        if (o->status & 0x80000) {
            Char_RunSecondaryAction(o);
        } else {
            Npc_StepWay(o);
        }
    }
}

/* Runs the movement step of a character's current way of moving: standing, walking to a point and the other ways,
   one function for each.
   Both games. */
void Npc_StepWay(DrawObjFull *o) {
    switch (o->way) {
    case 0:
        Npc_WayStand(o);
        break;
    case 1:
        Npc_WayWalkTo(o);
        break;
    case 2:
        tick_FB7_two_point_approach_using_substate_six_candidate(o);
        break;
    case 3:
        tick_FB7_three_explicit_yaw_alignment_and_control_request_completion_candidate(o);
        break;
    case 4:
        tick_FB7_four_substate_F_approach_until_full_distance_below_fifty_candidate(o);
        break;
    case 5:
        tick_FB7_five_substate_10_approach_until_full_distance_below_fifty_candidate(o);
        break;
    case 6:
        tick_FB7_six_interaction_request_and_substate_completion_candidate(o);
        break;
    case 7:
        tick_FB7_seven_reverse_point_approach_then_face_away_candidate(o);
        break;
    case 8:
        tick_FB7_eight_action_one_48_or_49_with_command_halfword_candidate(o);
        break;
    case 9:
        tick_FB7_nine_enter_action_two_and_acknowledge_dispatch_phase_candidate(o);
        break;
    case 10:
        tick_FB7_ten_action_two_refresh_then_wait_for_substate_one_candidate(o);
        break;
    case 11:
        tick_FB7_eleven_action_two_substate_seven_until_return_to_action_one_candidate(o);
        break;
    case 12:
        tick_FB7_twelve_or_fourteen_repeated_target_action_two_sequence_candidate(o);
        break;
    case 13:
        tick_FB7_thirteen_align_explicit_command_yaw_and_clear_acknowledgement_candidate(o);
        break;
    case 14:
        tick_FB7_twelve_or_fourteen_repeated_target_action_two_sequence_candidate(o);
        break;
    case 15:
        tick_FB7_fifteen_classify_command_yaw_then_point_steer_substate_six_candidate(o);
        break;
    case 16:
        break;
    }
}

/* Way 0 (standing about): after two frames, a character not busy with something (actions 3-5,
   7) goes back to standing.
   Both games. */
#ifdef NON_MATCHING /* branch layout of the case-1 test and delay slots */
void Npc_WayStand(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        switch (o->act[0]) {
        case 1:
            if (o->act[1] == 0) {
                break;
            }
        default:
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            Char_RunKindStep(o);
            break;
        case 3:
        case 4:
        case 5:
        case 7:
            break;
        }
        break;
    case 2:
        Char_RunSecondaryAction(o);
        break;
    case 3:
        o->unkFCC = 0;
        break;
    }
}
#endif

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_31_f2.c. */
/* Turns the character toward its walking goal (kind 2 turns away from it), eased, by at most 1024 angle units a
   frame.
   File 1 only. */
void Char_TurnToward(DrawObjFull *o, s32 mode) {
    u16 step;
    u16 target;
    s16 ds;
    u16 d;

    switch (mode) {
    case 0:
        step = 0x400;
        target = func_346C50(o->pos, o->walkGoal);
        break;
    case 1:
        step = 0x400;
        target = func_346C50(o->pos, o->walkGoal);
        break;
    case 2:
        step = 0x400;
        target = func_346C50(o->pos, o->walkGoal) + 0x7FFF + 1;
        break;
    }
    d = (u32)((s16)((target - o->unk92) & 0xFFFF) *
              plFCVFcurveInterpolateHermite(flAbs((s16)(target - o->unk92)) / 32768.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
                                            0.0f));
    ds = d;
    if (flAbs(ds) < step) {
        o->unk92 += ds;
    } else if (d < 0x8000) {
        o->unk92 += (s16)step;
    } else {
        o->unk92 -= (s16)step;
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_31_f2.c. */
/* Way 1: walks to the goal (Char_GetStepToward picks the step: 3 when facing it, 1 or 2 turning, 21 turning round),
   then stands once within 20 units.
   File 1 only. */
void Npc_WayWalkTo(DrawObjFull *o) {
    u8 old = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, o->walkGoal, 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != old) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, o->walkGoal, 0x600);
        if (o->act[1] == 3) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 3;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        if (Char_GetFloorDistance(o, o->walkGoal) < 20.0f) {
            o->unkFCC = 0;
        }
        Char_TurnToward(o, 0);
        Char_RunKindStep(o);
        break;
    }
}

/* The step that turns the character toward `to`: 3 already facing it (within tol), 1 turning
   left (0xA000 and over), 2 right (under 0x6000), 0x15 turning round.
   Both games. */
u8 Char_GetStepToward(DrawObjFull *o, f32 *to, s16 tol) {
    u16 d = func_346C50(o->pos, to) - o->unk92;

    if (d >= (u16)-tol || d < (u16)tol) {
        return 3;
    }
    if (d >= 0xA000) {
        return 1;
    }
    if (d < 0x6000) {
        return 2;
    }
    return 0x15;
}

/* (Item zones, kind 0x81) whether o sets the zone off: anyone but a player does; a player
   when RoomObj_IsAtPushSide says so for the zone's item.
   Both games. */
s32 Zone_ItemAllows(Zone *z, DrawObjFull *o) {
    if (o->type != 0) {
        return 1;
    }
    return RoomObj_IsAtPushSide(o, ((ItemObj *)z->u.def)->index) != 0;
}

/* Always answers yes (the entry of a step table that has nothing to check).
   File 1 only. */
s32 Char_StepAlwaysOne(DrawObjFull *o) {
    return 1;
}

/* Makes a character breathe: while it is alive and idle, moves its chest bones to the next point of the breathing
   curve at the breath timer, then advances the timer (looping).
   Both games. */
void Char_Breathe(DrawObjFull *o, f32 s) {
    BreathKey *k;
    ModelBones *b;

    if (o->form == 0 && D_0048BF88[0] == 0 && o->motionTracks[2].motion == 0 && o->hp > 0) {
        if (*(u8 *)&o->motionGroup) {
            k = D_006D75D0;
        } else {
            k = D_006D75A0;
        }
        b = (ModelBones *)&o->model->unk0[0x820];
        FIELD(b->unk60, f32, 0x74) = ((f32)o->breathTimer - k[o->breathKey].t) * (k[1 + o->breathKey].val
                - k[o->breathKey].val) /
                                     (k[o->breathKey + 1].t - k[o->breathKey].t);
        FIELD(b->unk60, f32, 0x74) += k[o->breathKey].val;
        FIELD(b->unk68, f32, 0x74) = FIELD(b->unk60, f32, 0x74);
        s *= gOptions.halfRate ? 2.0f : 1.0f;
        o->breathTimer = (f32)o->breathTimer + s;
        if (!((f32)o->breathTimer < k[o->breathKey + 1].t)) {
            o->breathKey++;
            if (k[o->breathKey + 1].t == -1.0f) {
                if (k[o->breathKey].val) {     /* both arms the same in the original */
                    o->breathTimer = (f32)o->breathTimer - k[o->breathKey].t;
                    o->breathKey = 0;
                } else {
                    o->breathTimer = (f32)o->breathTimer - k[o->breathKey].t;
                    o->breathKey = 0;
                }
            }
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_31_f2.c. */
/* While a character's head bone is higher above its feet than a limit, sets the model root's height offset from how
   far it is, scaled by the character's size and gravity value (never below the scaled value).
   File 1 only. */
void adjust_model_root_y_from_reference_joint_height_and_actor_scale_parameter_candidate(DrawObjFull *o) {
    ModelBones *b;
    f32 h;
    f32 s;
    f32 v;

    if (D_0048BF88[0] && o->unkB40 == 1) {
        return;
    }
    b = (ModelBones *)&o->model->unk0[0x820];
    h = FIELD(b->unk54, f32, 0x34) - o->pos[1] - D_00239E8C;
    if (h <= 0.0f) {
        return;
    }
    switch (o->type) {
    case 0:
    case 1:
        s = o->gravity * (o->scale[1] / (o->npcModel ? gNpcModelTable[o->npcModel - 1].scale
                : gCharacterScales[o->character][0]));
        break;
    case 2:
        s = o->gravity;
        break;
    default:
        s = 0.0f;
        break;
    }
    v = h * s / D_00239E90;
    if (v < s) {
        v = s;
    }
    FIELD(b->unk4, f32, 0x74) = v;
}
#ifdef NON_MATCHING /* first draft; 73 instructions differ (original: 204) */

/* The frame a switch to motion (0x2003, 0x2005, 0x2010, 0x2013) starts on, keeping the stride's
   phase from the current one; else Char_MapFrameToMotion's.
   Both games. */
f32 Char_GetStrideFrame(DrawObjFull *o, u16 motion) {
    MotLayers *l = (MotLayers *)o;
    f32 f = 0.0f;
    s32 from;
    s32 to;
    PhaseMap *m;
    s16 *r;
    s32 i;

    if (o->weaponKind != 0 && gWeapons[(u16)o->weaponKind].unk4 != 0) {
        return Char_MapFrameToMotion(o, motion, 0);
    }
    switch (o->motion) {
    case 0x2003:
        from = 0;
        break;
    case 0x2005:
        from = 1;
        break;
    case 0x2010:
        from = 2;
        break;
    case 0x2013:
        from = 3;
        break;
    default:
        return Char_MapFrameToMotion(o, motion, 0);
    }
    switch (motion) {
    case 0x2003:
        to = 0;
        break;
    case 0x2005:
        to = 1;
        break;
    case 0x2010:
        to = 2;
        break;
    case 0x2013:
        to = 3;
        break;
    default:
        return Char_MapFrameToMotion(o, motion, 0);
    }
    switch (o->condition) {
    case 0:
    case 1:
        m = D_006EFA60[0][to + from * 4];
        break;
    case 2:
        m = D_00719F00[0][to + from * 4];
        break;
    case 3:
    default:
        return Char_MapFrameToMotion(o, motion, 0);
    }
    if (m == NULL) {
        return Char_MapFrameToMotion(o, motion, 0);
    }
    m += o->character;
    if (m->ranges == NULL) {
        return Char_MapFrameToMotion(o, motion, 0);
    }
    for (i = 0; i < m->n; i += 2) {
        r = &m->ranges[i * 2];
        if (!(l->frame0 < r[0]) && l->frame0 < r[1]) {
            f = r[2] + (l->frame0 - r[0]) / (r[1] - r[0]) * (r[3] - r[2]);
        }
    }
    if (f == 0.0f) {
        return Char_MapFrameToMotion(o, motion, 0);
    }
    if (f <= Char_GetMotionEndFrame(o, motion, 0)) {
        return f;
    }
    return Char_MapFrameToMotion(o, motion, 0);
}
#endif

/* Each frame, keeps the item in the owner's hand hidden until the time is up or the owner stops taking it (motion
   23), then shows it again and ends the task.
   Both games. */
void Task_HideTakenItem(HandTask *t) {
    DrawObjFull *o = t->owner;
    ItemObj *g;

    if (--t->timer < 0) {
        t->state = 0xFF;
    }
    if (o->motionKind != 0x17) {
        t->state = 0xFF;
    }
    if (o->handItem == 0) {
        t->state = 0xFF;
    }
    g = gRoomItems[o->handItem].obj;
    if (g == NULL) {
        t->state = 0xFF;
    }
    if (t->state == 0xFF) {
        if (g != NULL) {
            g->modelLoaded = 1;
        }
        Task_Free(t);
    } else if (g != NULL) {
        g->modelLoaded = 0;
    }
}

#pragma push

#pragma optimization_level 4

/* Moves a character's collision sphere with it, from where it was to where it is now, and pushes the character out
   of any wall it meets.
   Both games. */
void Char_MoveCollSphere(DrawObjFull *o) {
    f32 *sph = o->unk1AC;
    f32 from[4];
    f32 to[4];
    f32 n[4];
    f32 push[4];
    f32 q[4];
    f32 off[4];
    s32 thing;

    o->unkF4[0x78] &= ~1;
    from[0] = o->prevPos[0] + o->sphereTurned[0];
    from[1] = o->prevPos[1] + o->sphereTurned[1];
    from[2] = o->prevPos[2] + o->sphereTurned[2];
    flvecApplyMat33(off, sph, (f32 *)((u8 *)o + 0x50));
    to[0] = o->pos[0] + off[0];
    to[1] = o->pos[1] + off[1];
    to[2] = o->pos[2] + off[2];
    *(MoveVec *)o->sphereTurned = *(MoveVec *)off;
    if (o->moveFlags & 1) {
        return;
    }
    thing = 0;
    if (o->type == 2) {
        thing = 1;
    }
    if (query_swept_sphere_grid_and_collect_contacts_candidate(sph[3], from, to, n, push, q, o->collMask, o->collMask2
, thing)) {
        to[0] += push[0];
        to[2] += push[2];
        o->pos[0] = to[0] - off[0];
        o->pos[2] = to[2] - off[2];
        o->wallNormal[0] = n[0];
        o->wallNormal[1] = n[1];
        o->wallNormal[2] = n[2];
        o->wallPoint[0] = q[0];
        o->wallPoint[1] = q[1];
        o->wallPoint[2] = q[2];
        o->unkF4[0x78] |= 1;
    }
}

#pragma pop

/* Adds a request (a, b) for a character to the queue of 32 that the game empties each frame.
   Both games. */
void register_hit_entry(DrawObjFull *o, s32 a, s32 b) {
    if (D_0023BD94 < 32) {
        D_00386650[D_0023BD94].o = o;
        D_00386650[D_0023BD94].b = b;
        D_00386650[D_0023BD94].a = a;
        D_0023BD94++;
    }
}

/* Sets off the trigger zone that a character or enemy of the given kind steps into at a position (the first by its
   order number, within 200 units below to its bottom); r is the reach for the round zones.
   File 1 only. */
#ifdef NON_MATCHING   /* close: s-register choices; one store through a pointer */
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind) {
    u8 k = kind;
    s32 xz[2];
    s32 oxz[2];
    Zone *best = NULL;
    Zone *z = gZoneList;
    u8 *slot = &o->usedSlot;
    f32 *ox = &o->pos[0];
    f32 *oz = &o->pos[2];
    s32 hit;
    f32 top;
    f32 y;

    xz[0] = pos[0];
    xz[1] = pos[2];
    while (z != NULL) {
        if (!z->on) {
            z = z->next;
            continue;
        }
        if (z->unk3D) {
            z = z->next;
            continue;
        }
        switch (z->unk31) {
        case 4:
            if (k == 0 || k == 2 || k == 5 || k == 6 || k == 4) {
                break;
            }
            z = z->next;
            continue;
        case 2:
            if (z->unk31 != k) {
                z = z->next;
                continue;
            }
            if (z->unk48 != gRoomItems[*slot].itemId) {
                z = z->next;
                continue;
            }
            break;
        case 6:
            if (k == 2 || k == 6) {
                if (gRoomItems[*slot].itemId >= 0x19E && gRoomItems[*slot].itemId < 0x1A2) {
                    break;
                }
            }
            z = z->next;
            continue;
        default:
            if (z->unk31 != k) {
                z = z->next;
                continue;
            }
            break;
        }
        switch (z->kind) {
        case 2:
            if (FIELD(z, s32, 0x58) != 2 && D_00470090[0x4731 + z->u.id * 0x60] != 0) {
                z = z->next;
                continue;
            }
            if (!Polygon_ContainsPointInt(z, xz, 4)) {
                z = z->next;
                continue;
            }
            break;
        case 1:
            if (!admit_collision_proxy_by_actor_class_policy_and_local_identity_candidate(z, o)) {
                z = z->next;
                continue;
            }
            if (!Polygon_ContainsPointInt(z, xz, 4)) {
                z = z->next;
                continue;
            }
            break;
        case 0x80:
            if (!Polygon_IsPointInsideOrNear(z, xz, 4, r)) {
                z = z->next;
                continue;
            }
            break;
        case 0x81:
            if (!Zone_ItemAllows(z, o)) {
                z = z->next;
                continue;
            }
            if (!Polygon_IsPointInsideOrNear(z, xz, 4, r)) {
                z = z->next;
                continue;
            }
            break;
        case 0x85:
            oxz[0] = *ox;
            oxz[1] = *oz;
            if (!Polygon_ContainsPointInt(z, oxz, 4)) {
                z = z->next;
                continue;
            }
            break;
        default:
            if (!Polygon_ContainsPointInt(z, xz, 4)) {
                z = z->next;
                continue;
            }
            break;
        }
        top = z->top;
        y = pos[1];
        hit = 0;
        if (!(top <= y)) {
            if (top <= y + 200.0f) {
                hit = 1;
            }
        } else if (top < y) {
            if (!(z->bottom < y)) {
                hit = 1;
            }
        } else {
            hit = 1;
        }
        if (hit) {
            if (best != NULL) {
                if (z->unk32 < best->unk32) {
                    best = z;
                }
            } else {
                best = z;
            }
        }
        z = z->next;
    }
    if (best != NULL) {
        best->who = o;
        best->unk3E = kind;
        dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(best);
    }
}
#endif

/* Whether p stands in zone z: inside its outline (Polygon_ContainsPointInt) and between its bottom and up to
   200 below its top.
   Both games. */
s32 Zone_Contains(Zone *z, f32 *p) {
    s32 xz[2];
    f32 y;
    f32 top;
    s32 hit;

    xz[0] = p[0];
    xz[1] = p[2];
    if (!Polygon_ContainsPointInt(z, xz, 4)) {
        return 0;
    }
    top = z->top;
    y = p[1];
    hit = 0;
    if (!(top <= y)) {
        if (top <= y + 200.0f) {
            hit = 1;
        }
    } else if (top < y) {
        if (!(z->bottom < y)) {
            hit = 1;
        }
    } else {
        hit = 1;
    }
    return hit;
}

/* Sets up the parts of a room item by its id (four ids have their own part numbers).
   Both games. */
void func_005AE8E0(ItemObj *o) {
    switch (o->id) {
    case 0x6E:
        Eff_SpawnAtItemSlotOffset(o, 0, 0xBF);
        break;
    case 0x6F:
    case 0x6A:
        Eff_SpawnAtItemSlotOffset(o, 1, 0xC0);
        break;
    case 0x74:
        Eff_SpawnAtItemSlotOffset(o, 2, 0x5A);
        Eff_SpawnAtItemSlotOffset(o, 3, 0x5B);
        break;
    }
}

/* Always answers no (the entry of a step table that has nothing to do).
   File 1 only. */
s32 Char_StepAlwaysZero(DrawObjFull *o) {
    return 0;
}

/* Tells whether a player's character started a zone action or an idle action.
   File 1 only. */
s32 Char_TryZoneOrIdleAction(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    return 0;
}
