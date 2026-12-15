/* GAME.BIN (File 1 only): actor state ticks and script operations, addresses 0x662xxx to 0x692xxx. */

#include "common.h"
#include "ver.h"
#include "thing.h"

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

typedef struct {
    u8 pad[0xABC];
    Vec3 saved;
    s32 savedYaw;
    u8 padAC8[0xFB7 - 0xAC8 - 4];
    u8 mode;
    s8 sub;
    u8 padFB9[0x1124 - 0xFB9];
    Vec3 goal;
} GoalView;
extern Vec3 D_006FB840;
extern u32 D_0048AD90[];
void Npc_WalkTo(void *n, f32 *to);
f32 Char_GetDistance(void *o, f32 *pos);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(void *o, u8 kind);
void advance_class64_script_phase(Thing *t);
void advance_demo_room_script_phase(Thing *t);
void route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(u8 a, Thing *t);
void reqqueue_enqueue_16(void *q, s32 n);
extern u8 D_0070C180[];

typedef struct {
    u8 pad0[0xB98];
    u8 row;
} RowView;
typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;
typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;
extern Row60 D_0071A054[];
extern Row60S D_0071A06E[];
extern s16 D_006E56E0[];
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);

typedef struct {
    u8 pad0[0xD5C];
    s16 *cursor;
    s16 op;
    s16 arg0;
    s16 arg1;
    s16 arg2;
    s16 arg3;
} StreamView;

typedef struct {
    u8 pad0[0xD23];
    u8 pattern;
    u8 step;
} PatternView;
extern u8 D_006E0730[][6];
extern u16 D_0070BF30[];
u16 func_001ADEF0(s32 n);
u8 Nav_NeighbourToward(u8 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);

void select_motion_nine(Thing *t);
void steer_motion_seven(Thing *t, s32 index);
void start_random_motion_c_variant(Thing *t, s32 index);
void repeat_motion_c_variant_one_after_nearby_target_fcc_completion_candidate(Thing *t);
void steer_motion_two(Thing *t);
void recompute_near_fixed_position_motion_e_state_and_stage_second_point_candidate(Thing *t);
void start_motion_eight_when_114c_enabled_then_idle_after_fcc_completion_candidate(Thing *t);

typedef struct {
    u8 pad0[0xC82];
    u8 held;
    u8 padC83[0xCE4 - 0xC83];
    s16 cool0;
    s16 cool1;
} CoolView;
extern Thing *D_0023BFAC;
extern void (*D_006FC480[])(Thing *t);
extern void (*D_006FC4A0[])(Thing *t);
typedef struct {
    s16 v[4];
} Rot4;
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void func_0069BBE0(Thing *t);
void func_00658630(Thing *t);
void *memset(void *, int, int);
void force_actor_6ce_height_minus_1280(u8 *o);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void forward_actor_6f18a0_transition_one(Thing *t);

typedef struct {
    u8 pad[0xBA0];
    u32 flags;
    u8 padBA4[0xFB7 - 0xBA4];
    u8 mode;
    s8 sub;
    u8 padFB9[0xFD0 - 0xFB9];
    s8 wait;
    u8 padFD1;
    u8 step;
    s8 stepSub;
    u8 padFD4[0x1124 - 0xFD4];
    Vec3 goal;
    u8 pad1130[0x1150 - 0x1130];
    s32 state;
} ExitView;
extern Vec3 D_006FBAE8;
extern Vec3 D_006FBAF8;
extern u32 D_00477970[][0x10E0 / 4];
void advance_room_route_script_phase_and_clear_local_subphase_state_candidate(Thing *t);
void save_actor_6d6de0_transform();

void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
void Zone_Trigger(f32 r, f32 *pos, Thing *o, s32 kind);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
s32 select_actor_height_and_related_flag_action_transition_candidate(Thing *t);

extern u8 D_0023BF7C;

/* When the actor has a target, picks its next action from a route table: saves its state when the route entry is a
   plain one, otherwise moves it to action 1. */
