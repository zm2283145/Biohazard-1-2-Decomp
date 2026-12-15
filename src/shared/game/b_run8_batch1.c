/* GAME.BIN (both games): actor and route-record functions, File 1 addresses 0x66xxxx to 0x69xxxx. */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    u8 pad12[4];
    s16 unk16;
    u8 unk18;
} RouteEdgeWork;

s8 *lookup_record_route_sequence_for_type_bank_and_selector_candidate(u8 *rec);
void clear_record_route_cursor_and_publish_ff_candidate(u8 *rec);
s8 find_signed_byte(s8 room, s8 *list);
void build_previous_current_next_route_node(u8 *o, s8 *ring, s8 at, s8 *out);
s8 find_nearest_route_point_index_for_neighbor_filters_candidate(f32 *pos, s8 to, s8 a, s8 b);
s8 sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(f32 *pos, s8 to, s8 a, s8 b, s32 c);
void seed_record_route_work_timer(u8 *rec, u8 *place);
void write_record_position_flags(u8 *rec, f32 *pos, s32 a, s32 b);

typedef struct {
    u8 pad0[0xBA0];
    u8 sel;
    u8 padBA1[0xBF8 - 0xBA1];
    s16 tab[1][10];
} RouteTabView;

void save_actor_6c_state(Thing *t);
void initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(Thing *t);

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *bank, u8 *out, u8 *unused);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void advance_actor_route_and_publish_randomized_interaction_transition_candidate(Thing *t, u8 a, u8 b);

typedef struct {
    u8 pad0[0xAD0];
    u8 link;
} LinkView;

typedef struct {
    u16 v[3];
} List3;
typedef struct {
    u16 v[2];
} List2;
extern List3 D_0023AE48;
extern List3 D_0023AE50;
extern List2 D_0023AE58;
extern List2 D_0023AE5C;
s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, void *list);
void request_spatial_actor_sound_bank12(Thing *t, s32 a, s32 b);

extern s16 D_00707EBE[];
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);

typedef struct {
    u8 pad0[2];
    u8 type;
    u8 pad3[0x1C - 3];
    s16 unk1C;
    u8 pad1E[0x2A - 0x1E];
    u8 owner;
    u8 pad2B[4];
    u8 armed;
    s8 unk30;
    s8 unk31;
    u8 pad32[0x60 - 0x32];
} Slot60;
extern Slot60 D_0071A030[0x100];
extern Thing D_003FFCA0[50];

u16 func_001ADEF0(s32 n);

typedef struct {
    u8 pad0[VER(0xB98, 0xBB0)];
    u8 row;
} RowView;
typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;
extern Row60 D_0071A05E[];
extern Row60 D_0071A071[];
extern u8 D_0023BF7C;
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

typedef struct {
    s32 v;
    u8 pad[0x5C];
} I60;
extern I60 D_0071A040[];
extern I60 D_0071A048[];
extern Vec3 D_006E5568;
extern f32 D_00239E18;
void flvecRotY(f32 *v, f32 angle);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);

extern s16 D_006E5330[];
extern s8 D_006E5230[];
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);
s32 func_00346C50(f32 *from, f32 *to);

/* Starts a record on its route: finds its node in the route list, picks its first point and publishes its
   position. */
void initialize_record_route_from_integer_xyz(u8 *rec, RouteEdgeWork *w) {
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
    at = find_signed_byte((s8)rec[0x22], seq);
    if (at < 0) {
        clear_record_route_cursor_and_publish_ff_candidate(rec);
        return;
    }
    build_previous_current_next_route_node(rec, seq, (s8)rec[0x40], tri);
    p1 = &tri[1];
    if (rec[0x22] == *p1) {
        at = (s8)rec[0x40];
    }
    build_previous_current_next_route_node(rec, seq, at, tri);
    p2 = &tri[2];
    pos[0] = *(s32 *)(rec + 0x10);
    pos[1] = *(s32 *)(rec + 0x14);
    pos[2] = *(s32 *)(rec + 0x18);
    w->unk10 = find_nearest_route_point_index_for_neighbor_filters_candidate(pos, *p1, *p2, tri[0]);
    w->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, *p1, *p2, tri[0], (s8)w->unk10);
    seed_record_route_work_timer(rec, (u8 *)w);
    write_record_position_flags(rec, pos, 0, (u8)at);
    w->unk18 = 0;
}

extern u32 D_0048AD90[];
/* Returns bit n of a flag array. */
static inline u32 FlagTest(u32 *flags, s32 n) {
    u32 w = flags[n >> 5];
    return w & (1 << (n & 0x1F));
}
void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);
void build_rotated_actor_displacement_candidate_0062CA30(void *o);
extern void (*D_0023B018[2])(Thing *t);
typedef struct {
    s16 v[4];
} Rot4;

/* Saves the actor's action and moves it to action 1, substate 0x18 or action 2, substate 7, by a script flag. */
void choose_actor_category_six_control(Thing *t) {
    FIELD(t, u8, VER(0xBE8, 0xBFC)) = t->act[0];
    FIELD(t, u8, VER(0xBE9, 0xBFD)) = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!FlagTest(D_0048AD90, FIELD(t, u8, VER(0xBAF, 0xBC7)))) {
        t->act[0] = 1;
        t->act[1] = 0x18;
    } else {
        t->act[0] = 2;
        t->act[1] = 7;
    }
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

/* Saves the actor's previous position and facing, runs the handler for its action (by parity), and builds its
   displacement. */
void tick_actor_parity_primary_dispatch(Thing *t) {
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    FIELD(t, s16, VER(0x54A, 0x546)) = 0x14;
    FIELD(t, s8, VER(0xBA5, 0xBBD)) = 0;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    D_0023B018[t->act[0] & 1](t);
    if (t->unkC82 == 0) {
        build_rotated_actor_displacement_candidate_0062CA30(t);
    }
}

