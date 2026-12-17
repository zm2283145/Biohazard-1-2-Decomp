/* BOTH GAMES | game > rooms > rooms_2.c */
/* Rooms. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "shot.h"
#include "talkcond.h"
#include "room_variant_step.h"

extern s8 D_0048BF88[];
s8 test_record_byte44_equals_one(void *e);
void prepare_route_cursor(EnemySet *rec, u8 *o, s32 a);

typedef struct SpawnRow {
    s32 x, y, z;
} SpawnRow;

typedef struct SpawnWork {
    u8 pad0[0x18];
    u8 published;   /* 0x18 */
} SpawnWork;
extern SpawnRow *D_006D7270[];
void write_record_position_flag(EnemySet *rec, f32 *pos, u8 value);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, void *t, s8 mode, s32 sound);

typedef struct {
    u8 unk0[8];
    s32 unk8;           /* 0x08: (the rest from here: offsets from here) */
    s32 unkC;
    u32 ny;             /* 0x10 */
    u32 nx;             /* 0x14 */
    s32 unk18;
    s32 unk1C;
    s32 cells;          /* 0x20 */
    s32 list;           /* 0x24 */
} CollFile;

typedef struct {
    s32 unk0;
    s32 unk4;
    u32 ny;             /* 0x08 */
    u32 nx;             /* 0x0C */
    s32 unk10;
    s32 unk14;
    s32 **cells;        /* 0x18 */
    u8 *list;           /* 0x1C */
} CollGrid;

/* The two grids (0x3938A8, 0x3938C8), and a word for each (0x3938E8). */
typedef struct {
    CollGrid g[2];
    s32 unk40[2];
} CollGrids;

extern CollGrids D_003938A8;

/* Sends the item record's type to the actor command that handles it: 0x193 to the b6 snapshot, 0x3201 to the b8 one; returns 1 for those two.
   match: the two commands are declared with the item index as a second argument, which the original's caller leaves in a1. */
void set_actor_action_one_secondary_b6_snapshot_and_publish_selector_1(DrawObjFull *o, u8 id);
void set_actor_action_one_secondary_b8_snapshot_and_publish_selector_1(DrawObjFull *o, u8 id);

typedef struct {
    u8 key1;
    u8 key2;
    u16 unk2;
    u16 offset;
    u16 unk6;
} RecordRow;

extern RecordRow *D_0030663C[];

/* One of the room's switches (16 of 0x60 bytes in the room's animated textures block). */
typedef struct {
    u8 unk0;
    u8 unk1;   /* 0x01 */
    u8 unk2;
    u8 state;  /* 0x03 */
    u8 unk4;   /* 0x04 */
    u8 unk5;
    u8 model;  /* 0x06: its room model */
    u8 anim;   /* 0x07: its animation */
    u8 step;   /* 0x08: in the animation */
    u8 unk9;   /* 0x09 */
    u8 unkA;   /* 0x0A */
    u8 unkB;
    u8 unkC[0x20 - 0xC];
    Mat44 mtx; /* 0x20 */
} SwitchSlot;

/* The fields of the zone (kind 0 or 2) that works a switch. */
typedef struct {
    u8 unk0[0x30];
    u8 kind; /* 0x30 */
    u8 unk31[0x40 - 0x31];
    s32 id;     /* 0x40 */
    u8 model2;  /* 0x44: (kind 2) */
    u8 unk45[3];
    s32 base2;  /* 0x48: (kind 2) */
    u8 model0;  /* 0x4C: (kind 0) */
    u8 unk4D[0x54 - 0x4D];
    s32 base0;  /* 0x54: (kind 0) */
    u8 type2;   /* 0x58: (kind 2) */
    u8 unk59[0x60 - 0x59];
    u8 type0;   /* 0x60: (kind 0) */
    u8 unk61[0x71 - 0x61];
    u8 dir;     /* 0x71 */
} SwitchZoneView;

extern u8 D_00470090[0x6D40];
extern u8 *D_006ED840[];
extern u8 D_006ED780[][2];
void *Zone_FindDoor(u8 id);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, Mat44 *m);
extern u8 *D_006FC680[];
void request_bank1_sound_at_pos(f32 *pos, s32 id);
void write_record40_and_optionally_send_type39_event_candidate(EnemySet *rec, u8 value);

/* The work record of an enemy set on a route: the route points it was given at 0x10 and 0x16. */
typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    u8 pad12[4];
    s16 unk16;
    u8 unk18;
} RouteEdgeWork;

