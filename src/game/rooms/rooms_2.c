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

extern CollGrids gCollGrids;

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
s8 Route_FindNearestLinkPoint(f32 *pos, s8 to, s8 a, s8 b);
s8 sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(f32 *pos, s8 to, s8 a, s8 b, s32 c);
void seed_record_route_work_timer(EnemySet *rec, u8 *place);
void write_record_position_flags(EnemySet *rec, f32 *pos, s32 a, s32 b);

#ifndef VERSION_F2
u32 D_006D7230[16] = {
    0x000022CFU, 0x00000000U, 0x00003216U, 0x000022CFU, 0x00000000U, 0x00003216U, 0x000022CFU, 0x00000000U,
    0x00003216U, 0x000022CFU, 0x00000000U, 0x00003218U, 0x000022CFU, 0x00000000U, 0x00003218U, 0x00000000U,
};

SpawnRow *D_006D7270[48] = {
    (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230,
    (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230,
    (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230,
    (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230,
    (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230,
    (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230,
    (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230,
    (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230,
    (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230,
    (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230,
    (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230,
    (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230, (SpawnRow *)D_006D7230,
};

u8 D_006FC630[16] = {
    8, 16, 255, 255, 255, 255, 255, 255, 255, 255, 0, 0, 0, 0, 0, 0,
};

u8 D_006FC640[16] = {
    8, 16, 255, 255, 255, 255, 255, 255, 255, 255, 0, 0, 0, 0, 0, 0,
};

u8 D_006FC650[16] = {
    8, 16, 255, 255, 24, 32, 48, 255, 255, 255, 0, 0, 0, 0, 0, 0,
};

u8 D_006FC660[16] = {
    255, 16, 8, 24, 255, 255, 255, 255, 255, 255, 0, 0, 0, 0, 0, 0,
};

u8 D_006FC670[16] = {
    8, 16, 40, 255, 255, 255, 255, 24, 32, 48, 0, 0, 0, 0, 0, 0,
};

u8 * D_006FC680[42] = {
    D_006FC630, D_006FC630, D_006FC640, D_006FC630, D_006FC630, D_006FC630,
    D_006FC630, D_006FC630, D_006FC630, D_006FC630, D_006FC630, D_006FC630,
    D_006FC630, D_006FC630, D_006FC630, D_006FC630, D_006FC630, D_006FC630,
    D_006FC630, D_006FC630, D_006FC630, D_006FC630, D_006FC630, D_006FC630,
    D_006FC630, D_006FC630, D_006FC630, D_006FC630, D_006FC650, D_006FC630,
    D_006FC630, D_006FC630, D_006FC630, D_006FC630, D_006FC630, D_006FC660,
    D_006FC630, D_006FC630, D_006FC630, D_006FC630, D_006FC630, D_006FC670,
};
#endif

#ifdef VERSION_F2
u8 D_0073CFD0[16] = {
    8, 16, 24, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0,
};

u8 D_0073CFE0[16] = {
    8, 16, 40, 255, 255, 255, 255, 24, 32, 48, 255, 255, 255, 255, 255, 0,
};

u8 D_0073CFF0[16] = {
    8, 16, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0,
};

u8 D_0073D000[16] = {
    8, 16, 40, 255, 255, 255, 255, 56, 255, 255, 48, 255, 255, 24, 32, 0,
};

u8 D_0073D010[16] = {
    8, 16, 40, 255, 255, 255, 255, 255, 255, 255, 24, 32, 48, 56, 255, 0,
};

u8 * D_006FC680[42] = {
    D_0073D010, D_0073D010, D_0073D010, D_0073D010, D_0073D010, D_0073D010,
    D_0073CFD0, D_0073D010, D_0073D010, D_0073D010, D_0073D010, D_0073D010,
    D_0073D010, D_0073D010, D_0073D010, D_0073CFE0, D_0073D010, D_0073D010,
    D_0073D010, D_0073D010, D_0073D010, D_0073D010, D_0073D010, D_0073D010,
    D_0073D010, D_0073D010, D_0073CFF0, D_0073D000, D_0073D010, D_0073D000,
    D_0073D000, D_0073D010, D_0073D010, D_0073D010, D_0073D010, D_0073D010,
    D_0073D010, D_0073D010, D_0073D010, D_0073D010, D_0073D010, D_0073D010,
};
#endif

/* Picks the next step (o's byte 0x18) for an enemy set entry that is not enabled (8), marked by bits 1 and 2 of 0x45
   (0x14 to 0x16) or free to walk (its route is set, and step 0xA when D_0048BF88 is set); returns 0.
   File 1 only. */
s32 choose_record_interaction_substate_or_prepare_route_relocation(EnemySet *rec, u8 *o) {
    if (rec->released == 0) {
        o[0x18] = 8;
    } else if (rec->dead & 1) {
        if (test_record_byte44_equals_one(rec)) {
            o[0x18] = 0x14;
        } else {
            o[0x18] = 0x15;
        }
    } else if (rec->dead & 2) {
        o[0x18] = 0x16;
    } else {
        prepare_route_cursor(rec, o, 0);
        if (D_0048BF88[0] != 0) {
            o[0x18] = 0xA;
        }
    }
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_005A1250(void) {
    return 0;
}

/* Writes the scenario's fixed position for an enemy set entry (by its byte 0x34) into it when the entry is enabled
   (byte 0x2E), and marks in w whether it did; returns 0.
   File 1 only. */
s32 publish_fixed_scenario_spawn_xyz_when_record_gate_is_set(EnemySet *r, SpawnWork *w) {
    Vec3 v;
    SpawnRow *row;

    if (r->released) {
        w->published = 1;
        row = D_006D7270[gOptionsScenario[0]];
        row += r->params[5];
        v.x = row->x;
        v.y = row->y;
        v.z = row->z;
        write_record_position_flag(r, &v.x, 0);
    } else {
        w->published = 0;
    }
    return 0;
}

/* The same, but only the first time the entry is enabled, and without clearing the mark.
   File 1 only. */
s32 publish_fixed_scenario_spawn_xyz_once_when_work_substate_zero(EnemySet *r, SpawnWork *w) {
    Vec3 v;
    SpawnRow *row;

    if (w->published == 0 && r->released) {
        w->published = 1;
        row = D_006D7270[gOptionsScenario[0]];
        row += r->params[5];
        v.x = row->x;
        v.y = row->y;
        v.z = row->z;
        write_record_position_flag(r, &v.x, 0);
    }
    return 0;
}

/* For two motions, sets the collision flag and descriptor update the actor needs, using values that depend on its
   action.
   File 1 only. */
void route_variant_e_motion_specific_callback_parameters_candidate(Thing *o) {
    switch ((u16)o->layers[0].motion) {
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
   offsets into pointers.
   Both games. */
void initialize_and_relocate_collision_grid(CollFile *f) {
    u8 *base = (u8 *)&f->unk8;
    u32 y;
    u32 x;
    s32 k;
    s32 **c;

    gCollGrids.g[0].unk0 = f->unk8;
    gCollGrids.g[0].unk4 = f->unkC;
    gCollGrids.g[0].ny = f->ny;
    gCollGrids.g[0].nx = f->nx;
    gCollGrids.g[0].unk10 = f->unk18;
    gCollGrids.g[0].unk14 = f->unk1C;
    gCollGrids.g[0].cells = (s32 **)(base + f->cells);
    gCollGrids.g[0].list = base + f->list;
    gCollGrids.unk40[0] = 0;
    func_005E8600();
    for (y = 0; y < ((CollFile *)(base - 8))->ny; y++) {
        for (x = 0; x < ((CollFile *)(base - 8))->nx; x++) {
            c = &gCollGrids.g[0].cells[x + y * ((CollFile *)(base - 8))->nx];
            *c = (s32 *)((u8 *)*c + (s32)base);
            for (k = 0; (*c)[k] != -1; k++) {
                (*c)[k] += (s32)gCollGrids.g[0].list;
            }
        }
    }
}

#pragma pop

#pragma push

#pragma optimization_level 4

/* Sets up the second grid the same way, without emptying the objects' triangles.
   Both games. */
void initialize_and_relocate_floor_grid_b(CollFile *f) {
    u8 *base = (u8 *)&f->unk8;
    u32 y;
    u32 x;
    s32 k;
    s32 **c;

    gCollGrids.g[1].unk0 = f->unk8;
    gCollGrids.g[1].unk4 = f->unkC;
    gCollGrids.g[1].ny = f->ny;
    gCollGrids.g[1].nx = f->nx;
    gCollGrids.g[1].unk10 = f->unk18;
    gCollGrids.g[1].unk14 = f->unk1C;
    gCollGrids.g[1].cells = (s32 **)(base + f->cells);
    gCollGrids.g[1].list = base + f->list;
    gCollGrids.unk40[1] = 0;
    for (y = 0; y < ((CollFile *)(base - 8))->ny; y++) {
        for (x = 0; x < ((CollFile *)(base - 8))->nx; x++) {
            c = &gCollGrids.g[1].cells[x + y * ((CollFile *)(base - 8))->nx];
            *c = (s32 *)((u8 *)*c + (s32)base);
            for (k = 0; (*c)[k] != -1; k++) {
                (*c)[k] += (s32)gCollGrids.g[1].list;
            }
        }
    }
}

#pragma pop

/* Looks up one 0x14-byte entry in the room's enemy respawn point file (.epp): the table is rows of (room, variant, offset) ending at 0xFF.
   Both games. */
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

/* File 1 only. */
s32 route_two_item_record_types_to_b6_or_b8_actor_command_candidate(DrawObjFull *o, u8 id) {
    switch (gRoomItems[id].itemId) {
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

/* Starts the animation of switch n (from 0xC, by its zone's direction; 0x18 or 0x19 for types 1 and 3).
   Both games. */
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

/* Starts the animation of switch n (from 0x1D, by its zone's direction; 0x21 or 0x22 for types 1 and 3).
   Both games. */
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

/* Plays a sound at a position: its number is the scenario's byte for the slot, with the extra bits added.
   Both games. */
void request_position_sound_with_scenario_slot_byte_or_event_half_candidate(f32 *pos, u8 slot, u16 extra) {
    request_bank1_sound_at_pos(pos, extra | D_006FC680[gOptionsScenario[0]][slot]);
}

/* Takes an enemy set off its route and tells the other players.
   Both games. */
void clear_record_route_cursor_and_publish_ff_candidate(EnemySet *rec) {
    rec->unk3B[5] = 0xFF;
    write_record40_and_optionally_send_type39_event_candidate(rec, rec->unk3B[5]);
}

/* Starts an enemy set on its route: finds its room in the route, picks its first point and publishes its position.
   Both games. */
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
    w->unk10 = Route_FindNearestLinkPoint(pos, *p1, *p2, tri[0]);
    w->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, *p1, *p2, tri[0],
                                                                                      (s8)w->unk10);
    seed_record_route_work_timer(rec, (u8 *)w);
    write_record_position_flags(rec, pos, 0, (u8)at);
    w->unk18 = 0;
}

#ifdef VERSION_F1
s8 admit_route_node_progress_from_numeric_node_and_scenario_flag_mask(s8 node);
void EnemySet_MoveAndTell(EnemySet *rec, f32 *pos);
u8 lookup_route_point_progress_byte(void *w, s8 cur);
void write_record39_and_optionally_send(EnemySet *rec, u8 val);
s8 wait_for_route_edge_then_transition_or_return_blocked_with_type_wait(EnemySet *rec, void *w, s8 next);
s32 service_bidirectional_route_edge_auxiliary_updates_before_node_transition(EnemySet *rec, void *w, s8 next);
s32 test_record_route_flag(EnemySet *rec);
void start_enemy_set_route(EnemySet *rec, void *w);
void initialize_record_route_work(EnemySet *rec, void *w, s16 a, u8 b, s8 *nodes, u8 idx);
extern u8 gEnemySetTimer[];
extern u32 D_0048AD90[];

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
    s16 unk12;
    u8 pad14[2];
    s16 unk16;
    u8 unk18;
} RouteSubWork;

s32 service_record_route_substates_waits_point_progress_and_pose_transitions(void *arg0, RouteSubWork *w) {
    EnemySet *rec = arg0;
    s8 tri[3];
    f32 pos[3];
    s32 ret = 0;
    s8 *seq;
    s8 at;
    s8 *p1;
    u8 prog;

    if ((seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(rec)) == NULL) {
        return 0;
    }
    at = find_signed_byte((s8)rec->room, seq);
    if (at < 0) {
        return 0;
    }
    build_previous_current_next_route_node(rec, seq, at, tri);
    switch (w->unk18) {
    case 0:
        if (rec->released == 0) {
            w->unk18 = 8;
            break;
        }
        if (rec->dead & 1) {
            if (test_record_byte44_equals_one(rec)) {
                w->unk18 = 0x14;
            } else {
                w->unk18 = 0x15;
            }
            break;
        }
        if (rec->dead & 2) {
            w->unk18 = 0x16;
            break;
        }
        if (D_0048BF88[0] != 0) {
            w->unk18 = 0xA;
            break;
        }
        if (w->unk16 < 0) {
            return 0;
        }
        p1 = &tri[1];
        if (admit_route_node_progress_from_numeric_node_and_scenario_flag_mask(*p1)) {
            if (--w->unk12 <= 0) {
                w->unk12 = FIELD(rec, s16, 0x3C) * 30;
                if (w->unk16 == 0) {
                    w->unk10++;
                    w->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(
                        pos, *p1, tri[2], tri[0], (s8)w->unk10);
                    EnemySet_MoveAndTell(rec, pos);
                    prog = lookup_route_point_progress_byte(w, *p1);
                    if (rec->unk39 < prog) {
                        rec->unk39 = prog;
                        write_record39_and_optionally_send(rec, rec->unk39);
                    }
                } else {
                    w->unk18++;
                    w->unk12 = 0x96;
                }
            }
        }
        break;
    case 1:
        switch (wait_for_route_edge_then_transition_or_return_blocked_with_type_wait(rec, w, tri[2])) {
        case 1:
            ret = 1;
            if (tri[1] == 0xB) {
                if (!(D_0048AD90[0] & 0x1000) && !(D_0048AD90[0] & 0x2000)) {
                    EvFlag_PutAsOurs(0xC, 1);
                    EvFlag_PutAsOurs(0xD, 1);
                }
            }
            break;
        case -1:
            w->unk18++;
            break;
        }
        break;
    case 2:
        if (service_bidirectional_route_edge_auxiliary_updates_before_node_transition(rec, w, tri[2])) {
            ret = 1;
            if (tri[1] == 0xB) {
                if (!(D_0048AD90[0] & 0x1000) && !(D_0048AD90[0] & 0x2000)) {
                    EvFlag_PutAsOurs(0xC, 1);
                    EvFlag_PutAsOurs(0xD, 1);
                }
            }
        }
        break;
    case 8:
        if (rec->released != 0) {
            prepare_route_cursor(rec, (u8 *)w, 1);
        }
        break;
    case 0xA:
        if (D_0048BF88[0] == 0) {
            w->unk18 = 0;
        }
        break;
    case 0x14:
        if (test_record_route_flag(rec)) {
            w->unk18 = 0;
            start_enemy_set_route(rec, w);
        }
        break;
    case 0x15:
        if (gEnemySetTimer[rec->index] == 0xFF) {
            initialize_record_route_work(rec, w, rec->maxHp, 0, tri, at);
            w->unk18 = 0;
        }
        break;
    case 0x16:
        initialize_record_route_work(rec, w, rec->hp, rec->dead & ~2, tri, at);
        w->unk18 = 0;
        break;
    }
    return ret;
}

s8 poll_enemy_set_door_gate(EnemySet *rec, void *w, s8 next);
void advance_enemy_set_route(EnemySet *rec, void *w, s8 next, s8 *seq);
s32 poll_enemy_set_two_way_door(EnemySet *rec, void *w, s8 next);

s32 advance_record_route_work_phase_and_select_next_segment_candidate(void *arg0, RouteSubWork *w) {
    s8 tri[3];
    f32 pos[3];
    EnemySet *rec = arg0;
    s32 ret = 0;
    s8 *p2;
    s8 at;
    s8 *seq;

    if ((seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(rec)) == NULL) {
        return 0;
    }
    switch (w->unk18) {
    case 0:
        if (rec->released == 0) {
            w->unk18 = 8;
            break;
        }
        if (rec->dead & 1) {
            if (test_record_byte44_equals_one(rec)) {
                w->unk18 = 0x14;
            } else {
                w->unk18 = 0x15;
            }
            break;
        }
        if (rec->dead & 2) {
            w->unk18 = 0x16;
            break;
        }
        if (D_0048BF88[0] != 0) {
            w->unk18 = 0xA;
            break;
        }
        if (w->unk16 < 0) {
            return 0;
        }
        if (rec->routeNode == 0xFF) {
            return 0;
        }
        build_previous_current_next_route_node(rec, seq, (s8)rec->routeNode, tri);
        if (--w->unk12 <= 0) {
            seed_record_route_work_timer(rec, (u8 *)w);
            if (w->unk16 == 0) {
                w->unk10++;
                w->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(
                    pos, tri[1], tri[2], tri[0], (s8)w->unk10);
                EnemySet_MoveAndTell(rec, pos);
            } else {
                w->unk18++;
                w->unk12 = 0x5A;
            }
        }
        break;
    case 1:
        build_previous_current_next_route_node(rec, seq, (s8)rec->routeNode, tri);
        p2 = &tri[2];
        switch (poll_enemy_set_door_gate(rec, w, *p2)) {
        case 1:
            advance_enemy_set_route(rec, w, *p2, seq);
            w->unk18 = 0;
            ret = 1;
            break;
        case -1:
            w->unk18++;
            break;
        }
        break;
    case 2:
        build_previous_current_next_route_node(rec, seq, (s8)rec->routeNode, tri);
        p2 = &tri[2];
        if (poll_enemy_set_two_way_door(rec, w, *p2)) {
            advance_enemy_set_route(rec, w, *p2, seq);
            w->unk18 = 0;
            ret = 1;
        }
        break;
    case 8:
        if (rec->released != 0) {
            initialize_record_route_from_integer_xyz(rec, (RouteEdgeWork *)w);
        }
        break;
    case 0xA:
        if (D_0048BF88[0] == 0) {
            initialize_record_route_from_integer_xyz(rec, (RouteEdgeWork *)w);
        }
        break;
    case 0x14:
        if (test_record_route_flag(rec)) {
            w->unk18 = 0;
            start_enemy_set_route(rec, w);
        }
        break;
    case 0x15:
        if ((seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(rec)) == NULL) {
            return 0;
        }
        at = find_signed_byte((s8)rec->room, seq);
        if (at < 0) {
            return 0;
        }
        build_previous_current_next_route_node(rec, seq, (s8)rec->routeNode, tri);
        if (rec->room == tri[1]) {
            at = (s8)rec->routeNode;
        }
        build_previous_current_next_route_node(rec, seq, at, tri);
        if (gEnemySetTimer[rec->index] == 0xFF) {
            initialize_record_route_work(rec, w, rec->maxHp, 0, tri, at);
            w->unk18 = 0;
        }
        break;
    case 0x16:
        if ((seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(rec)) == NULL) {
            return 0;
        }
        at = find_signed_byte((s8)rec->room, seq);
        if (at < 0) {
            return 0;
        }
        build_previous_current_next_route_node(rec, seq, (s8)rec->routeNode, tri);
        if (rec->room == tri[1]) {
            at = (s8)rec->routeNode;
        }
        build_previous_current_next_route_node(rec, seq, at, tri);
        initialize_record_route_work(rec, w, rec->hp, rec->dead & ~2, tri, at);
        w->unk18 = 0;
        break;
    }
    return ret;
}
#endif