void choose_actor_6c_path_action(Thing *t) {
    RouteTabView *v = (RouteTabView *)t;

    if (t->target != NULL) {
        FIELD(t, u8, 0xBE8) = t->act[0];
        FIELD(t, u8, 0xBE9) = t->act[1];
        if (v->tab[FIELD(t, u8, 0xC25)][t->unkC26] < 0xFA) {
            save_actor_6c_state(t);
            return;
        }
        if (t->unkBA3 == 1) {
            v->sel = 3;
        } else {
            v->sel = 2;
        }
        t->act[0] = 1;
        t->act[1] = v->sel;
        t->act[2] = 0;
        t->act[3] = 0;
        initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(t);
        t->unkC36 = 1;
    }
}

/* Ticks the actor's animation and, when its wait runs out, sends it on to a route handler or to action 7, by the
   endpoint of its linked proxy. */
void func_006741A0(Thing *t) {
    LinkView *v = (LinkView *)t;
    s16 n;
    u8 bank;
    u8 id;
    u8 unused;

    FIELD(t, s16, 0x54A) = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    n = t->unkE - 1;
    t->unkE = n;
    if (n <= 0) {
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(v->link, &bank, &id, &unused) == 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 7, 2);
            return;
        }
        if (bank == 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            return;
        }
        advance_actor_route_and_publish_randomized_interaction_transition_candidate(t, id, v->link);
    }
}

/* Picks the actor's next substate at random from one of two lists. */
void func_00679490(Thing *t) {
    List3 a;
    List3 b;
    s32 r;

    if (FIELD(t, u8, 0xB1F) == 0) {
        a = D_0023AE48;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &a);
    } else {
        b = D_0023AE50;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &b);
    }
    if (r != 0) {
        r -= 0x12C;
    }
    t->act[1] = 0;
    t->act[3] = r;
}

/* Script command: disarms every type 0x33 slot and kills every type 0x33 actor that belongs to the given owner id;
   returns 0. */
s32 script_op_disarm_type33_records(u8 *args) {
    u8 id;
    s32 i;
    Slot60 *s;
    Thing *t;

    id = args[0];
    if (id <= 0) {
        return 0;
    }
    for (i = 0, s = D_0071A030; i < 0x100; i++, s++) {
        if (s->owner == id && s->type == 0x33 && s->armed != 0) {
            s->unk1C = 0;
            s->armed = 0;
        }
    }
    for (i = 0, t = D_003FFCA0; i < 0x32; i++, t++) {
        if (t->active != 0 && t->unkC2B == id && t->kind == 0x33 && t->unkBAC[0] != 0) {
            t->hp = 0;
            t->unkBAC[0] = 0;
            t->act[0] = 0;
        }
    }
    return 0;
}

/* Script command: arms every type 0x35 slot and actor that belongs to the given owner id with a health and two
   values; returns 0. */
s32 script_op_arm_type35_records(s32 *args) {
    u8 id;
    s16 hp;
    s32 b;
    s32 a;
    s32 i;
    Slot60 *s;
    Thing *t;

    id = args[0];
    b = args[1];
    hp = args[2];
    a = args[3];
    if (id <= 0 || hp <= 0) {
        return 0;
    } else {
        for (i = 0, s = D_0071A030; i < 0x100; i++, s++) {
            if (s->owner == id && s->type == 0x35 && s->armed == 0) {
                s->unk1C = hp;
                s->armed = 1;
                s->unk30 = a;
                s->unk31 = b;
            }
        }
        for (i = 0, t = D_003FFCA0; i < 0x32; i++, t++) {
            if (t->active != 0 && t->unkC2B == id && t->kind == 0x35 && t->unkBAC[0] == 0) {
                t->hp = hp;
                t->unkBAC[0] = 1;
                FIELD(t, s8, 0xBAD) = a;
                FIELD(t, s8, 0xBAE) = b;
            }
        }
    }
    return 0;
}

/* Keeps the actor hidden until a global flag is set, then places it at its saved position, queues a request and
   moves the demo script on. */
