// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > not sorted yet > not_sorted_yet_5.c */
/* Not sorted yet. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "scene.h"
#include "ver.h"
#include "vu0.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "actor_motion_step.h"
#include "batch_gameplay_step.h"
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

/* The room objects' grid (D_00395EA0: cells of 50, from x, z) and the objects (0x3C each). */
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

extern CollGrids D_003938A8;
extern ObjGrid D_00395EA0;
extern GridObj D_00395720[];
s32 Coll_SegmentCrossTriangle(CollTri *t, const f32 *from, const f32 *to, f32 *hit, u8 *flag);
s32 filter_collision_record_by_type_masks(CollTri *t, u32 want, u32 skip, s32 open);
s32 Coll_FindNearestTriHit(CollTri **list, const f32 *from, const f32 *to, f32 *hitOut, f32 *nrmOut, u8 *kindOut);

void func_00340410(f32 *out, const f32 *a, const f32 *b);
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
extern NpcModelScale D_006E2490[];  /* per NPC model (from 1) */
extern f32 D_00239E8C;
extern f32 D_00239E90;
extern WeaponInfo D_006E5940[];

void append_work_pointer_and_halfword_tags_to_bounded32_queue_candidate(DrawObjFull *o, s32 a, s32 b);
void Char_SaveStart(DrawObjFull *o);
s32 func_00340940(Zone *z, s32 *xz, s32 n);
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(Zone *z);
s32 func_00340DB0(Zone *z, s32 *xz, s32 n, f32 r);
s32 admit_collision_proxy_by_actor_class_policy_and_local_identity_candidate(Zone *z, DrawObjFull *o);
s32 RoomObj_IsAtPushSide(DrawObjFull *o, u8 item);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
void Char_MoveCollSphere(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void update_command_actor_terminal_flags_then_secondary_or_FB7_dispatch_candidate(DrawObjFull *o);
void Char_TakePendingHit(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void dispatch_actor_secondary_action_immediately_candidate(DrawObjFull *o);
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
s32 Coll_Grid0CellsOnSegment(const f32 *from, const f32 *to, s32 **out);
s32 test_first_filtered_polygon_segment_hit(CollTri **list, const f32 *from, const f32 *to, u32 kind, u32 a, s32 *which);

/* Runs the draw callback of each active, visible object of the secondary list. */
void run_enabled_secondary_task_callbacks(void) {
    DrawObjFull *o;

    for (o = D_0023BDE8; o != NULL; o = o->next) {
        if ((o->active & o->visible) && o->draw != NULL) {
            o->draw(o);
        }
    }
}

/* Sets o's flag 4 of unk143 with the chance (in 100) that the hit's record gives (unk1A). */
void probabilistically_set_contact_response(HitHead *o, void *hit) {
    s32 rate = FIELD(FIELD(hit, void *, 0x14), u8, 0x1A);

    if (random_number(1) % 100 < rate) {
        o->unk143 |= 4;
    }
}

/* Turns state 3 (unk141) of an enemy or type-3 object into 9. */
void convert_response_code_three_to_nine(HitHead *o) {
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

/* The nearest of a cell's triangles (of mask's kinds, not b's) the line from-to hits: how many
   it hits; hit, normal and kind (0xFF none) for the nearest. */
s32 count_filtered_segment_polygon_hits(CollTri **list, const f32 *from, f32 *to, f32 *hit, f32 *normal, u32 mask, s32 b, s32 *kind) {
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

/* Whether the segment from-to crosses the triangle; hit gets the crossing (nudged past it). Only
   triangles facing the segment count, unless *flag is set (then set again). */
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
        func_00340FC0(D_00239CA8, a, hit, hit);
    }
    *flag = back;
    return res;
}

#pragma pop

/* The nearest hit along from-to on grid 0 and the objects' triangles (of mask's kinds): 1 when
   there is one (hit, normal and kind set). */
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
        if (count_filtered_segment_polygon_hits((CollTri **)cells[i], from, &end.x, &tmp.x, normal, mask, b, &k)) {
            r = 1;
            *(Vec3 *)hit = tmp;
            end = tmp;
            *kind = k;
        }
    }
    return r;
}