/* Plays the actor's motion 0x10, turns it around at frame 40 for one motion and moves it on when its flag is set. */
void tick_actor_6f18a0_primary_three_fixed(Thing *t) {
    u8 step;

    t->unk32 = 0xFF;
    step = t->act[2];
    switch (step) {
    case 0:
    case 0xFF:
        if (D_00707EBE[0] == FIELD(t, u16, 0x1F2)) {
            if (!(t->layers[0].unk0 < 40.0f)) {
                t->rot[1] = t->rot[1] - 0x8000;
                flmatInit33((f32 *)(FIELD(t->model, s32, 0x824) + 0x40));
            }
        }
        func_006C4300(t, 0x10, 0, 0.0f, 10.0f);
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (FIELD(t, s8, 0x1F1) & 0x40) {
            if (t->unkC94 & 0x20) {
                t->unkC36 = 0x58;
            }
            func_006C4410(t);
        }
        break;
    }
}

/* In action 1, substate 2, sets the actor's phase byte to a random 0 or 1. */
void randomize_actor_6d_phase_b(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        default:
            return;
        case 2:
            t->act[3] = func_001ADEF0(1) & 1;
            break;
        }
    }
}

/* Keeps the actor hidden until its record is active, then moves it to action 1, substate 9 with a timer in
   seconds. */
void func_00696F70(Thing *t) {
    s16 secs;

    FIELD(t, s16, VER(0x54A, 0x546)) = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    FIELD(t, s8, VER(0xBA5, 0xBBD)) = 1;
    switch (t->act[2]) {
    default:
        return;
    case 0:
    t->visible = 0;
    FIELD(t, s8, VER(0xBA3, 0xBBB)) = 3;
    if (D_0071A05E[((RowView *)t)->row].v != 0) {
        t->act[0] = 1;
        t->act[1] = 9;
        t->act[2] = 0;
        t->act[3] = 0;
        secs = D_0071A071[t->set].v;
        t->unkE = secs * 0x3C / D_0023BF7C;
        FIELD(t, s8, VER(0xC2B, 0xC48)) = 0;
        Nav_GetNodePos((u8 *)t + VER(0xC44, 0xC60), flGetHierarchySI(t->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
    }
        break;
    }
}

/* Moves the actor along a circle about its saved position and ticks its entry animation, then starts its next
   motion. */
void func_0066CC60(Thing *t) {
    Vec3 v;

    v = D_006E5568;
    flvecRotY(&v.x, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = v.x + D_0071A040[t->set].v;
    t->pos[2] = v.z + D_0071A048[t->set].v;
    if (t->unkB1E == 6) {
        t->act[2] = 5;
        func_00678E60(t, VER(0x23, 0x3E), 0);
        t->unk32 = 0xFF;
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 5;
        func_00678E60(t, VER(0x70, 0x3C), 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Step 3 of the paired enemy action. Keep the offset from the set until the partner responds
   or five repetitions have finished. */
void func_0066CDB0(Thing *t) {
    Thing *partner = t->target;
    Vec3 offset = D_006E5568;

    flvecRotY(&offset.x, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = offset.x + D_0071A040[t->set].v;
    t->pos[2] = offset.z + D_0071A048[t->set].v;
    if (t->unkB1E == 5) {
        t->act[2] = 5;
        func_00678E60(t, VER(0x25, 0x3E), 0);
        t->unk32 = 0xFF;
        return;
    }
    if (t->unkB1E == 3) {
        t->act[2]++;
        func_00678E60(t, VER(0x6C, 0x3D), 0);
        t->unk32 = 0xFF;
        return;
    }
    if (t->unkB1E == 4 || t->unkB1E == 6) {
        t->act[2] = 5;
        func_00678E60(t, VER(0x25, 0x3E), 0);
        t->unk32 = 0xFF;
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        if (--t->unkE <= 0) {
            t->act[2] = 4;
            partner->unkB1E = 0x63;
            func_00678E60(t, VER(0x6C, 0x3D), 0);
            t->unk32 = 0xFF;
        } else {
            func_00678E60(t, VER(0x70, 0x3C), 0);
        }
    }
}

/* When the direct path is blocked, turn toward the next route point instead. */
void func_00667370(Thing *t) {
    Vec3 from;
    Vec3 to;
    s32 hit;
    Thing *target;
    s32 heading;
    s16 diff;
    s32 col;
    s32 row;

    target = t->target;
    t->act[2]++;
    FIELD(t, f32, VER(0xC40, 0xC5C)) = 1.5f;
    from = *(Vec3 *)t->pos;
    to = *(Vec3 *)target->pos;
    from.y += 20.0f;
    to.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &hit) == 1) {
        t->unkC39 = 1;
        t->unkC9B = Nav_NextPoint((Vec3 *)t->unkC44, (Vec3 *)target->pos, (Vec3 *)t->pos);
        heading = func_00346C50(t->pos, (f32 *)t->unkC44);
    } else {
        t->unkC39 = 0;
        heading = t->unkBD8 + t->rot[1] + D_006E5330[FIELD(t, s16, 0xC)];
    }
    FIELD(t, s16, 0x10) = heading;
    diff = FIELD(t, s16, 0x10) - t->rot[1];
    if (diff >= 0x4000 || diff < -0x3FFF) {
        func_00678E60(t, VER(5, 2), 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 0;
    } else {
        func_00678E60(t, VER(8, 3), 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 1;
    }
    col = (t->unkE >> 8) & 7;
    row = t->unkBA7;
    FIELD(t, s16, 0xC) = D_006E5230[col + row * 8];
    t->unkE = (u8)t->unkE;
}