s8 *lookup_record_route_sequence_for_type_bank_and_selector_candidate(EnemySet *rec);
void clear_record_route_cursor_and_publish_ff_candidate(EnemySet *rec);
s8 find_signed_byte(s8 room, s8 *list);
void build_previous_current_next_route_node(EnemySet *o, s8 *ring, s8 at, s8 *out);
s8 find_nearest_route_point_index_for_neighbor_filters_candidate(f32 *pos, s8 to, s8 a, s8 b);
s8 sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(f32 *pos, s8 to, s8 a, s8 b, s32 c);
void seed_record_route_work_timer(EnemySet *rec, u8 *place);
void write_record_position_flags(EnemySet *rec, f32 *pos, s32 a, s32 b);

/* Picks the next step (o's byte 0x18) for an enemy set entry that is not enabled (8), marked by bits 1 and 2 of 0x45
   (0x14 to 0x16) or free to walk (its route is set, and step 0xA when D_0048BF88 is set); returns 0. */
s32 choose_record_interaction_substate_or_prepare_route_relocation(EnemySet *rec, u8 *o) {
    if (rec->unk2E == 0) {
        o[0x18] = 8;
    } else if (rec->unk45 & 1) {
        if (test_record_byte44_equals_one(rec)) {
            o[0x18] = 0x14;
        } else {
            o[0x18] = 0x15;
        }
    } else if (rec->unk45 & 2) {
        o[0x18] = 0x16;
    } else {
        prepare_route_cursor(rec, o, 0);
        if (D_0048BF88[0] != 0) {
            o[0x18] = 0xA;
        }
    }
    return 0;
}

/* Returns 0. */
s32 func_005A1250(void) {
    return 0;
}

/* Writes the scenario's fixed position for an enemy set entry (by its byte 0x34) into it when the entry is enabled
   (byte 0x2E), and marks in w whether it did; returns 0. */
s32 publish_fixed_scenario_spawn_xyz_when_record_gate_is_set(EnemySet *r, SpawnWork *w) {
    Vec3 v;
    SpawnRow *row;

    if (r->unk2E) {
        w->published = 1;
        row = D_006D7270[D_003065AA[0]];
        row += r->unk2F[5];
        v.x = row->x;
        v.y = row->y;
        v.z = row->z;
        write_record_position_flag(r, &v.x, 0);
    } else {
        w->published = 0;
    }
    return 0;
}

/* The same, but only the first time the entry is enabled, and without clearing the mark. */
s32 publish_fixed_scenario_spawn_xyz_once_when_work_substate_zero(EnemySet *r, SpawnWork *w) {
    Vec3 v;
    SpawnRow *row;

    if (w->published == 0 && r->unk2E) {
        w->published = 1;
        row = D_006D7270[D_003065AA[0]];
        row += r->unk2F[5];
        v.x = row->x;
        v.y = row->y;
        v.z = row->z;
        write_record_position_flag(r, &v.x, 0);
    }
    return 0;
}

/* For two motions, sets the collision flag and descriptor update the actor needs, using values that depend on its
   action. */
void route_variant_e_motion_specific_callback_parameters_candidate(Thing *o) {
    switch ((u16)o->layers[0].frame) {
    case 0xC8:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x36, o, 0, 0x2A);
        break;
    case 0x82:
        if (o->act[0] == 7 || o->act[0] == 8) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x44, o, 0, 0x3D);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x44, o, 0, 0x2B);
        }
        break;
    }
}

#pragma push

#pragma optimization_level 4

/* Sets up the first grid from the room's file: copies its header, empties the objects' triangles and turns the cells'
   offsets into pointers. */
void initialize_and_relocate_collision_grid(CollFile *f) {
    u8 *base = (u8 *)&f->unk8;
    u32 y;
    u32 x;
    s32 k;
    s32 **c;

    D_003938A8.g[0].unk0 = f->unk8;
    D_003938A8.g[0].unk4 = f->unkC;
    D_003938A8.g[0].ny = f->ny;
    D_003938A8.g[0].nx = f->nx;
    D_003938A8.g[0].unk10 = f->unk18;
    D_003938A8.g[0].unk14 = f->unk1C;
    D_003938A8.g[0].cells = (s32 **)(base + f->cells);
    D_003938A8.g[0].list = base + f->list;
    D_003938A8.unk40[0] = 0;
    func_005E8600();
    for (y = 0; y < ((CollFile *)(base - 8))->ny; y++) {
        for (x = 0; x < ((CollFile *)(base - 8))->nx; x++) {
            c = &D_003938A8.g[0].cells[x + y * ((CollFile *)(base - 8))->nx];
            *c = (s32 *)((u8 *)*c + (s32)base);
            for (k = 0; (*c)[k] != -1; k++) {
                (*c)[k] += (s32)D_003938A8.g[0].list;
            }
        }
    }
}