/* The same for grid 0, in steps of 0.4 cells. */
/* likely: Coll_Grid0CellsOnSegment (high; the grid 0 cells a segment crosses;
   not applied: another overlay has its own function at this address) */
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
    v[0] = (u32)D_003938A8.g[0].unk0;
    v[2] = (u32)D_003938A8.g[0].unk4;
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
        func_003405D0(p, v, s);
        cx = (u32)((s32)(x + p[0]) - D_003938A8.g[0].unk10) / (u32)D_003938A8.g[0].unk0;
        cz = (u32)((s32)(z + p[2]) - D_003938A8.g[0].unk14) / (u32)D_003938A8.g[0].unk4;
        if (cx < 0 || cz < 0 || cx >= D_003938A8.g[0].ny || cz >= D_003938A8.g[0].nx) {
            break;
        }
        cell = D_003938A8.g[0].cells[cz + cx * D_003938A8.g[0].nx];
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

/* Whether anything blocks from-to on grid 0 (or among the objects' triangles). */
/* likely: Coll_IsBlockedOnGrid0 (high; whether anything on grid 0 or the object triangles blocks a segment;
   not applied: another overlay has its own function at this address) */
s8 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 kind, s32 a, s32 *which) {
    s32 *cells[256];
    s32 n;
    s32 i;

    n = Coll_Grid0CellsOnSegment(from, to, cells);
    cells[n] = D_0070E6D0;
    for (i = 0; i < n + 1; i++) {
        if (test_first_filtered_polygon_segment_hit((CollTri **)cells[i], from, to, kind, a, which)) {
            return 1;
        }
    }
    return 0;
}

/* Whether a triangle of a cell's list (that filter_collision_record_by_type_masks accepts for kind, a) blocks from-to;
   *which gets the blocker's convert_collision_header_to_type_bit (0xFF: none). */