void wait_global4_then_resolve_target_enqueue(Thing *t) {
    GoalView *g = (GoalView *)t;

    if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
        if (g->mode != 0) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            g->sub = 0;
        }
        g->mode = 0;
        t->visible = 1;
    }
    if (D_0048AD90[0] & 4) {
        t->visible = 0;
        route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(0, t);
        *(Vec3 *)t->pos = g->saved;
        t->rot[1] = g->savedYaw;
        reqqueue_enqueue_16(D_0070C180, 0xC);
        advance_demo_room_script_phase(t);
        return;
    }
    t->visible = 0;
}

/* Ticks the actor's animation and, by the state of its interaction slot, moves it to a waiting step or a result
   step. */
void advance_actor_animation(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(D_0071A054[t->set].v)) {
    case 1:
    case 6:
        t->act[2] = 1;
        t->shadow = 1;
        FIELD(t, s8, 0xD7A) = 1;
        t->unkE = D_006E56E0[D_0071A06E[((RowView *)t)->row].v];
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        return;
    case 2:
    case 3:
    case 4:
        t->act[2] = 4;
        func_00678E60(t, 0x57, 0);
    case 0:
    case 5:
    default:
        return;
    }
}

/* Picks the actor's next substate at random from one of two lists and plays a sound. */
void func_00679510(Thing *t) {
    List2 a;
    List2 b;
    s32 r;
    s32 d;
    s32 v;

    if (FIELD(t, u8, 0xB1F) == 0) {
        a = D_0023AE58;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &a);
    } else {
        b = D_0023AE5C;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &b);
    }
    switch (r) {
    case 0x140:
        d = 4;
        v = 0;
        break;
    case 0x141:
        d = 4;
        v = 1;
        break;
    default:
        t->act[0] = 1;
        d = 0;
        v = 0;
        break;
    }
    t->act[1] = d;
    t->act[3] = v;
    if (t->parts[74] == 0) {
        request_spatial_actor_sound_bank12(t, 0xA, 0);
    }
}

/* Reads the next script command and its arguments from a byte stream. */
void func_00665240(StreamView *v) {
    v->op = *v->cursor++;
    switch (v->op) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 7:
        v->arg0 = *v->cursor++;
        return;
    case 6:
        v->arg0 = *v->cursor++;
        v->arg1 = *v->cursor++;
        return;
    case 5:
        v->arg0 = *v->cursor++;
        v->arg1 = *v->cursor++;
        v->arg2 = *v->cursor++;
        return;
    case 1:
        v->arg0 = *v->cursor++;
        v->arg1 = *v->cursor++;
        v->arg2 = *v->cursor++;
        v->arg3 = *v->cursor++;
    default:
        return;
    }
}

/* Picks the actor's next substate from a pattern table (switching to a random pattern at its end), with a random
   hold time and a route neighbour. */
void select_actor_state_five_pattern_and_random_route_hold(Thing *t) {
    PatternView *v = (PatternView *)t;

    t->act[0] = 5;
    t->act[1] = D_006E0730[v->pattern][v->step];
    t->act[2] = 0xFF;
    t->act[3] = 0;
    if (t->act[1] == 0xFF) {
        v->pattern = func_001ADEF0(1) & 3;
        v->step = 0;
        t->act[1] = D_006E0730[v->pattern][0];
    }
    v->step++;
    if (v->step < 6) {
        v->step = 0;
    }
    FIELD(t, u16, 0xC) = D_0070BF30[func_001ADEF0(1) & 7];
    t->unkC9B = Nav_NeighbourToward((u8 *)t + 0xC44, t->pos, FIELD(t, s8, 0xC9A), 0, FIELD(t, s8, 0xB9D), t->rot[1]);
}

