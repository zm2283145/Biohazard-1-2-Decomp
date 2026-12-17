/* BOTH GAMES | game > rooms > rooms_3.c */
/* Rooms. */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "model.h"
#include "route_packet.h"

/* Where an actor is going along a route. */
typedef struct RouteCursor {
    u8 unk0[0x10];
    s16 unk10;          /* 0x10: the route point nearest to its position */
    s16 unk12;          /* 0x12: frames to wait */
    u8 unk14[2];
    s16 unk16;          /* 0x16 */
    u8 unk18;           /* 0x18 */
} RouteCursor;
s8 find_nearest_route_point_index_for_neighbor_filters_candidate(f32 *pos, s8 to, s8 a, s8 b);
s8 sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(f32 *pos, s8 to, s8 a, s8 b, s32 c);
void write_record2a_and_optionally_send(EnemySet *rec, u8 value);
extern s8 D_006D71B0[];
extern s8 D_006D71C0[];
void write_record_position_flag(EnemySet *rec, f32 *pos, u8 value);

/* An enemy set's work on its way between rooms. */
typedef struct {
    u8 unk0[0x10];
    s16 unk10;          /* 0x10: the route point it starts from */
    s16 unk12;          /* 0x12: frames to the next try */
    u8 unk14[2];
    s16 unk16;          /* 0x16: the route point it goes to */
    u8 unk18;           /* 0x18 */
} RouteEdgeWork;
extern u32 D_0048AD94[];
s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 from, s8 to, s8 *next);
s32 test_route_edge_bit_in_node_halfword_offset_six_candidate(u16 row, u8 bit);
s32 test_route_edge_bit_in_node_halfword_offset_zero_candidate(u16 row, u8 bit);
s16 read_record_type_route_wait_parameter_candidate(void *e);
s32 write_actor_roster_status_selected_scenario_flag_candidate(s32 a, s32 b);
s8 sample_first_route_point_with_unrestricted_following_node_candidate(f32 *pos, s8 to, s8 from);
s32 read_record_type_route_auxiliary_parameter_candidate(EnemySet *e);
void apply_route_edge_auxiliary_value_and_serialize_type30_candidate(u8 id, u8 edge, s32 value);
s32 choose_record_interaction_substate_or_prepare_route_relocation(void *a, void *b);
s32 func_005A1250(void);
s32 publish_fixed_scenario_spawn_xyz_when_record_gate_is_set(void *a, void *b);
s32 initialize_record_route_work_phase_from_flags_candidate(void *a, void *b);
s32 service_record_route_substates_waits_point_progress_and_pose_transitions(void *a, void *b);
s32 advance_record_work_timer_then_latch_class_selected_flag_and_clear_active_byte(void *a, void *b);
s32 publish_fixed_scenario_spawn_xyz_once_when_work_substate_zero(void *a, void *b);
s32 advance_record_route_work_phase_and_select_next_segment_candidate(void *a, void *b);
extern u8 *D_006D71F0[];
extern u32 D_0048AD90[];
void EvFlag_PutAsOurs(s32 id, s32 on);

/* The room's switches (16 of 0x60 bytes at D_00470090 + 0x4730), each worked by a zone of
   kind 0 or 2 with its number. */
typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x01: (D_006ED780) */
    u8 unk2;
    u8 state;           /* 0x03: 2 running */
    u8 unk4;            /* 0x04 */
    u8 unk5;
    u8 model;           /* 0x06: its room model */
    u8 anim;            /* 0x07: D_006ED840 entry */
    u8 step;            /* 0x08: in the anim */
    u8 unk9;            /* 0x09 */
    u8 unkA;            /* 0x0A */
    u8 unkB;            /* 0x0B */
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E: in D_006ED8D0[unk9] */
    s16 ev;             /* 0x10: in D_006EDD70[unk9] (-1 done) */
    u8 unk12[0x20 - 0x12];
    Mat44 mtx;          /* 0x20 */
} RoomSwitch;

