/* FILE 2 ONLY | game > rooms > rooms_f2.c */
/* Rooms. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "room.h"
#include "enemy.h"
#include "effect.h"
#include "job.h"
#include "options.h"
#include "message.h"
#include "actor_f2.h"
#include "ver.h"
#include "actord.h"
#include "rwork.h"
#include "sce.h"

void tick_actor_variant_local_z_curve_matrix_task_and_cleanup_candidate_00692020(void *e);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, void *m);

extern u8 D_003AEF50[];
extern u8 D_3B3394[];     /* D_003AEF50 + 0x1C4; 0x198 bytes an entry */
extern f32 D_007177D0[];
extern f32 D_007177D4[];

extern void (*D_00717900[])(Thing *t);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

extern u8 D_0071A000[];
s32 is_session_submode_1_or_2();
void encode_float_xyz(f32 *xyz, u8 *out, s32 a, u8 *b);

extern u8 D_003FFCA0[][0xDB0];
s8 sample_first_route_point_with_unrestricted_following_node_candidate(f32 *out, s8 node, s8 scen);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
/* File 2's copy of apply_record_state_to_entity_when_record_room_matches_candidate, not yet named there. */
void func_0057D4E0(Thing *entity, EnemySet *rec);
extern s8 D_0070E650[];
s8 *find_route_graph_node_list_by_signed_id_candidate(s8 id, s8 *tbl);
s32 Char_DoZoneAction(ActorD *a, u8 b);
void Char_SaveStart(ActorD *a);
void Char_StartMotion(ActorD *a, s16 id, f32 x, f32 y);
void Char_TouchZones(ActorD *a, u8 what, s32 kind);
void activate_actor_animation_track_banks(ActorD *a);
void serialize_actor_state_message_candidate(ActorD *a, s32 x);
s32 Bone_InitTree(void *bones, s32 skel, s32 unused, s32 mode);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);

typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;
extern ThingSpeed D_006F4DC0[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void route_actor_authority_to_alternate_control_bank_or_local_default_candidate(Thing *t);

extern s16 D_0073E700[];

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    s16 timer;
    u8 pad14[2];
    s16 unk16;
} PlaceView;
s8 *lookup_record_route_sequence_for_type_bank_and_selector_candidate(u8 *rec);
s8 find_signed_byte(s8 room, s8 *list);
void build_previous_current_next_route_node(u8 *o, s8 *ring, s8 at, s8 *out);
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 n);
s8 find_nearest_route_point_index_for_neighbor_filters_candidate(f32 *pos, s8 to, s8 a, s8 b);
s8 sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(f32 *pos, s8 to, s8 a, s8 b, s32 c);
void write_record_pose_dirty(u8 *rec, f32 *pos, s16 yaw, u8 flags, u8 c);

/* The retry timer of a record walking along a route. */
typedef struct {
    u8 pad0[0x12];
    s16 wait; /* 0x12 */
} WaitView;

/* The route node a walking record stands on. */
typedef struct {
    u8 pad0[0x22];
    s8 node; /* 0x22 */
} NodeView;

s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 from, s8 to, s8 *next);
s32 test_route_edge_bit_in_node_halfword_offset_six_candidate(u16 row, u8 bit);
s32 test_route_edge_bit_in_node_halfword_offset_zero_candidate(u16 row, u8 bit);
s16 read_record_type_route_wait_parameter_candidate(void *e);

s32 initialize_record_route_work_phase_from_flags_candidate(void *a, void *b);
s32 func_006B2460(void *a, void *b);

extern u8 D_00750EE0[];
extern u8 D_00750F10[];
extern u8 D_00750F30[];
extern u8 D_00750F50[];
void func_005AAE20(u8 *p);

/* For a player (type 0), starts a task that moves room model `model`; b is stored as the task's byte 4. */
void func_005432F0(u8 *o, u8 model, u8 b) {
    u8 *e;

    if (o[2] == 0 &&
        (e = create_callback_task(
             0, tick_actor_variant_local_z_curve_matrix_task_and_cleanup_candidate_00692020)) != NULL) {
        bind_model_slot_to_external_pose_and_copy_current_pose(model, e + 0x30);
        e[6] = model;
        e[4] = b;
        FIELD(e, u8 *, 0x28) = o;
    }
}