#pragma pop

#pragma push

#pragma optimization_level 4

/* Sets up the second grid the same way, without emptying the objects' triangles. */
void initialize_and_relocate_floor_grid_b(CollFile *f) {
    u8 *base = (u8 *)&f->unk8;
    u32 y;
    u32 x;
    s32 k;
    s32 **c;

    D_003938A8.g[1].unk0 = f->unk8;
    D_003938A8.g[1].unk4 = f->unkC;
    D_003938A8.g[1].ny = f->ny;
    D_003938A8.g[1].nx = f->nx;
    D_003938A8.g[1].unk10 = f->unk18;
    D_003938A8.g[1].unk14 = f->unk1C;
    D_003938A8.g[1].cells = (s32 **)(base + f->cells);
    D_003938A8.g[1].list = base + f->list;
    D_003938A8.unk40[1] = 0;
    for (y = 0; y < ((CollFile *)(base - 8))->ny; y++) {
        for (x = 0; x < ((CollFile *)(base - 8))->nx; x++) {
            c = &D_003938A8.g[1].cells[x + y * ((CollFile *)(base - 8))->nx];
            *c = (s32 *)((u8 *)*c + (s32)base);
            for (k = 0; (*c)[k] != -1; k++) {
                (*c)[k] += (s32)D_003938A8.g[1].list;
            }
        }
    }
}

#pragma pop

/* Looks up one 0x14-byte entry in the room's enemy respawn point file (.epp): the table is rows of (room, variant, offset) ending at 0xFF. */
u8 *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot) {
    RecordRow *row;
    u8 *base = (u8 *)D_0030663C[0];

    for (row = (RecordRow *)base; row->key1 != 0xFF; row++) {
        if (row->key1 == a && row->key2 == b) {
            u8 *p = base + row->offset;
            p += slot * 20;
            return p;
        }
    }
    return NULL;
}

s32 route_two_item_record_types_to_b6_or_b8_actor_command_candidate(DrawObjFull *o, u8 id) {
    switch (D_003967D0[id].unk6) {
    case 0x193:
        set_actor_action_one_secondary_b6_snapshot_and_publish_selector_1(o, id);
        break;
    case 0x3201:
        set_actor_action_one_secondary_b8_snapshot_and_publish_selector_1(o, id);
        break;
    default:
        return 0;
    }
    return 1;
}

/* Starts the animation of switch n (from 0xC, by its zone's direction; 0x18 or 0x19 for types 1 and 3). */
void start_switch_anim_c(u8 n) {
    SwitchSlot *e;
    SwitchZoneView *z;
    u8 model;
    u8 type;
    u8 base;
    u8 dir;
    u8 *a;

    e = (SwitchSlot *)(D_00470090 + n * 0x60 + VER(0x4730, 0x4F40));
    z = Zone_FindDoor(n);
    if (z == NULL) {
        return;
    }
    switch (z->kind) {
    case 0:
        model = z->model0;
        base = D_0023A8F0[z->base0];
        dir = z->dir;
        type = z->type0;
        break;
    case 2:
        model = z->model2;
        base = D_0023A8F0[z->base2];
        dir = z->dir;
        type = z->type2;
        break;
    }
    switch (type) {
    case 0:
        e->anim = base + (dir * 2 + 0xC);
        break;
    case 1:
        e->anim = 0x18;
        break;
    case 3:
        e->anim = 0x19;
        break;
    }
    bind_model_slot_to_external_pose_and_copy_current_pose(model, &e->mtx);
    e->model = model;
    e->state = 1;
    e->unk4 = 1;
    a = D_006ED840[e->anim];
    e->step = 0;
    e->unkA = a[e->step];
    e->step++;
    e->unk1 = D_006ED780[a[e->step]][0];
    e->unk9 = a[e->step] << 2;
}

/* Starts the animation of switch n (from 0x1D, by its zone's direction; 0x21 or 0x22 for types 1 and 3). */
void start_switch_anim_1d(u8 n) {
    SwitchSlot *e;
    SwitchZoneView *z;
    u8 model;
    u8 type;
    u8 base;
    u8 dir;
    u8 *a;

    e = (SwitchSlot *)(D_00470090 + n * 0x60 + VER(0x4730, 0x4F40));
    z = Zone_FindDoor(n);
    if (z == NULL) {
        return;
    }
    switch (z->kind) {
    case 0:
        model = z->model0;
        base = D_0023A8F0[z->base0];
        dir = z->dir;
        type = z->type0;
        break;
    case 2:
        model = z->model2;
        base = D_0023A8F0[z->base2];
        dir = z->dir;
        type = z->type2;
        break;
    }
    switch (type) {
    case 0:
        e->anim = base + (dir * 2 + 0x1D);
        break;
    case 1:
        e->anim = 0x21;
        break;
    case 3:
        e->anim = 0x22;
        break;
    }
    bind_model_slot_to_external_pose_and_copy_current_pose(model, &e->mtx);
    e->model = model;
    e->state = 1;
    e->unk4 = 1;
    a = D_006ED840[e->anim];
    e->step = 0;
    e->unkA = a[e->step];
    e->step++;
    e->unk1 = D_006ED780[a[e->step]][0];
    e->unk9 = a[e->step] << 2;
}