void dispatch_class64_script_phases(Thing *t) {
    u32 phase;

    if (FIELD(t, u16, 0xBB4) == 0x64) {
        phase = FIELD(t, u32, 0x1150);
        switch (phase) {
        case 0:
        case 3:
        case 6:
        case 9:
        case 12:
            select_motion_nine(t);
            return;
        case 1:
        case 4:
        case 7:
        case 10:
        case 13:
            steer_motion_seven(t, (s32)(phase - 1) / 3);
            return;
        case 2:
        case 5:
        case 8:
        case 11:
            start_random_motion_c_variant(t, (s32)(phase - 2) / 3);
            return;
        case 14:
            repeat_motion_c_variant_one_after_nearby_target_fcc_completion_candidate(t);
            return;
        case 20:
            FIELD(t, s32, 0xBA0) |= 0x400000;
            steer_motion_two(t);
            return;
        case 21:
            FIELD(t, s32, 0xBA0) |= 0x400000;
            recompute_near_fixed_position_motion_e_state_and_stage_second_point_candidate(t);
            return;
        }
    } else {
        FIELD(t, s32, 0xBA0) |= 0x400000;
        t->unk32 = 0xFF;
        start_motion_eight_when_114c_enabled_then_idle_after_fcc_completion_candidate(t);
    }
}

void func_0069A200(Thing *t) {
    t->unk54A = 0x18;
    if (t->unk4 == 0) {
        t->unk54A |= 5;
    }
    t->unk32 = 0;
    t->unkC36 = 0;
    FIELD(t, s8, 0xC37) = 0;
    t->unkC94 &= ~0x201;
    FIELD(t, s8, 0xBA5) = 0x63;
    t->unkC82 = 0;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk4E4[2] = 0;
    t->unk4E4[1] = 0;
    t->unk4E4[0] = 0;
    FIELD(t, s8, 0xCE8) = 0;
    if ((D_0023BFAC = t->target) != NULL) {
        t->unkBD4 = Thing_GetPlayerDistance(t, FIELD(D_0023BFAC, s8, 3));
    }
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0);
    if (t->parts[75] != 0) {
        func_0069BBE0(t);
    }
    if (t->unk4 != 0) {
        D_006FC480[t->act[0]](t);
    } else {
        D_006FC4A0[t->act[0]](t);
    }
    if (((CoolView *)t)->held == 0) {
        func_00658630(t);
    } else {
        memset((u8 *)t + 0xC0, 0, 0xC);
    }
    force_actor_6ce_height_minus_1280((u8 *)t);
    if (((CoolView *)t)->cool0 > 0) {
        FIELD(t, s16, 0xCE4) = ((CoolView *)t)->cool0 - 1;
    } else {
        FIELD(t, s16, 0xCE4) = 0;
    }
    if (((CoolView *)t)->cool1 > 0) {
        FIELD(t, s16, 0xCE6) = ((CoolView *)t)->cool1 - 1;
    } else {
        FIELD(t, s16, 0xCE6) = 0;
    }
    enqueue_work_pointer_with_tags2_7(t);
    forward_actor_6f18a0_transition_one(t);
}

/* Walks the NPC to a fixed exit and, once it is within 50 units, hides it, moves it away and moves the room script
   on. */
void approach_fixed_exit_then_deactivate(Thing *t) {
    ExitView *g = (ExitView *)t;
    Vec3 goal;
    Vec3 dest;

    goal = D_006FBAE8;
    dest = D_006FBAF8;
    g->goal.x = goal.x;
    g->goal.y = goal.y;
    g->goal.z = goal.z;
    Npc_WalkTo(t, &goal.x);
    if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
        if (g->mode != 1) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            g->sub = 0;
        }
        g->mode = 1;
        t->visible = 1;
    }
    if (!(50.0f <= Char_GetDistance(t, &g->goal.x)) || (D_00477970[*(u8 *)0x48BF7D][0] & 0x10000)) {
        t->visible = 0;
        t->scenario = 2;
        *(Vec3 *)t->pos = dest;
        t->rot[1] = -0x4000;
        advance_room_route_script_phase_and_clear_local_subphase_state_candidate(t);
        FIELD(t, s32, 0x1150) = 0;
        save_actor_6d6de0_transform();
    }
}

