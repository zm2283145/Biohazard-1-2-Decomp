/* FILE 1 ONLY | game > rooms > rooms_8_f1.c */
/* Rooms. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

typedef struct {
    u8 state;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} RelocRecord;
typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    s16 timer;
    u8 pad14[2];
    s16 unk16;
} PlaceView;
extern u8 D_0048AEB0[];
s8 *lookup_record_route_sequence_for_type_bank_and_selector_candidate(u8 *rec);
s8 find_signed_byte(s8 room, s8 *list);
void build_previous_current_next_route_node(u8 *o, s8 *ring, s8 at, s8 *out);
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 n);
s8 find_nearest_route_point_index_for_neighbor_filters_candidate(f32 *pos, s8 to, s8 a, s8 b);
s8 sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(f32 *pos, s8 to, s8 a, s8 b, s32 c);
void write_record_pose_dirty(u8 *rec, f32 *pos, s16 yaw, u8 flags, u8 c);
typedef struct {
    u8 pad[0x12];
    s16 timer;
} TimerView;
s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 from, s8 to, u8 *next);
s32 read_record_type_route_auxiliary_parameter_candidate(u8 *rec);
s16 read_record_type_route_wait_parameter_candidate(u8 *rec);
void apply_route_edge_auxiliary_value_and_serialize_type30_candidate(u8 node, u8 edge, s16 value);
s32 test_route_edge_bit_in_node_halfword_offset_six_candidate(u16 row, u8 bit);
s32 test_route_edge_bit_in_node_halfword_offset_zero_candidate(u16 row, u8 bit);

extern Vec3 D_006FD758;
extern Vec3 D_006FD7E0;

u16 random_number(s32 n);
void request_bank2_sound_remapped(Vec3 *pos, s32 a);
void func_005436F0(Thing *t);

typedef struct {
    u8 pad0[8];
    u8 step;
    u8 pad9[3];
    s16 timer;
} TaskView;

typedef struct {
    Vec3 v[2];
} PosPair;

typedef struct {
    s32 id[2];
} IdPair;

extern PosPair D_006FD7A0;
extern IdPair D_0023B188;

void reserve_room_sound_record(s32 id, s32 a, s16 b, f32 *pos);

extern PosPair D_006FD770;

/* Starts a record on its route: finds its node in the sequence, moves its position to the room's relocation point and
   on to a jittered route point, sets the wait to 30 times its value at 0x3C and writes the pose. */
void initialize_record_route(u8 *rec, PlaceView *place) {
    s8 node[3];
    f32 pos[3];
    s8 *seq;
    s8 at;
    s8 *p2;
    s8 *p1;
    RelocRecord *r;

    if ((seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(rec)) != NULL) {
        at = find_signed_byte(rec[0x22], seq);
        if (at >= 0) {
            build_previous_current_next_route_node(rec, seq, at, node);
            r = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(rec[0x22], D_0048AEB0[rec[0x22]],
                                                                                rec[0x38]);
            if (r != NULL) {
                /* match: p1 and p2 keep the nodes' addresses in registers; node[1] and node[2] do not. */
                p2 = &node[2];
                p1 = &node[1];
                pos[0] = r->pos[0];
                pos[1] = r->pos[1];
                pos[2] = r->pos[2];
                place->unk10 = find_nearest_route_point_index_for_neighbor_filters_candidate(pos, *p1, *p2, node[0]);
                place->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(
                    pos, *p1, *p2, node[0], (s8)place->unk10);
                place->timer = *(s16 *)(rec + 0x3C) * 30;
                rec[0x45] &= 0xFC;
                write_record_pose_dirty(rec, pos, *(s16 *)(rec + 0x1E), rec[0x45], at);
            }
        }
    }
}

/* Checks that the record's route has an edge to the target node in both directions; when the wait counter at +0x12
   runs out it reloads it and publishes the edge's auxiliary value on both ends; returns 1 when neither edge bit is
   set on the target node. */
s32 poll_record_bidirectional_route_edge(u8 *rec, TimerView *place, s8 to) {
    u8 edgeFwd;
    u8 edgeBack;
    s16 aux;
    u16 node;
    s32 r = 0;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(rec[0x22], to, &edgeFwd) < 0) {
        return 0;
    }
    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(to, rec[0x22], &edgeBack) < 0) {
        return 0;
    }
    if (--place->timer <= 0) {
        aux = read_record_type_route_auxiliary_parameter_candidate(rec);
        place->timer = read_record_type_route_wait_parameter_candidate(rec);
        apply_route_edge_auxiliary_value_and_serialize_type30_candidate(rec[0x22], edgeBack, aux);
        apply_route_edge_auxiliary_value_and_serialize_type30_candidate(to, edgeFwd, aux);
    }
    node = to;
    if (test_route_edge_bit_in_node_halfword_offset_six_candidate(to, edgeFwd) == 0 &&
        test_route_edge_bit_in_node_halfword_offset_zero_candidate(to, edgeFwd) == 0) {
        r = 1;
    }
    return r;
}

/* Every 30 frames plays one of two sounds at a fixed position. */
void task_request_fixed_scene_sound_2e(Thing *t) {
    TaskView *v = (TaskView *)t;
    Vec3 pos = D_006FD758;

    switch (v->step) {
    case 0:
        v->timer = 0;
        v->step++;
    case 1:
        if (v->timer == 0) {
            if (random_number(1) & 1) {
                request_bank2_sound_remapped(&pos, 0x2E);
            } else {
                request_bank2_sound_remapped(&pos, 0x2F);
            }
            v->timer = 0x1E;
        } else {
            v->timer--;
        }
        break;
    case 2:
        func_005436F0(t);
        break;
    }
}

/* Task step: plays the room sounds that go with the current flag and the actor's variant. */
void task_request_flag_variant_scene_sounds(Thing *t) {
    PosPair pos = D_006FD770;

    if (*(s32 *)0x48AD90 & 0x40000) {
        request_bank2_sound_remapped(NULL, 0x49);
    } else if (t->unk4 == 1) {
        reserve_room_sound_record(0x47, 0, 0, &pos.v[0].x);
    }
    if (t->unk4 == 2) {
        if (*(s32 *)0x48ADD0 & 0x80000) {
            reserve_room_sound_record(0x68, 0, 0, &pos.v[1].x);
        }
    }
    func_005436F0(t);
}

/* Reserves a room sound record for the actor's side (picked by its unk4 value) at that side's fixed position. */
void func_006A34B0(Thing *t) {
    PosPair pos = D_006FD7A0;
    IdPair ids = D_0023B188;

    reserve_room_sound_record(ids.id[t->unk4], 0, 0, &pos.v[t->unk4].x);
    func_005436F0(t);
}

/* Every 30 frames plays one of two sounds at a second fixed position. */
void task_request_second_fixed_scene_sound_2e(Thing *t) {
    TaskView *v = (TaskView *)t;
    Vec3 pos = D_006FD7E0;

    switch (v->step) {
    case 0:
        v->timer = 0;
        v->step++;
    case 1:
        if (v->timer == 0) {
            if (random_number(1) & 1) {
                request_bank2_sound_remapped(&pos, 0x2E);
            } else {
                request_bank2_sound_remapped(&pos, 0x2F);
            }
            v->timer = 0x1E;
        } else {
            v->timer--;
        }
        break;
    case 2:
        func_005436F0(t);
        break;
    }
}