/* Plays a sound at a position: its number is the scenario's byte for the slot, with the extra bits added. */
void request_position_sound_with_scenario_slot_byte_or_event_half_candidate(f32 *pos, u8 slot, u16 extra) {
    request_bank1_sound_at_pos(pos, extra | D_006FC680[D_003065AA[0]][slot]);
}

/* Takes an enemy set off its route and tells the other players. */
void clear_record_route_cursor_and_publish_ff_candidate(EnemySet *rec) {
    rec->unk3B[5] = 0xFF;
    write_record40_and_optionally_send_type39_event_candidate(rec, rec->unk3B[5]);
}

/* Starts an enemy set on its route: finds its room in the route, picks its first point and publishes its position. */
void initialize_record_route_from_integer_xyz(EnemySet *rec, RouteEdgeWork *w) {
    f32 pos[3];
    s8 tri[3];
    s8 *seq;
    s8 at;
    s8 *p1;
    s8 *p2;

    if ((seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(rec)) == NULL) {
        clear_record_route_cursor_and_publish_ff_candidate(rec);
        return;
    }
    at = find_signed_byte((s8)rec->room, seq);
    if (at < 0) {
        clear_record_route_cursor_and_publish_ff_candidate(rec);
        return;
    }
    build_previous_current_next_route_node(rec, seq, (s8)rec->unk3B[5], tri);
    p1 = &tri[1];
    if (rec->room == *p1) {
        at = (s8)rec->unk3B[5];
    }
    build_previous_current_next_route_node(rec, seq, at, tri);
    p2 = &tri[2];
    pos[0] = rec->pos[0];
    pos[1] = rec->pos[1];
    pos[2] = rec->pos[2];
    w->unk10 = find_nearest_route_point_index_for_neighbor_filters_candidate(pos, *p1, *p2, tri[0]);
    w->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, *p1, *p2, tri[0],
                                                                                      (s8)w->unk10);
    seed_record_route_work_timer(rec, (u8 *)w);
    write_record_position_flags(rec, pos, 0, (u8)at);
    w->unk18 = 0;
}

#ifndef VERSION_F2
/* Runs a crow/variant-E enemy's per-frame hit, floor-height, action table, displacement, and sync steps. */
void Room_StepVariantEActor(Thing *actor) {
    VariantEActor *o = (VariantEActor *)actor;
    u8 attr;
    f32 down[3];

    o->prevPos = o->pos;
    o->prevRot = o->rot;
    o->moveFlags = 0;
    o->skipMove = 0;
    o->noHit = 0;
    o->syncCode = 0;
    if (o->subFlag != 0) {
        o->moveFlags |= 0x21;
    }
    Thing_UpdateTargetRelation(actor, o->target);
    decrement_actor_c2e_timer(actor);
    if (o->hitPending != 0 && Crow_TakeHit(actor) != 0) {
        initialize_variant_e_transition_counters_candidate(actor);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(actor, 2);
    }
    o->savedRoomByte = o->roomByte;
    down[1] = -1000.0f;
    down[0] = 0.0f;
    down[2] = 0.0f;
    func_003404F0(down, down, &o->pos.x);
    if (Coll_IsLineBlocked(&o->pos.x, down, 0xFF, 0x81) == 1) {
        o->floorY = Coll_GetFloorHeight(&o->pos.x, &attr, 0xFF);
    }
    if (o->hp <= 0) {
        o->varFlags |= 0x201;
    } else {
        o->varFlags &= ~1;
        o->varFlags &= ~0x200;
    }
    o->varFlags &= ~8;
    o->varFlags |= 0x40;
    D_006D7F90[o->act0](actor);
    set_variant_e_flags(actor);
    if (o->skipMove == 0) {
        build_rotated_actor_displacement_candidate_0062CA30((DrawObjFull *)actor);
    }
    enqueue_work_pointer_with_tags2_7(actor);
    func_00577870(actor, D_006D7F78, o->nodeWork);
    apply_variant_e_deltas((DrawObjFull *)actor);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(actor, o->syncCode);
}
#endif