/* The zones' fields for switches (kinds 0 and 2). */
typedef struct {
    u8 unk0[0x30];
    u8 kind;            /* 0x30 */
    u8 unk31[0x40 - 0x31];
    s32 id;             /* 0x40 */
    u8 model2;          /* 0x44: (kind 2) */
    u8 unk45[3];
    s32 base2;          /* 0x48: (kind 2) D_0023A8F0 entry */
    u8 model0;          /* 0x4C: (kind 0) */
    u8 unk4D[0x54 - 0x4D];
    s32 base0;          /* 0x54: (kind 0) */
    u8 type2;           /* 0x58: (kind 2) */
    u8 unk59[0x60 - 0x59];
    u8 type0;           /* 0x60: (kind 0) */
    u8 unk61[0x71 - 0x61];
    u8 dir;             /* 0x71: (script op Scr_SetActorState) */
} SwitchZone;

#ifdef VERSION_F2
#define SWITCH(i) ((RoomSwitch *)(D_00470090 + (i) * 0x60 + 0x4F40))
#else
#ifdef VERSION_F2
#define SWITCH(i) ((RoomSwitch *)(D_00470090 + (i) * 0x60 + 0x4F40))
#else
#define SWITCH(i) ((RoomSwitch *)(D_00470090 + (i) * 0x60 + 0x4730))
#endif
#endif

/* The switches' keyframes (a value at a frame) and timed events. */
typedef struct {
    f32 v;
    s32 t;
} SwitchKey;

typedef struct {
    u16 a;
    s32 t;
} SwitchEv;

#define RPART(k) ((Mat44 *)(r + (k) * 0x40 + 0xB20))

/* The room's animated textures and such (D_00470090). */
extern u8 D_00470090[0x6D40];
extern u16 D_0048AFB4[][6];      /* (D_0048AFB0 column 2: the room's switches) */
extern u8 *D_006ED840[];        /* the switch animations */
extern u8 D_006ED780[][2];
extern u8 D_006ED800[];
extern SwitchKey *D_006ED8D0[];
extern SwitchEv *D_006EDD70[];
void *Zone_FindDoor(u8 id);
void evaluate_scene_slot_first_curve_segment_into_matrix_without_advancement_candidate(RoomSwitch *e, u8 *anim);
void tick_scene_slot_matrix_curve_and_scheduled_position_sound_candidate(u8 i);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void request_position_sound_with_scenario_slot_byte_or_event_half_candidate(f32 *pos, u8 a, u16 b);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, Mat44 *m);

/* Sets an entry's route cursor: the route point of its room nearest to its position, an end point sampled near it,
   and the wait (the halfword at 0x3C, in seconds). The position is then written with byte 0x2A cleared, or only that
   byte when publish is 0. */
void prepare_route_cursor(EnemySet *rec, RouteCursor *w, s32 publish) {
    f32 pos[3];
    s8 count;
    s8 from;

    count = D_006D71B0[rec->room];
    if (count > 0) {
        from = D_006D71C0[rec->room];
        if (from <= 0) {
            from = rec->room;
        }
        pos[0] = rec->pos[0];
        pos[1] = rec->pos[1];
        pos[2] = rec->pos[2];
        w->unk10 = find_nearest_route_point_index_for_neighbor_filters_candidate(pos, rec->room, count, from);
        w->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, rec->room, count, from,
                                                                                          (s8)w->unk10);
        w->unk12 = FIELD(rec, s16, 0x3C) * 30;
        if (publish) {
            write_record_position_flag(rec, pos, 0);
        } else {
            write_record2a_and_optionally_send(rec, 0);
        }
    }
    w->unk18 = 0;
}