s32 test_first_filtered_polygon_segment_hit(CollTri **list, const f32 *from, const f32 *to, u32 kind, u32 a, s32 *which) {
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

/* What kind of pair a and b are: 0 player on enemy, 1 enemy on player, 2 two players, 3 two
   enemies; 0x63 anything else. */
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

/* A move from from to to against the room objects' grid (doors, boxes): out gets where it ends,
   stopped at the objects' sides (radius 49.5) or, on a grid with floors above 50, slid along
   them cell by cell (radius 20). */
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
    if (D_0023BF4C == 0) {
        *(Vec3f *)out = *(Vec3f *)to;
        return;
    }
    if (D_0023BF48 != 0 && !(from[1] - D_00395EA0.y <= 50.0f) && RoomObj_GetCell(&cell, from) == 1) {
        lift = 1;
        r = 20.0f;
    }
    func_00340410(dir, to, from);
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
        o = &D_00395720[k];
        lim[0] = D_00395EA0.z + 50.0f * o->z - (1.0f + r);
        lim[1] = (1.0f + r) + (D_00395EA0.z + 50.0f * (o->z + o->d));
        lim[2] = D_00395EA0.x + 50.0f * o->x - (1.0f + r);
        lim[3] = (1.0f + r) + (D_00395EA0.x + 50.0f * (o->x + o->w));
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
    if (to[0] + r < D_00395EA0.x || !(to[0] - r < D_00395EA0.x + 50.0f * D_00395EA0.w) || to[2] + r < D_00395EA0.z ||
        !(to[2] - r < D_00395EA0.z + 50.0f * D_00395EA0.d)) {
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
            n = (s32)((p[0] + r - D_00395EA0.x) / 50.0f) + 1;
            if (p[0] + r < D_00395EA0.x) {
                n--;
            }
            bx = D_00395EA0.x + 50.0f * n;
            tx = (bx - (p[0] + r)) / dir[0];
        } else if (dir[0] < 0.0f) {
            n = (s32)((p[0] - r - D_00395EA0.x) / 50.0f);
            if (p[0] - r < D_00395EA0.x) {
                n--;
            }
            bx = D_00395EA0.x + 50.0f * n;
            tx = (bx - (p[0] - r)) / dir[0];
        }
        if (!(dir[2] <= 0.0f)) {
            n = (s32)((p[2] + r - D_00395EA0.z) / 50.0f) + 1;
            if (p[2] + r < D_00395EA0.z) {
                n--;
            }
            bz = D_00395EA0.z + 50.0f * n;
            tz = (bz - (p[2] + r)) / dir[2];
        } else if (dir[2] < 0.0f) {
            n = (s32)((p[2] - r - D_00395EA0.z) / 50.0f);
            if (p[2] - r < D_00395EA0.z) {
                n--;
            }
            bz = D_00395EA0.z + 50.0f * n;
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

/* The cells of grid 1 the segment from-to crosses (in x/z), in order, without repeats; out ends
   with 0. */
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
    v[0] = (u32)D_003938A8.g[1].unk0;
    v[2] = (u32)D_003938A8.g[1].unk4;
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
        func_003405D0(p, v, s);
        cx = (u32)((s32)(x + p[0]) - D_003938A8.g[1].unk10) / (u32)D_003938A8.g[1].unk0;
        cz = (u32)((s32)(z + p[2]) - D_003938A8.g[1].unk14) / (u32)D_003938A8.g[1].unk4;
        if (cx < 0 || cz < 0 || cx >= D_003938A8.g[1].ny || cz >= D_003938A8.g[1].nx) {
            break;
        }
        cell = D_003938A8.g[1].cells[cz + cx * D_003938A8.g[1].nx];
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

/* Whether any triangle in a cell's list blocks from-to: kind 0xFF means any kind; skip is a kind
   to ignore. */
s32 any_triangle_segment_hit(CollTri **list, const f32 *from, const f32 *to, s32 kind, s32 skip) {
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

/* How many cells of the segment from-to have a hit (Coll_FindNearestTriHit); stops at the first. */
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
    if (Coll_FindNearestTriHit((CollTri **)cells[i], from, to, hit, (f32 *)a, kind)) {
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

/* Whether anything of kind (0xFF: any) other than skip blocks the line from-to. */
s32 Coll_IsLineBlocked(const f32 *from, const f32 *to, s32 kind, s32 skip) {
    s32 *cells[256];
    s32 n;
    s32 i;

    n = Coll_Grid1CellsOnSegment(from, to, cells);
    for (i = 0; i < n; i++) {
        if (any_triangle_segment_hit((CollTri **)cells[i], from, to, kind, skip)) {
            return 1;
        }
    }
    return 0;
}

/* The room script's second table (at its 0x8004): an entry per room object model (< 0x20). */
u8 resolve_resource_byte_id_table32(u8 model) {
    if (model >= 0x20) {
        return 0;
    }
    return (*(u8 **)(D_00306590.script + 0x8004))[model];
}

/* The floor switches (zones of kind 0x85 whose switch is armed) a character steps on. */
void Zone_CheckFloorSwitches(DrawObjFull *o) {
    s32 hit;
    s32 xz[2];
    f32 y;
    f32 top;
    Zone *z;

    if (D_0023BD88 == 0x80) {
        return;
    }
    z = D_0023BD90;
    xz[0] = o->unk38[0];
    xz[1] = o->unk38[2];
    while (z != NULL) {
        if (z->kind == 0x85) {
            if (D_00470090[VER(0x4731, 0x4F41) + z->u.def[16] * 0x60] == 2 && func_00340940(z, xz, 4) == 1) {
                top = z->top;
                y = o->unk38[1];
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

/* Draws each active, visible object of the list. */
void func_00552030(void) {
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
/* likely: Npc_Step (medium; death check then the action or the way of moving) */
void update_command_actor_terminal_flags_then_secondary_or_FB7_dispatch_candidate(DrawObjFull *o) {
    if (o->unk544 == 0) {
        switch (o->act[0]) {
        case 3:
        case 4:
        case 5:
            break;
        default:
            if (o->unkBA4 & 2) {
                o->unkBA0 |= 0x60;
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            } else {
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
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
        o->unkBA0 |= 0x100000;
        dispatch_actor_secondary_action_immediately_candidate(o);
        if (o->act[0] < 3) {
            o->wayStep = 0;
            o->unkFB9[0] = 0;
            o->unkFB9[1] = 0;
            o->unkFB9[2] = 0;
        }
        return;
    } else {
        o->unkBA0 &= ~0x100000;
        if (o->unkBA0 & 0x80000) {
            dispatch_actor_secondary_action_immediately_candidate(o);
        } else {
            Npc_StepWay(o);
        }
    }
}

/* The movement step of a character's current way of moving (0xFB7). */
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
   7) goes back to standing. */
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
            o->unk54F = 0;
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
        dispatch_actor_secondary_action_immediately_candidate(o);
        break;
    case 3:
        o->unkFCC = 0;
        break;
    }
}
#endif

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_31_f2.c. */
/* Turns the character toward 0xFDC (mode 2: away from it), eased, at most 0x400 a frame. */
void Char_TurnToward(DrawObjFull *o, s32 mode) {
    u16 step;
    u16 target;
    s16 ds;
    u16 d;

    switch (mode) {
    case 0:
        step = 0x400;
        target = func_346C50(o->unk38, o->unkFDC);
        break;
    case 1:
        step = 0x400;
        target = func_346C50(o->unk38, o->unkFDC);
        break;
    case 2:
        step = 0x400;
        target = func_346C50(o->unk38, o->unkFDC) + 0x7FFF + 1;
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
/* Way 1: walking to 0xFDC (Char_GetStepToward picks the step: 3 there, 1/2 turning, 0x15 ...), then
   standing once within 20. */
void Npc_WayWalkTo(DrawObjFull *o) {
    u8 old = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, o->unkFDC, 0x600);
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
        o->act[1] = Char_GetStepToward(o, o->unkFDC, 0x600);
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
        if (Char_GetFloorDistance(o, o->unkFDC) < 20.0f) {
            o->unkFCC = 0;
        }
        Char_TurnToward(o, 0);
        Char_RunKindStep(o);
        break;
    }
}

/* The step that turns the character toward `to`: 3 already facing it (within tol), 1 turning
   left (0xA000 and over), 2 right (under 0x6000), 0x15 turning round. */
u8 Char_GetStepToward(DrawObjFull *o, f32 *to, s16 tol) {
    u16 d = func_346C50(o->unk38, to) - o->unk92;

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
   when RoomObj_IsAtPushSide says so for the zone's item. */
s32 Zone_ItemAllows(Zone *z, DrawObjFull *o) {
    if (o->type != 0) {
        return 1;
    }
    return RoomObj_IsAtPushSide(o, ((ItemObj *)z->u.def)->index) != 0;
}

/* Always 1. */
s32 return_one_actor_action_admission_stub(DrawObjFull *o) {
    return 1;
}

/* Breathing: while alive and not busy, sets two bones' 0x74 from the curve at the timer, then
   advances it by s (looping). */
void Char_Breathe(DrawObjFull *o, f32 s) {
    BreathKey *k;
    ModelBones *b;

    if (o->unk54D == 0 && D_0048BF88[0] == 0 && FIELD(o, u16, 0x232) == 0 && o->unk544 > 0) {
        if (*(u8 *)&o->unkB99) {
            k = D_006D75D0;
        } else {
            k = D_006D75A0;
        }
        b = (ModelBones *)&o->model->unk0[0x820];
        FIELD(b->unk60, f32, 0x74) = ((f32)o->unkC50 - k[o->unkC52].t) * (k[1 + o->unkC52].val - k[o->unkC52].val) /
                                     (k[o->unkC52 + 1].t - k[o->unkC52].t);
        FIELD(b->unk60, f32, 0x74) += k[o->unkC52].val;
        FIELD(b->unk68, f32, 0x74) = FIELD(b->unk60, f32, 0x74);
        s *= D_00306590.unkC ? 2.0f : 1.0f;
        o->unkC50 = (f32)o->unkC50 + s;
        if (!((f32)o->unkC50 < k[o->unkC52 + 1].t)) {
            o->unkC52++;
            if (k[o->unkC52 + 1].t == -1.0f) {
                if (k[o->unkC52].val) {     /* both arms the same in the original */
                    o->unkC50 = (f32)o->unkC50 - k[o->unkC52].t;
                    o->unkC52 = 0;
                } else {
                    o->unkC50 = (f32)o->unkC50 - k[o->unkC52].t;
                    o->unkC52 = 0;
                }
            }
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_31_f2.c. */
/* While the head bone is more than D_00239E8C above the feet, sets bone 1's 0x74 from how far,
   scaled by 0xAA8 and the character's size (never below the scaled 0xAA8). */
void adjust_model_root_y_from_reference_joint_height_and_actor_scale_parameter_candidate(DrawObjFull *o) {
    ModelBones *b;
    f32 h;
    f32 s;
    f32 v;

    if (D_0048BF88[0] && o->unkB40 == 1) {
        return;
    }
    b = (ModelBones *)&o->model->unk0[0x820];
    h = FIELD(b->unk54, f32, 0x34) - o->unk38[1] - D_00239E8C;
    if (h <= 0.0f) {
        return;
    }
    switch (o->type) {
    case 0:
    case 1:
        s = o->unkAA8 * (o->unkB4[1] / (o->unkBB4 ? D_006E2490[o->unkBB4 - 1].scale : D_006E6CB0[o->unkB98][0]));
        break;
    case 2:
        s = o->unkAA8;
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
   phase from the current one; else Char_MapFrameToMotion's. */
f32 Char_GetStrideFrame(DrawObjFull *o, u16 motion) {
    MotLayers *l = (MotLayers *)o;
    f32 f = 0.0f;
    s32 from;
    s32 to;
    PhaseMap *m;
    s16 *r;
    s32 i;

    if (o->unkCA8 != 0 && D_006E5940[(u16)o->unkCA8].unk4 != 0) {
        return Char_MapFrameToMotion(o, motion, 0);
    }
    switch (o->unk520) {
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
    switch (o->unkB9B) {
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
    m += o->unkB98;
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

/* Each frame: the item in the owner's hand stays hidden (unk1 0) until the time's up or it's no
   longer taking it (motion 0x17), then shows again and the task ends. */
void Task_HideTakenItem(HandTask *t) {
    DrawObjFull *o = t->owner;
    ItemObj *g;

    if (--t->timer < 0) {
        t->state = 0xFF;
    }
    if (o->unk54F != 0x17) {
        t->state = 0xFF;
    }
    if (o->unkC7C == 0) {
        t->state = 0xFF;
    }
    g = D_003967D0[o->unkC7C].obj;
    if (g == NULL) {
        t->state = 0xFF;
    }
    if (t->state == 0xFF) {
        if (g != NULL) {
            g->unk1 = 1;
        }
        func_005436F0(t);
    } else if (g != NULL) {
        g->unk1 = 0;
    }
}

#pragma push

#pragma optimization_level 4

/* Moves o's collision sphere (0x1AC: its offset and radius) with it, from where it was (its
   last position plus the offset then, 0x1CC) to where it is, and pushes o out of the walls it
   meets (0x16C bit 0, with what query_swept_sphere_grid_and_collect_contacts_candidate found at 0x154 and 0x160). */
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
    from[0] = o->unk44[0] + o->unk1CC[0];
    from[1] = o->unk44[1] + o->unk1CC[1];
    from[2] = o->unk44[2] + o->unk1CC[2];
    flvecApplyMat33(off, sph, (f32 *)((u8 *)o + 0x50));
    to[0] = o->unk38[0] + off[0];
    to[1] = o->unk38[1] + off[1];
    to[2] = o->unk38[2] + off[2];
    *(MoveVec *)o->unk1CC = *(MoveVec *)off;
    if (o->unk54A & 1) {
        return;
    }
    thing = 0;
    if (o->type == 2) {
        thing = 1;
    }
    if (query_swept_sphere_grid_and_collect_contacts_candidate(sph[3], from, to, n, push, q, o->unk190, FIELD(o, u32, 0x194), thing)) {
        to[0] += push[0];
        to[2] += push[2];
        o->unk38[0] = to[0] - off[0];
        o->unk38[2] = to[2] - off[2];
        FIELD(o, f32, 0x154) = n[0];
        FIELD(o, f32, 0x158) = n[1];
        FIELD(o, f32, 0x15C) = n[2];
        FIELD(o, f32, 0x160) = q[0];
        FIELD(o, f32, 0x164) = q[1];
        FIELD(o, f32, 0x168) = q[2];
        o->unkF4[0x78] |= 1;
    }
}

#pragma pop

/* Queues request (a, b) for o. */
void append_work_pointer_and_halfword_tags_to_bounded32_queue_candidate(DrawObjFull *o, s32 a, s32 b) {
    if (D_0023BD94 < 32) {
        D_00386650[D_0023BD94].o = o;
        D_00386650[D_0023BD94].b = b;
        D_00386650[D_0023BD94].a = a;
        D_0023BD94++;
    }
}

/* Sets off the trigger zone (the lowest unk32 of those it is in, within 200 below to its
   bottom) that who of the given kind (0 player, 2 ...) at pos sets off; r is the reach for
   the round ones (0x80, 0x81). */
#ifdef NON_MATCHING   /* close: s-register choices; one store through a pointer */
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind) {
    u8 k = kind;
    s32 xz[2];
    s32 oxz[2];
    Zone *best = NULL;
    Zone *z = D_0023BD90;
    u8 *slot = &o->unkC82;
    f32 *ox = &o->unk38[0];
    f32 *oz = &o->unk38[2];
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
            if (z->unk48 != D_003967D0[*slot].unk6) {
                z = z->next;
                continue;
            }
            break;
        case 6:
            if (k == 2 || k == 6) {
                if (D_003967D0[*slot].unk6 >= 0x19E && D_003967D0[*slot].unk6 < 0x1A2) {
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
            if (!func_00340940(z, xz, 4)) {
                z = z->next;
                continue;
            }
            break;
        case 1:
            if (!admit_collision_proxy_by_actor_class_policy_and_local_identity_candidate(z, o)) {
                z = z->next;
                continue;
            }
            if (!func_00340940(z, xz, 4)) {
                z = z->next;
                continue;
            }
            break;
        case 0x80:
            if (!func_00340DB0(z, xz, 4, r)) {
                z = z->next;
                continue;
            }
            break;
        case 0x81:
            if (!Zone_ItemAllows(z, o)) {
                z = z->next;
                continue;
            }
            if (!func_00340DB0(z, xz, 4, r)) {
                z = z->next;
                continue;
            }
            break;
        case 0x85:
            oxz[0] = *ox;
            oxz[1] = *oz;
            if (!func_00340940(z, oxz, 4)) {
                z = z->next;
                continue;
            }
            break;
        default:
            if (!func_00340940(z, xz, 4)) {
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

/* Whether p stands in zone z: inside its outline (func_00340940) and between its bottom and up to
   200 below its top. */
s32 Zone_Contains(Zone *z, f32 *p) {
    s32 xz[2];
    f32 y;
    f32 top;
    s32 hit;

    xz[0] = p[0];
    xz[1] = p[2];
    if (!func_00340940(z, xz, 4)) {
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

/* Eff_SpawnAtItemSlotOffset for the room objects with ids 0x6E (0, 0xBF), 0x6A and 0x6F (1, 0xC0) and
   0x74 (2, 0x5A and 3, 0x5B). */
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

/* Never. */
s32 actor_action_one_primary_zero_stub(DrawObjFull *o) {
    return 0;
}

/* The same check as actor_action_one_primary_state16_control_transition_adapter (another action's). */
s32 actor_category_zero_transition_predicate(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    return 0;
}


/* Steps a keyframed RGB color fade into D_00470924 across 4-short entries in D_0023A908[bank]. */
void Task_StepColorFade(void *task) {
    ColorFadeTask *t = (ColorFadeTask *)task;
    s16 *k;

    switch (t->step) {
    case 0:
        t->step++;
        t->keyIdx = 0;
        t->frame = 0;
        t->keys = D_0023A908[t->bank];
        if (t->keys == NULL) {
            t->step = 2;
        } else {
            D_00470924[0] = (t->keys[1] << 16) | 0xFF000000 | (t->keys[2] << 8) | t->keys[3];
        }
        break;
    case 1:
        t->frame++;
        k = &t->keys[t->keyIdx];
        if (t->frame >= k[4]) {
            if (k[8] < 0) {
                t->step++;
            } else {
                t->keyIdx += 4;
                t->frame = 0;
            }
            D_00470924[0] = (k[5] << 16) | 0xFF000000 | (k[6] << 8) | k[7];
        } else {
            D_00470924[0] = (((s16)(k[1] + ((k[5] - k[1]) * t->frame) / k[4])) << 16) | 0xFF000000 |
                            (((s16)(k[2] + ((k[6] - k[2]) * t->frame) / k[4])) << 8) |
                            ((s16)(k[3] + ((k[7] - k[3]) * t->frame) / k[4]));
        }
        break;
    case 2:
        func_005436F0(t);
        break;
    }
}

/* Emits periodic bone-15 effects while the owner stays in action 1/0x24 or 1/0x40 on clip 0xD0. */
void Eff_StepBonePeriodicD0(Obj250L *fxIn) {
    D0JointFx *e = (D0JointFx *)fxIn;
    StepVec3 off;
    Mat16Block mtx;
    D0OwnerView *owner = e->owner;
    Mat16Block **bones;

    if (owner->act0 != 1 || (owner->act1 != 0x24 && owner->act1 != 0x40) || owner->clip != 0xD0) {
        e->step = 0xFF;
    }
    switch (e->step) {
    case 0:
        e->step++;
        e->timer = 0;
    case 1:
        if (--e->timer < 0) {
            bones = owner->model->bones;
            off = D_006D79C0;
            mtx = *bones[15];
            flmatGetTrans(e->pos, (f32 *)bones[15]);
            flvecApplyMat33(&off.x, &off.x, mtx.m);
            func_003404F0(e->pos, e->pos, &off.x);
            e->step++;
            e->timer = 0;
            spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate(e->pos, &e->packed);
        }
        break;
    case 2:
        e->timer++;
        if (e->timer >= 4) {
            e->timer = e->packed & 0xFFF;
            e->step = 1;
        }
        break;
    default:
        func_005436F0(e);
        break;
    }
}

/* Spawns a jittered burst of 0x7B child effects around pos with either random or offset delays. */
void Eff_SpawnJitterBurst7B(void *owner, f32 *pos, s32 baseDelay, s32 fast) {
    f32 spawnPos[3];
    Burst7BChild *c;
    s32 delayBase;
    s32 count;
    s32 r;

    r = random_number(1);
    if (fast == 0) {
        count = (r % 6) + 5;
    } else {
        count = (r & 3) + 3;
    }
    delayBase = (s16)baseDelay + 20;
    do {
        spawnPos[0] = pos[0] + (f32)((random_number(1) % 200) - 100);
        spawnPos[1] = pos[1];
        spawnPos[2] = pos[2] + (f32)((random_number(1) % 200) - 100);
        c = (Burst7BChild *)create_child_render_work_and_optional_parent_matrix_candidate(
            NULL, spawnPos, 0, 0x7B, 0, 0x1A193, EffectChild_Update);
        if (c == NULL) {
            break;
        }
        c->kind = 0xD;
        c->sub = 2;
        c->life = 7;
        c->owner = owner;
        if (fast == 0) {
            c->wait = random_number(1) % 6;
        } else {
            c->wait = delayBase + (random_number(1) & 3);
        }
        c->waitCopy = c->wait;
        count--;
    } while (count > 0);
}

/* Finds the nearest two-sided triangle hit along from..to in list, writing hit, normal, and kind. */
s32 Coll_FindNearestTriHit(CollTri **list, const f32 *from, const f32 *to, f32 *hitOut, f32 *nrmOut, u8 *kindOut) {
    u8 flip;
    f32 hit[3];
    s32 i = 0;
    s32 hits = 0;
    CollTri *tri;
    f32 bestDist = 0.0f;

    *kindOut = 0xFF;
    while ((tri = list[i]) != (CollTri *)-1) {
        flip = 1;
        if (Coll_SegmentCrossTriangle(tri, from, to, hit, &flip) != 0) {
            if (hits != 0) {
                f32 dist = flvecCalcDistance((f32 *)from, hit);
                if (!(bestDist <= dist)) {
                    if (flip != 0) {
                        nrmOut[0] = -1.0f * tri->n[0];
                        nrmOut[1] = -1.0f * tri->n[1];
                        nrmOut[2] = -1.0f * tri->n[2];
                    } else {
                        nrmOut[0] = tri->n[0];
                        nrmOut[1] = tri->n[1];
                        nrmOut[2] = tri->n[2];
                    }
                    bestDist = dist;
                    hitOut[0] = hit[0];
                    hitOut[1] = hit[1];
                    hitOut[2] = hit[2];
                    *kindOut = tri->info;
                }
            } else {
                if (flip != 0) {
                    nrmOut[0] = -1.0f * tri->n[0];
                    nrmOut[1] = -1.0f * tri->n[1];
                    nrmOut[2] = -1.0f * tri->n[2];
                } else {
                    nrmOut[0] = tri->n[0];
                    nrmOut[1] = tri->n[1];
                    nrmOut[2] = tri->n[2];
                }
                hitOut[0] = hit[0];
                hitOut[1] = hit[1];
                hitOut[2] = hit[2];
                bestDist = flvecCalcDistance((f32 *)from, hitOut);
                *kindOut = tri->info;
            }
            hits++;
        }
        i++;
    }
    return hits;
}

#ifndef VERSION_F2
/* Evaluates all four directional pose track combinations and blends primary and secondary nodes. */
u8 Char_StepDirectionalPose(DrawObjFull *actor, f32 speed) {
    DirPoseActor *o = (DirPoseActor *)actor;
    u32 i;
    u8 done;
    f32 *blend;
    f32 w;

    dispatch_actor_category_cleanup_candidate(actor, speed);
    for (i = 0; i < o->layerCount; i++) {
        o->curRoot = o->prevRoot;
        blend = &o->layers[i].blend;
        o->layers[i].flags = 2;
        o->layers[i].zero = 0;
        w = flAbs((f32)(s16)(o->angB + o->angA) / 8192.0f);
        *blend = w;
        if (w > 1.0f) {
            w = 1.0f;
        }
        *blend = 1.0f - w;
    }
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(actor, 1, speed, 1);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(actor, 0, speed, 1);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(actor, 1, speed, 0);
    done = advance_and_evaluate_actor_animation_channel_in_bank_candidate(actor, 0, speed, 0);
    blend_actor_primary_and_secondary_channel_nodes_candidate(actor, 1, o->layers[1].blend, 1.0f - o->layers[1].blend);
    blend_actor_primary_and_secondary_channel_nodes_candidate(actor, 0, o->layers[0].blend, 1.0f - o->layers[0].blend);
    consume_model_root_translation_delta(actor, *o->model);
    for (i = 0; i < o->layerCount; i++) {
        o->layers[i].flags = 0;
    }
    return done;
}
#endif