/* Moves the room to the x and z that D_007177D0 gives for the halfword of the current D_003AEF50 entry, or back to 0
   when that is 12 or more. */
void func_005596B0(void) {
    u32 k = *(u16 *)(D_3B3394 + D_003AEF50[3] * 0x198);

    if (k < 0xC) {
        D_00470090.offset[0] = D_007177D0[k * 2];
        D_00470090.offset[2] = D_007177D4[k * 2];
    } else {
        D_00470090.offset[0] = 0.0f;
        D_00470090.offset[2] = 0.0f;
    }
}

/* Runs the handler for an enemy's action and passes its event on; an enemy that has been hit goes to action 2 first
   when this machine owns the room. */
void func_0055B250(Thing *t) {
    t->unk54A = 0x17;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) != 0 && t->unk13F != 0) {
        t->act[0] = 2;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unk32 = 0xFF;
    }
    D_00717900[t->act[0]](t);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}

/* Moves an enemy's set entry to a room and sends where it is (kind 0x33) to the other players; then refreshes the
   thing the entry is linked to. */
void send_type33_record_position_event_and_refresh_linked_entity_candidate(EnemySet *rec, s32 room, s32 kind) {
    f32 pos[3];
    u8 spare;

    if (is_session_submode_1_or_2() != 0 && rec->unk2B != 1) {
        if (sample_first_route_point_with_unrestricted_following_node_candidate(pos, room, rec->room) < 0) {
            pos[0] = rec->pos[0];
            pos[1] = rec->pos[1];
            pos[2] = rec->pos[2];
        }
        D_0071A000[0] = 0x33;
        D_0071A000[1] = 0xE;
        D_0071A000[3] = rec->index;
        spare = 0;
        D_0071A000[4] = room;
        D_0071A000[5] = kind;
        encode_float_xyz(pos, &D_0071A000[6], 0, &spare);
        func_001AF000(8, D_0071A000, 0, 4);
        rec->pos[0] = pos[0];
        rec->pos[1] = pos[1];
        rec->pos[2] = pos[2];
        rec->room = room;
        rec->unk23[1] = kind;
        rec->unk39 = 0;
        if (rec->obj != 0xFF) {
            func_0057D4E0((Thing *)D_003FFCA0[rec->obj], rec);
        }
    }
}

/* Searches the scenario's route graph depth first from room `from` to room `to`; D_0070E650 holds the rooms on the way,
   so none is entered twice. Returns the room to go to next and puts the door to use plus one in *steps, which stays 0
   while nothing is found. */
s8 func_005CCF30(s8 from, s8 to, s8 *tbl, s32 depth, s32 *steps) {
    s32 i;
    s8 *p;

    for (i = 0; i < depth; i++) {
        if (D_0070E650[i] == from) {
            return -1;
        }
    }
    if (depth >= 0x80) {
        return -1;
    }
    D_0070E650[depth] = from;
    if ((p = find_route_graph_node_list_by_signed_id_candidate(from, tbl)) != NULL) {
        for (; p[0] != -1 && *steps == 0; p += 3) {
            if (to == p[0]) {
                *steps = p[1] + 1;
            } else if (depth + 1 < 0x80) {
                func_005CCF30(p[0], to, tbl, depth + 1, steps);
            }
        }
        if (*steps != 0) {
            *steps = p[-1] + 1;
            return p[-3];
        }
    }
    return -1;
}

/* Action-phase handler: a zone action sends state message 3 and returns 1. A partner touches the zones and moves to
   phase 1 (unless bit 0 of the word at 0x4912B8 is set). For a player, button flag 0x10 restarts action 1 with motion
   0x2050 and flag 0x20 touches the zones and moves to phase 1. */
s32 handle_zone_action_phase(ActorD *a) {
    if (Char_DoZoneAction(a, 0) != 0) {
        serialize_actor_state_message_candidate(a, 3);
        return 1;
    }
    if (a->unkBB4 != 0) {
        if (*(s32 *)0x4912B8 & 1) {
            return 0;
        }
        a->unkC92 = a->unkC8F;
        Char_TouchZones(a, 1, 6);
        a->act[2] = 1;
        return 1;
    }
    if (a->unkF88 & 0x10) {
        a->unk54B = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        return 1;
    }
    if (a->unkF88 & 0x20) {
        a->unkC92 = a->unkC8F;
        Char_TouchZones(a, 1, 6);
        a->act[2] = 1;
    }
    return 0;
}