/* Whether an enemy's way past node n is open: node 2 always, nodes 1, 5, 0xB and 0xD by an event flag each. */
s8 admit_route_node_progress_from_numeric_node_and_scenario_flag_mask(s8 n) {
    s8 r = 0;

    switch (n) {
    case 1:
        if (D_0048AD94[0] & 0x4000) {
            r = 1;
        }
        break;
    case 5:
        if (D_0048AD94[0] & 0x8000) {
            r = 1;
        }
        break;
    case 0xB:
        if (D_0048AD94[0] & 0x10000) {
            r = 1;
        }
        break;
    case 0xD:
        if (D_0048AD94[0] & 0x400000) {
            r = 1;
        }
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}

/* Returns the byte a route table gives for the actor's current point (0 past its end), and in one case sets three
   event flags. */
/* match: `goto done` for the out-of-range return: the original returns the register that holds r (a plain `return r`
   folds to the constant 0). */
u8 lookup_route_point_progress_byte(DrawObjFull *o, s8 node) {
    u8 *tbl;
    u16 idx;
    u8 r;
    u32 f;

    tbl = D_006D71F0[node];
    if (tbl != NULL) {
        idx = FIELD(o, u16, 0x10);
        if (idx >= tbl[0]) {
            r = 0;
            goto done;
        }
        r = tbl[idx + 1];
        if (node == 5 && idx == 3) {
            f = D_0048AD90[0];
            if ((f & 8) && !(f & 0x10) && !(f & 0x10000) && !(f & 0x20000)) {
                EvFlag_PutAsOurs(4, 1);
                EvFlag_PutAsOurs(0x10, 1);
                EvFlag_PutAsOurs(0x11, 1);
            }
        }
    } else {
        r = 0;
    }
done:
    return r;
}

/* Sends an enemy set into room to: finds the door, picks the points to enter by and tells the others. Returns 0 when
   there is no way. */
s32 publish_next_route_node_transition_after_edge_lookup_and_optional_resampling(EnemySet *e, RouteEdgeWork *w, s8 to) {
    f32 pos[3];
    s8 edge;
    s8 from;
    s8 a;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(e->room, to, &edge) < 0) {
        return 0;
    }
    w->unk18 = 0;
    write_actor_roster_status_selected_scenario_flag_candidate(e->index, 1);
    from = e->room;
    a = D_006D71B0[to];
    w->unk16 = sample_first_route_point_with_unrestricted_following_node_candidate(pos, to, from);
    if (a >= 0 && w->unk16 >= 0) {
        w->unk10 = find_nearest_route_point_index_for_neighbor_filters_candidate(pos, to, a, from);
        w->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(
            pos, to, a, from, (s8)w->unk10);
    }
    Npc_SendRouteArrivePacket((EnemySet *)e, (u8)to, (u8)edge, (s16)(random_number(1) & 7));
    return 1;
}

/* When its wait is over, sends an enemy set into room to and returns 1, or waits again and returns -1 while the
   door's bit in word 0 or 3 of the room's flags is set. */
s32 wait_for_route_edge_then_transition_or_return_blocked_with_type_wait(EnemySet *e, RouteEdgeWork *w, s8 to) {
    s8 from = e->room;
    s32 r = 0;
    u8 edge;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(from, to, (s8 *)&edge) < 0) {
        return 0;
    }
    if (--w->unk12 <= 0) {
        if (test_route_edge_bit_in_node_halfword_offset_six_candidate((u16)from, edge) != 0 ||
            test_route_edge_bit_in_node_halfword_offset_zero_candidate((u16)from, edge) != 0) {
            w->unk12 = read_record_type_route_wait_parameter_candidate(e);
            r = -1;
        } else if (publish_next_route_node_transition_after_edge_lookup_and_optional_resampling(e, w, to) != 0) {
            r = 1;
        }
    }
    return r;
}

/* An enemy set held up by a door: each time its wait is over it applies its type's value to both sides of the door,
   and it goes through once the door's bits in words 0 and 3 are clear. */