extern Vec3 D_006FBB08;
extern Vec3 D_006FBB18;
extern u32 D_0048AD94[];

/* Places the actor in room 2 when the global flag 0x400 is set, otherwise walks it to the wait point and moves on once
   it is within 50 units. */
void place_room_two_actor_then_approach_wait_point_or_skip_on_global400_candidate(Thing *t) {
    ExitView *g = (ExitView *)t;
    Vec3 pos;
    Vec3 dest;

    pos = D_006FBB08;
    dest = D_006FBB18;
    if (D_0048AD94[0] & 0x400) {
        g->wait = 0;
        g->state = 2;
        g->step = 0;
        g->stepSub = 0;
        save_actor_6d6de0_transform(t);
        return;
    }
    switch (g->step) {
    case 0:
        if (!(g->flags & 0x80000)) {
            if (g->mode != 1) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                g->sub = 0;
            }
            g->mode = 1;
            t->visible = 1;
        }
        g->step++;
        *(Vec3 *)t->pos = pos;
        t->rot[1] = -0x4000;
    case 1:
        g->goal.x = dest.x;
        g->goal.y = dest.y;
        g->goal.z = dest.z;
        Npc_WalkTo(t, &dest.x);
        if (!(g->flags & 0x80000)) {
            if (g->mode != 1) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                g->sub = 0;
            }
            g->mode = 1;
            t->visible = 1;
        }
        if (!(50.0f <= Char_GetDistance(t, &g->goal.x))) {
            g->wait = 0;
            g->state = 1;
            g->step = 0;
            g->stepSub = 0;
            if (!(g->flags & 0x80000)) {
                if (g->mode != 0) {
                    t->act[0] = 0;
                    t->act[1] = 0;
                    t->act[2] = 0;
                    t->act[3] = 0;
                    g->sub = 0;
                }
                g->mode = 0;
                t->visible = 1;
            }
            save_actor_6d6de0_transform(t);
        }
        break;
    case 2:
        break;
    }
}

/* Probes a spot ahead of the actor and moves it to action 7 when it touches a zone, otherwise routes it on. */
void probe_forward_proxy_guard(Thing *t) {
    f32 v[3];
    f32 r[3];

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 60.0f;
    Thing_RotateVector(t, v, r);
    v[0] = t->pos[0] + r[0];
    v[1] = t->pos[1] + r[1];
    v[2] = t->pos[2] + r[2];
    Zone_Trigger(50.0f, v, t, 4);
    if (FIELD(t, u8, 0xAB8) != 0) {
        switch (FIELD(t, u8, 0xAB9)) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 7, 0);
            break;
        }
    } else {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1 && test_actor_related_target_vertical_and_state_action_admission_candidate(t) != 0) {
        select_actor_height_and_related_flag_action_transition_candidate(t);
    }
}

void probe_forward_class_one(Thing *t) {
    f32 v[3];
    f32 r[3];
    s8 dir;

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 60.0f;
    Thing_RotateVector(t, v, r);
    v[0] = t->pos[0] + r[0];
    v[1] = t->pos[1] + r[1];
    v[2] = t->pos[2] + r[2];
    Zone_Trigger(50.0f, v, t, 1);
    if (FIELD(t, u8, 0xAB8) != 0) {
        switch (FIELD(t, u8, 0xAB9)) {
        case 7:
            t->act[2]++;
            dir = t->unkD45;
            if (dir == 1) {
                t->act[3] = 1;
                func_00678E60(t, 0xC, 0);
            } else if (dir == -1) {
                t->act[3] = 2;
                func_00678E60(t, 0xE, 0);
            } else {
                t->act[3] = 0;
                func_00678E60(t, 8, 0);
            }
            activate_actor_animation_track_banks(t);
            t->unkE = 0x78 / D_0023BF7C;
            FIELD(t, s8, 0xD7A) = 1;
            t->unk32 = 0xFF;
            break;
        default:
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            break;
        }
    }
}