/* Builds a bone tree from a skeleton, with scale type 2. */
s32 func_00610380(void *bones, s32 skel) {
    return Bone_InitTree(bones, skel, 0, 2);
}

/* Builds a bone tree from a skeleton, with scale type 1. */
s32 func_00610390(void *bones, s32 handle, s32 unused) {
    return Bone_InitTree(bones, handle, unused, 1);
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action. */
s32 func_00620120(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* Counts down the actor's wait and routes it on; ticks its animation at its profile's speed. */
void func_00675B50(Thing *t) {
    if (--FIELD(t, s16, 0xC) < 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
}

/* Returns the table entry for a record's third byte. */
s16 func_006B20F0(u8 *a) {
    return D_0073E700[a[2]];
}

/* Finds the record's node in its route sequence, takes the relocation descriptor for its room as the place
   position, picks the nearest route point and a jittered endpoint into the place, sets the wait counter (0x3C * 30)
   and writes the pose. */
void initialize_record_route(u8 *rec, PlaceView *place) {
    s8 node[3];
    f32 pos[3];
    s8 *seq;
    s8 at;
    RelocRecord *r;

    if ((seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(rec)) != NULL) {
        at = find_signed_byte(rec[0x22], seq);
        if (at >= 0) {
            build_previous_current_next_route_node(rec, seq, at, node);
            r = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(rec[0x22], D_0048AEB0[rec[0x22]],
                                                                                   rec[0x38]);
            if (r != NULL) {
                pos[0] = r->pos[0];
                pos[1] = r->pos[1];
                pos[2] = r->pos[2];
                place->unk10 = find_nearest_route_point_index_for_neighbor_filters_candidate(
                    pos, node[1], node[2], node[0]);
                place->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(
                    pos, node[1], node[2], node[0], (s8)place->unk10);
                place->timer = *(s16 *)(rec + 0x3C) * 30;
                rec[0x45] &= 0xFC;
                write_record_pose_dirty(rec, pos, *(s16 *)(rec + 0x1E), rec[0x45], (u8)at);
            }
        }
    }
}

/* The gate of a record walking along a route: counts its retry timer down and, when it runs out, answers 1 (go on),
   or -1 and reloads the timer when the next edge is blocked. */
s32 poll_route_edge_gate(NodeView *rec, WaitView *t, s8 to) {
    s32 r = 0;
    s8 next;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(rec->node, to, &next) < 0) {
        return 0;
    }
    if (--t->wait <= 0) {
        if (next < 0x10 && (test_route_edge_bit_in_node_halfword_offset_six_candidate((u8)rec->node, next) != 0 ||
                            test_route_edge_bit_in_node_halfword_offset_zero_candidate((u8)rec->node, next) != 0)) {
            t->wait = read_record_type_route_wait_parameter_candidate(rec);
            r = -1;
        } else {
            r = 1;
        }
    }
    return r;
}

/* Sets up a record's route for step 0: the usual way for variant 0, func_006B2460 for variant 1. Returns its result, 0
   for any other step or variant. */
s32 func_0070AD40(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = initialize_record_route_work_phase_from_flags_candidate(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = func_006B2460(a, b);
            break;
        }
    }
    return r;
}

/* Sets up a record's route for step 0: the usual way for variant 0, func_006B2460 for variant 1. Returns its result, 0
   for any other step or variant. */
s32 func_0070ADD0(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = initialize_record_route_work_phase_from_flags_candidate(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = func_006B2460(a, b);
            break;
        }
    }
    return r;
}

/* By the room, sets up its light table and runs the actor's next step. */
void func_007136C0(Thing *t) {
    switch (D_00306590.unk1C) {
    case 0x19:
        func_005AAE20(D_00750EE0);
        break;
    case 0x1D:
        func_005AAE20(D_00750F10);
        break;
    case 0x1F:
        func_005AAE20(D_00750F30);
        break;
    case 0x20:
        func_005AAE20(D_00750F50);
        break;
    }
    func_005436F0(t);
}