s32 service_bidirectional_route_edge_auxiliary_updates_before_node_transition(EnemySet *e, RouteEdgeWork *w, s8 to) {
    s8 from = e->room;
    s32 r = 0;
    u8 edgeA;
    u8 edgeB;
    s32 aux;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(from, to, (s8 *)&edgeA) < 0) {
        return 0;
    }
    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(to, from, (s8 *)&edgeB) < 0) {
        return 0;
    }
    if (--w->unk12 <= 0) {
        aux = (s16)read_record_type_route_auxiliary_parameter_candidate(e);
        w->unk12 = read_record_type_route_wait_parameter_candidate(e);
        apply_route_edge_auxiliary_value_and_serialize_type30_candidate(from, edgeA, aux);
        apply_route_edge_auxiliary_value_and_serialize_type30_candidate(to, edgeB, aux);
    }
    if (test_route_edge_bit_in_node_halfword_offset_six_candidate((u16)to, edgeA) == 0 &&
        test_route_edge_bit_in_node_halfword_offset_zero_candidate((u16)to, edgeA) == 0) {
        if (publish_next_route_node_transition_after_edge_lookup_and_optional_resampling(e, w, to) != 0) {
            r = 1;
        }
    }
    return r;
}

/* Runs the route work of an enemy set by its kind: mode 0 starts it, mode 1 moves it on. */
s32 dispatch_actor_resource_operation_by_family_and_mode_candidate(void *a, void *b, u8 kind, u8 mode) {
    s32 r = 0;

    if (mode == 0) {
        switch (kind) {
        case 0:
            r = choose_record_interaction_substate_or_prepare_route_relocation(a, b);
            break;
        case 1:
            r = func_005A1250();
            break;
        case 2:
            r = publish_fixed_scenario_spawn_xyz_when_record_gate_is_set(a, b);
            break;
        case 3:
            r = initialize_record_route_work_phase_from_flags_candidate(a, b);
            break;
        }
    }
    if (mode == 1) {
        switch (kind) {
        case 0:
            r = service_record_route_substates_waits_point_progress_and_pose_transitions(a, b);
            break;
        case 1:
            r = advance_record_work_timer_then_latch_class_selected_flag_and_clear_active_byte(a, b);
            break;
        case 2:
            r = publish_fixed_scenario_spawn_xyz_once_when_work_substate_zero(a, b);
            break;
        case 3:
            r = advance_record_route_work_phase_and_select_next_segment_candidate(a, b);
            break;
        }
    }
    return r;
}

void func_00602160(void) {
}

/* Runs switch i's animation: its matrix is its model's, turned or moved by the keyframed
   value as its kind (unkA) says, once or twice a frame (D_00306590.unkC). */
#ifdef NON_MATCHING   /* s-register numbering and add.s operand order */
void tick_scene_slot_matrix_curve_and_scheduled_position_sound_candidate(u8 i) {
    u8 *r = D_00470090;
    RoomSwitch *e = (RoomSwitch *)(r + i * 0x60 + 0x4730);
    SwitchKey *k;
    SwitchEv *ev;
    SwitchEv *evs;
    s32 n;
    s32 j;
    f32 f;
    f32 *vz;
    f32 *vy;
    f32 *oz;
    f32 v[3];
    f32 out[4];
    Mat44 m;

    switch (e->unk4) {
    case 0:
        return;
    case 1:
        e->frame = 0;
        e->key = 0;
        e->ev = 0;
        e->unk4++;
        e->mtx = *RPART(e->model);
    case 2:
        break;
    }
    n = D_00306590.unkC != 0 ? 2 : 1;
    vz = &v[2];
    vy = &v[1];
    oz = &out[2];
    for (j = 0; j < n; j++) {
        k = D_006ED8D0[e->unk9] + e->key;
        f = (k[1].v - k[0].v) * (f32)(e->frame - k[0].t) / (f32)(k[1].t - k[0].t);
        f += k[0].v;
        switch (e->unkA) {
        case 0:
            func_00340310(0, flConvertRtoS(f) & 0xFFFF, 0, &m);
            flmatInit((f32 *)&e->mtx);
            flmatMul33((f32 *)&e->mtx, (f32 *)&m, (f32 *)RPART(e->model));
            e->mtx.m[3][0] = RPART(e->model)->m[3][0];
            e->mtx.m[3][1] = RPART(e->model)->m[3][1];
            e->mtx.m[3][2] = RPART(e->model)->m[3][2];
            e->mtx.m[3][3] = RPART(e->model)->m[3][3];
            break;
        case 1:
            e->mtx = *RPART(e->model);
            v[0] = f;
            *vz = 0.0f;
            *vy = 0.0f;
            flvecApplyMat33(out, v, (f32 *)&e->mtx);
            e->mtx.m[3][0] = out[0] + RPART(e->model)->m[3][0];
            e->mtx.m[3][2] = *oz + RPART(e->model)->m[3][2];
            break;
        case 2:
            e->mtx = *RPART(e->model);
            e->mtx.m[3][1] = f + RPART(e->model)->m[3][1];
            break;
        case 3:
            e->mtx = *RPART(e->model);
            *vz = f;
            *vy = 0.0f;
            v[0] = 0.0f;
            flvecApplyMat33(out, v, (f32 *)&e->mtx);
            e->mtx.m[3][0] = out[0] + RPART(e->model)->m[3][0];
            e->mtx.m[3][2] = *oz + RPART(e->model)->m[3][2];
            break;
        }
        e->frame++;
        evs = D_006EDD70[e->unk9];
        if (evs != NULL && e->ev != -1) {
            ev = &evs[e->ev];
            if (ev->t < e->frame) {
                request_position_sound_with_scenario_slot_byte_or_event_half_candidate(e->mtx.m[3], r[e->model + 0x2E80], ev->a);
                if (ev[1].t == -1) {
                    e->ev = -1;
                } else {
                    e->ev++;
                }
            }
        }
        if (k[1].t < e->frame) {
            e->key++;
            if (k[2].t == -1) {
                e->unk4 = 0;
                e->state = 2;
                return;
            }
        }
    }
}
#endif

/* Sets switch n up as its zone (kind 0 or 2) says, in state 1: its animation by type, its model
   and first key. */
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(s32 unused, u8 n) {
    RoomSwitch *e;
    SwitchZone *z;
    u8 model;
    u8 type;
    u8 base;
    u8 *a;

    e = (RoomSwitch *)(D_00470090 + n * 0x60 + VER(0x4730, 0x4F40));
    z = Zone_FindDoor(n);
    if (z == NULL) {
        return;
    }
    switch (z->kind) {
    case 0:
        model = z->model0;
        base = D_0023A8F0[z->base0];
        type = z->type0;
        break;
    case 2:
        model = z->model2;
        base = D_0023A8F0[z->base2];
        type = z->type2;
        break;
    }
    switch (type) {
    case 0:
        e->anim = base + 7;
        break;
    case 1:
        e->anim = 9;
        break;
    case 3:
        e->anim = 0x17;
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

/* Starts switch n (when the room has it) as its zone says. */
#ifdef NON_MATCHING   /* regalloc in the flag test; kind 0's loads scheduled differently */
void commit_admitted_scene_program_terminal_first_segment_matrix_candidate(u8 n) {
    RoomSwitch *e;
    SwitchZone *z;
    u8 model;
    u8 base;
    u8 type;
    u8 dir;
    u8 *a;

    if (!(D_0048AFB4[D_00306590.unk1C][0] & (1 << n))) {
        return;
    }
    e = (RoomSwitch *)(D_00470090 + n * 0x60 + 0x4730);
    z = Zone_FindDoor(n);
    if (z == NULL) {
        return;
    }
    switch (z->kind) {
    case 0:
        type = z->type0;
        dir = z->dir;
        base = D_0023A8F0[z->base0];
        model = z->model0;
        break;
    case 2:
        model = z->model2;
        type = z->type2;
        dir = z->dir;
        base = D_0023A8F0[z->base2];
        break;
    }
    switch (type) {
    case 0:
        e->anim = base + (dir * 2 + 0x12);
        break;
    case 1:
        e->anim = 0x1A;
        break;
    case 2:
        e->anim = 0x11;
        break;
    case 3:
        e->anim = 0x1B;
        break;
    default:
        return;
    }
    bind_model_slot_to_external_pose_and_copy_current_pose(model, &e->mtx);
    e->model = model;
    e->state = 2;
    e->unk4 = 0;
    a = D_006ED840[e->anim];
    e->step = 0;
    e->unkA = a[e->step];
    e->step++;
    e->unk1 = D_006ED780[a[e->step]][0];
    e->unk9 = a[e->step] << 2;
    evaluate_scene_slot_first_curve_segment_into_matrix_without_advancement_candidate(e, a);
}
#endif

void restart_current_scene_program_curve_group_at_existing_cursor_candidate(u8 i) {
    RoomSwitch *e = SWITCH(i);

    e->unk4 = 1;
    e->unk9 = D_006ED840[e->anim][e->step] << 2;
}

void restart_scene_slot_curve_from_direct_remap_selector_candidate(u8 v, u8 i) {
    RoomSwitch *e = SWITCH(i);

    e->unk4 = 1;
    e->unk9 = D_006ED800[v] << 2;
}

/* Samples an enemy set's arrival point, sends packet 0x3A to other players, and refreshes its active enemy. */
void Npc_SendRouteArrivePacket(EnemySet *rec, s32 node, s32 place, s16 aux) {
    f32 pos[3];
    s8 spare;

    if (is_session_submode_1_or_2() != 0 && rec->unk2B != 1) {
        if (sample_first_route_point_with_unrestricted_following_node_candidate(pos, (s8)node, rec->room) < 0) {
            pos[0] = (f32)rec->pos[0];
            pos[1] = (f32)rec->pos[1];
            pos[2] = (f32)rec->pos[2];
        }
        D_0071A000[0] = 0x3A;
        D_0071A000[1] = 0x10;
        D_0071A000[3] = rec->index;
        spare = 0;
        D_0071A000[4] = node;
        D_0071A000[5] = place;
        D_0071A006[0] = aux;
        encode_float_xyz(pos, &D_0071A000[8], 0, &spare);
        func_001AF000(8, D_0071A000, 0, 4);
        rec->pos[0] = (s32)pos[0];
        rec->pos[1] = (s32)pos[1];
        rec->pos[2] = (s32)pos[2];
        rec->room = node;
        rec->unk23[1] = place;
        ((RouteSetAux *)rec)->msgAux = aux;
        rec->unk39 = 0;
        if (rec->obj != 0xFF) {
#ifdef VERSION_F2
            func_0057D4E0((Enemy *)D_003FFCA0[rec->obj], rec);
#else
            apply_record_state_to_entity_when_record_room_matches_candidate((Enemy *)D_003FFCA0[rec->obj], rec);
#endif
        }
    }
}

/* Chooses a room door slot's program sequence from its door zone, binds its pose, and primes step 1. */
void Door_InitSlotProgram(u8 slot) {
    DoorSlotEntry *s = &((DoorSlotWork *)D_00470090)->entries[slot];
    DoorRec *z = (DoorRec *)Zone_FindDoor(slot);
    u8 model;
    u8 var;
    u8 *seq;
    u16 f;

    if (z != NULL) {
        /* @bug: leaves model and var uninitialized unless z->kind is 0 or 2, and s->prog unchanged for var 2. */
        switch (z->kind) {
        case 0:
            model = z->model0;
            var = z->var0;
            break;
        case 2:
            model = z->model2;
            var = z->var2;
            break;
        }
        switch (var) {
        case 0:
            s->prog = 0x10;
            break;
        case 1:
        case 3:
            s->prog = 0x1C;
            break;
        }
        bind_model_slot_to_external_pose_and_copy_current_pose(model, &s->pose);
        s->doorModel = model;
        s->active = 1;
        s->visible = 1;
        seq = D_006ED840[s->prog];
        s->step = 0;
        s->motion = seq[s->step];
        s->step++;
        s->model = D_006ED780[seq[s->step]][0];
        f = D_0048AFB0[D_003065AA[1]][3];
        if (f & (1 << slot)) {
            s->flags9 = (seq[s->step] << 2) + 2;
        } else {
            s->flags9 = seq[s->step] << 2;
        }
    }
}
