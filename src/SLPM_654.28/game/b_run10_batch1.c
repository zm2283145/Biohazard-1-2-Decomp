/* GAME.BIN (File 1 only): actor ticks, effect jobs and the obtained-item and UI messages from 0x64A530 to 0x6AD3A0 (run 10) */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "item.h"
#include "game.h"

typedef struct {
    u8 pad[0xB98];
    u8 route;
} RouteView;
extern u8 D_0071A030[];
u16 func_001ADEF0(s32 n);
void *lookup_record_route_sequence_for_type_bank_and_selector_candidate(void *rec);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(void *rec, void *seq);
void sample_first_route_point_with_unrestricted_following_node_candidate(Vec3 *out, s32 node, s32 scen);
s32 write_actor_roster_status_selected_scenario_flag_candidate(s32 a, s32 b);
void update_actor_record_position_from_resolved_interaction_descriptor_candidate(Thing *t, void *b, s32 c, s16 d);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
typedef struct {
    u8 unk0[5];
    u8 cur;
    s16 unk6;
    u8 unk8[0x34 - 8];
    u8 unk34;
    u8 unk35[0x198 - 0x35];
} Unk3AEF50;
extern Unk3AEF50 D_003AEF50[];
extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];
void publish_actor_pending_interaction_code_candidate(DrawObjFull *o, u8 code);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
void build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(s32 rx, s32 ry, s32 rz, f32 *m);
typedef struct {
    u8 padBA3[0xBA3];
    u8 mode;
} ModeView;
typedef struct {
    u8 padD8[0xD8];
    f32 local[3];
    f32 world[3];
} DeltaView;
void flmatInit(f32 *m);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void flQuatCnv(f32 *q, f32 *m);
void flmatMul33_2(f32 *a, const f32 *b);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u32 color;
} ScreenRect;
void flSetRenderState(s32 a, s32 b);
void publish_combined_render_mode(s32 a, s32 b);
void net_flps0004(ScreenRect *r);
typedef struct {
    Vec3 v[2];
} PosPair;
typedef struct {
    u8 pad[0x60];
    s32 idx;
} IdxView;
extern PosPair D_007083E0;
extern PosPair D_00708400;
void create_pose_shot(s32 a, f32 *m, Vec3 *pos, s32 b);
void *create_child_render_work_with_default_callback_tail_adapter_candidate(void *m, Vec3 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void request_bank2_sound_remapped(f32 *pos, s32 a);
void construct_dual_pool_blue_tinted_transient_light_from_surface_query_candidate(Vec3 *pos);
extern f32 D_00239E18;
typedef struct {
    u8 pad[0xB3C];
    s32 flags;
} FlagView;
extern u8 D_00720890[];
extern u8 D_0070DC78[];
s32 func_006AAFC0(s32 id);
u8 *get_default_character_name_unchecked(u8 id);
u8 *get_alternate_character_name(s32 id);
u8 *get_inventory_action_help_text_unchecked(s32 id);
u8 *strcpy(u8 *d, u8 *s);
s32 sprintf(u8 *buf, u8 *fmt, ...);
s32 strlen(u8 *s);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, u8 *f);
typedef struct {
    u8 pad[0xFB7];
    u8 held;
    s8 heldB;
    u8 pad2[0xFD2 - 0xFB9];
    u8 phase;
} ScenView;
extern s32 D_0048AD94[];
void advance_room_route_script_phase_and_clear_local_subphase_state_candidate(Thing *t);
s32 is_session_submode_1_or_2(void);
s32 test_local_scene_acknowledgement_bit(u8 slot);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
void mark_player_has_item(u8 slot, u16 *ack);
extern Options D_00306590;
void *create_callback_task(void *owner, void *fn);
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate(void *task);
typedef struct {
    u8 pad[0xD00];
    f32 dir[3];
} DirView;
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void func_003404F0(f32 *out, f32 *a, f32 *b);
typedef struct {
    u8 pad[0xCA4];
    f32 from[3];
    f32 delta[3];
    s16 padBC;
    s16 headingTo;
    s16 turn;
} TargetView;
void func_00340560(f32 *out, f32 *a, f32 *b);
f32 flvecCalcLength(f32 *v);
extern s32 D_0048AD9C[];
void advance_actor_6d6de0_scenario_sequence_clear_substates(Thing *t, s32 flags);

/* Advances the actor's record route (marking its roster flag for type 1), samples the first route point for the
   node, publishes a random (0 to 7) interaction transition for the descriptor and enters state 7 step 2. */
void advance_actor_route_and_publish_randomized_interaction_transition_candidate(Thing *t, s8 node, void *desc) {
    RouteView *v = (RouteView *)t;
    Vec3 pt;
    void *seq;

    if (FIELD(t, u8, 4) == 1) {
        write_actor_roster_status_selected_scenario_flag_candidate(v->route, 1);
    }
    seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(D_0071A030 + v->route * 0x60);
    if (seq != 0) {
        advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(D_0071A030 + v->route * 0x60, seq);
    }
    sample_first_route_point_with_unrestricted_following_node_candidate(&pt, node, FIELD(t, s8, 0x1E2));
    update_actor_record_position_from_resolved_interaction_descriptor_candidate(t, desc, 0x23, func_001ADEF0(1) & 7);
    save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 7, 2);
}

/* Clears the task's claim on the selected session slot, publishes code 0 for the local player's actor, drops the
   task's player flag and frees the job. */
void close_selected_task_resource_and_clear_actor_session_state_candidate_006C9AE0(u8 *j) {
    s32 slot = FIELD(j, s32, 0x6C);

    if (slot != 0xFF) {
        u8 cur = D_003AEF50[0].cur;

        if (cur == slot) {
            D_003AEF50[0].unk6 = 0;
            D_003AEF50[cur].unk34 = 0;
        }
    }
    publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 0);
    PlayerFlag_Put(FIELD(j, s32, 0x60), 0, FIELD(j, u8, 0x100));
    Job_Clear(j);
}

/* The 0x64B0F0 variant with a variant-E rotation builder when 0xBA3 is 3 (no quaternion step in that case). */
void consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate(Thing *t) {
    f32 w[3];
    f32 q[16];
    f32 *m = t->mtx;
    DeltaView *d = (DeltaView *)t;

    flmatInit(m);
    if (((ModeView *)t)->mode == 3) {
        build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(t->rot[0], t->rot[1], t->rot[2], m);
    } else {
        func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
        if (FIELD(t, u8, 0xBA3) != 0) {
            flQuatCnv((f32 *)((u8 *)t + 0xD18), q);
            flmatMul33_2(m, q);
        }
    }
    flvecApplyMat33(w, d->local, m);
    t->pos[0] = t->pos[0] + (w[0] + d->world[0]);
    t->pos[1] = t->pos[1] + (w[1] + d->world[1]);
    t->pos[2] = t->pos[2] + (w[2] + d->world[2]);
    d->local[2] = 0.0f;
    d->local[1] = 0.0f;
    d->local[0] = 0.0f;
    d->world[2] = 0.0f;
    d->world[1] = 0.0f;
    d->world[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

/* Rebuilds the actor matrix from its rotation (times the quaternion at 0xD18 when 0xBA3 is set), moves the position
   by the local delta (rotated) plus the world delta, clears both deltas and writes the position into the matrix. */
void consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0064B0F0(Thing *t) {
    f32 w[3];
    f32 q[16];
    f32 *m = t->mtx;
    DeltaView *d = (DeltaView *)t;

    flmatInit(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    if (FIELD(t, u8, 0xBA3) != 0) {
        flQuatCnv((f32 *)((u8 *)t + 0xD18), q);
        flmatMul33_2(m, q);
    }
    flvecApplyMat33(w, d->local, m);
    t->pos[0] = t->pos[0] + (w[0] + d->world[0]);
    t->pos[1] = t->pos[1] + (w[1] + d->world[1]);
    t->pos[2] = t->pos[2] + (w[2] + d->world[2]);
    d->local[2] = 0.0f;
    d->local[1] = 0.0f;
    d->local[0] = 0.0f;
    d->world[2] = 0.0f;
    d->world[1] = 0.0f;
    d->world[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

/* Same as the 0x64B0F0 variant: rebuilds the actor matrix, applies the local and world deltas to the position,
   clears them and commits the position into the matrix. */
void consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0069FC90(Thing *t) {
    f32 w[3];
    f32 q[16];
    f32 *m = t->mtx;
    DeltaView *d = (DeltaView *)t;

    flmatInit(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    if (FIELD(t, u8, 0xBA3) != 0) {
        flQuatCnv((f32 *)((u8 *)t + 0xD18), q);
        flmatMul33_2(m, q);
    }
    flvecApplyMat33(w, d->local, m);
    t->pos[0] = t->pos[0] + (w[0] + d->world[0]);
    t->pos[1] = t->pos[1] + (w[1] + d->world[1]);
    t->pos[2] = t->pos[2] + (w[2] + d->world[2]);
    d->local[2] = 0.0f;
    d->local[1] = 0.0f;
    d->local[0] = 0.0f;
    d->world[2] = 0.0f;
    d->world[1] = 0.0f;
    d->world[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

/* Draws four opaque black 16-pixel border rectangles (top, bottom, left, right) around the 640x448 screen. */
void draw_four_sixteen_pixel_ui_border_rectangles_candidate(void) {
    ScreenRect r;

    flSetRenderState(0x6C, 0);
    publish_combined_render_mode(4, 5);
    r.x0 = 0;
    r.y0 = 0;
    r.x1 = 0x280;
    r.y1 = 0x10;
    r.color = 0xFF000000;
    net_flps0004(&r);
    r.x0 = 0;
    r.y0 = 0x1B0;
    r.x1 = 0x280;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    net_flps0004(&r);
    r.x0 = 0;
    r.y0 = 0;
    r.x1 = 0x10;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    net_flps0004(&r);
    r.x0 = 0x270;
    r.y0 = 0;
    r.x1 = 0x280;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    net_flps0004(&r);
    flSetRenderState(0x6C, 1);
}

/* Spawns the category-fourteen pose work and child render work at the job's selected one of two preset positions,
   plays sound 0xC6, adds the blue light and frees the job. */
void emit_actor_category_fourteen_two_position_actor_and_effect_bundle_candidate(IdxView *j) {
    f32 m[16];
    PosPair b;
    PosPair a;

    b = D_007083E0;
    a = D_00708400;
    flmatInit(m);
    create_pose_shot(0, m, &b.v[j->idx], 2);
    create_child_render_work_with_default_callback_tail_adapter_candidate(0, &a.v[j->idx], 0, 0x8E, -1, 0x1A193);
    request_bank2_sound_remapped(0, 0xC6);
    construct_dual_pool_blue_tinted_transient_light_from_surface_query_candidate(&a.v[j->idx]);
    Job_Clear(j);
}

/* Finishes a head-look request: when the flag at 0xB3C bit 2 is set it clears it and re-runs Char_UpdateHeadLook
   (mode 0 while 0xB48 is 2, else mode 4 and the frame counter reset to -1); with no frames left it stores the head
   angles from the 0x34 target's two floats. */
void func_0064A530(DrawObjFull *o) {
    FlagView *v = (FlagView *)o;
    s32 flags = v->flags;
    u8 *m;

    if (flags & 4) {
        v->flags = flags & ~4;
        if (o->unkB48 == 2) {
            Char_UpdateHeadLook(o, 0);
            return;
        }
        if (o->unkB60 == 0) {
            o->unkBD1 = 0;
            o->unkBD2 = 0;
            o->unkB60 = -1;
            Char_UpdateHeadLook(o, 4);
            return;
        }
    }
    if (o->unkB60 != 0) {
        if (o->unkB60 == -1) {
            Char_UpdateHeadLook(o, 4);
            return;
        }
        o->unkBD1 = 0;
        o->unkBD2 = 0;
        Char_UpdateHeadLook(o, 4);
        o->unkB60 = -1;
        return;
    }
    m = FIELD(o, u8 *, 0x34);
    o->unkBD8[0] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x110) / D_00239E18;
    o->unkBD8[1] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x114) / D_00239E18;
}

/* Shows the local player's character name and an inventory help text (0x13, or 0x16 when the flag is set) as a
   centred message. */
void func_006AD3A0(u8 *o, u8 mode) {
    u8 name[0x40];
    u16 sel = FIELD(o, u16, 0xBB4);
    s32 id;
    s32 x;
    s32 len;

    if (sel == 0) {
        strcpy(name, get_default_character_name_unchecked(o[0xB98]));
    } else {
        id = func_006AAFC0(sel - 1);
        if (id >= 0) {
            strcpy(name, get_alternate_character_name(id));
        } else {
            name[0] = 0;
        }
    }
    if (mode == 0) {
        sprintf(D_00720890, D_0070DC78, name, get_inventory_action_help_text_unchecked(0x13));
    } else {
        sprintf(D_00720890, D_0070DC78, name, get_inventory_action_help_text_unchecked(0x16));
    }
    len = strlen(D_00720890);
    x = (0x280 - len * 10) / 2;
    create_text_message_unless_suppressed(7, x, 0x17C, 0x5A, 0x14, D_00720890);
}

/* Builds a forward offset of radius * 0.3 to 1.0 (random 30 to 99 hundredths) and rotates it by the heading into
   out; the offset's y component is left uninitialised as in the original. */
void generate_random_radius_heading_offset_with_uninitialized_local_y(s32 heading, f32 *out, f32 radius) {
    f32 v[3];
    f32 m[16];

    v[2] = 0.0f;
    v[0] = 0.0f;
    v[2] = (radius * (f32)(func_001ADEF0(1) % 70 + 0x1E)) / 100.0f;
    func_00340310(0, heading, 0, m);
    flvecApplyMat33(out, v, m);
}

/* Phase 0 clears the actor's held action bytes (when held) and makes it visible, then both phases wait for bit 0 of
   D_0048AD94 and advance the room route script phase. */
void idle_until_global_4b9c04_bit_one_then_advance_room_route_phase_candidate(Thing *t) {
    ScenView *v = (ScenView *)t;

    switch (v->phase) {
    case 0:
        if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
            if (v->held != 0) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->heldB = 0;
            }
            v->held = 0;
            t->visible = 1;
        }
        v->phase++;
    case 1:
        if (D_0048AD94[0] & 1) {
            advance_room_route_script_phase_and_clear_local_subphase_state_candidate(t);
        }
        return;
    }
}

/* Sends the scene acknowledgement tuple (kind 0x10 and five halfwords) when the session sub-mode is 1 or 2 and the
   local slot has not acknowledged, then applies the acknowledgement locally. */
void optionally_send_scene_ack_tuple_then_apply_local_ack_candidate(u16 *ack) {
    u8 m[0x10];

    if (is_session_submode_1_or_2() == 1 && test_local_scene_acknowledgement_bit(D_0048BF7D[0]) == 0) {
        m[0] = 0;
        m[1] = 0x10;
        *(u16 *)(m + 4) = ack[0];
        *(u16 *)(m + 6) = ack[1];
        *(u16 *)(m + 8) = ack[2];
        *(u16 *)(m + 10) = ack[3];
        *(u16 *)(m + 12) = ack[4];
        func_001AF000(6, m, 0, 4);
    }
    mark_player_has_item(D_0048BF7D[0], ack);
}

/* Creates a callback task bound to the room script model named by args[0] (through the script's byte table at
   0x8004), with the task's fields filled from the other script arguments. */
s32 script_op_create_resource_callback_task_6b7000(u8 *args) {
    u8 *e;
    u8 *w;

    if ((e = create_callback_task(0, tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate)) != NULL) {
        w = D_00306590.script + 0x8000;
        e[6] = (*(u8 **)(w + 4))[args[0]];
        bind_model_slot_to_external_pose_and_copy_current_pose(e[6], e + 0x30);
        e[4] = *(s32 *)(args + 4);
        *(u8 **)(e + 0x24) = w + (*(s32 **)(w + 0x10))[args[8]];
        *(s16 *)(e + 0x10) = *(s32 *)(args + 0xC);
    }
    return 0;
}

/* Traces a segment 100 units along the actor's support direction (0xD00) and, when the hit is a floor contact (kind
   bits 0 and 20), snaps the position to the hit offset by that direction and copies it to the previous position. */
void snap_actor_6d_to_support_trace_plus_alignment_vector_candidate_006A0CC0(Thing *t) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    DirView *v = (DirView *)t;

    to[0] = t->pos[0] - 100.0f * v->dir[0];
    to[1] = t->pos[1] - v->dir[1];
    to[2] = t->pos[2] - 100.0f * v->dir[2];
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(t->pos, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
        func_003404F0(t->pos, hit, v->dir);
        *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    }
}

/* Refreshes the cached offset to the target (0xCB0) and its turn (0xCC0) and returns 1 when the target is within
   500 units; only for a target of class 1 and kind 0 to 5 when the actor has no pending flag. */
s32 test_actor_6d_cached_target_class_one_within_500_candidate(Thing *t) {
    TargetView *v = (TargetView *)t;
    s32 r = 0;
    f32 len;

    if (FIELD(t, u8, 0xBA3) == 0 && FIELD(t, u8, 0xCCB) == 0 && FIELD(t, u8, 0xCC2) == 1) {
        switch (FIELD(t, u8, 0xCC3)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            func_00340560(v->delta, v->from, t->pos);
            len = flvecCalcLength(v->delta);
            v->turn = v->headingTo - t->rot[1];
            if (!(len < 500.0f)) {
                return 0;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Phase 0 clears the actor's held action bytes (when held) and makes it visible, then both phases wait for bit 25
   of D_0048AD9C and advance the scenario sequence. */
void tick_actor_6d6de0_scenario16_wait_for_flag_candidate(Thing *t) {
    ScenView *v = (ScenView *)t;
    s32 flags;

    switch (v->phase) {
    case 0:
        if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
            if (v->held != 0) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->heldB = 0;
            }
            v->held = 0;
            t->visible = 1;
        }
        v->phase++;
    case 1:
        flags = D_0048AD9C[0];
        if (flags & 0x02000000) {
            advance_actor_6d6de0_scenario_sequence_clear_substates(t, flags);
        }
        return;
    }
}

typedef struct {
    u8 unk0[0xA];
    s8 unkA;
    u8 unkB;
    u8 unkC[0x20C - 0xC];
    f32 unk20C;
    u8 unk210;
    s8 unk211;
    u8 unk212[0xBA8 - 0x212];
    f32 unkBA8;
    u8 unkBAC[0xC83 - 0xBAC];
    u8 unkC83;
    u8 unkC84[4];
    u8 unkC88[0xF80 - 0xC88];
    s32 unkF80;
} FrameReqView;
typedef struct {
    u8 unk0[2];
    u8 item;
    u8 unk3[0x24 - 3];
    s16 unk24;
} FrameReqSlot;
s32 animation_event_crosses_frame_candidate_00543460(f32 frame, f32 speed, s32 layer);
s8 Char_UseItem(void *o, s32 mode, u8 item, u8 other, s32 holder);
void *ItemSlot_GetInfo(u8 item);
void tick_actor_animation_tracks_candidate(f32 speed, void *o);

/* Advances the actor's frame request: uses the item when the event frame is crossed, then settles the action byte. */
void advance_actor_frame_request_and_select_completion_phase_b_candidate(FrameReqView *o, FrameReqSlot *s, s8 act);
#ifdef NON_MATCHING   /* 1 word fewer and a few shifted: the 00543460 call sets its int argument in a0 instead of a1, and the final if-chain puts the lui of 0x48BF7D into a delay slot rather than after the branch */
void advance_actor_frame_request_and_select_completion_phase_b_candidate(FrameReqView *o, FrameReqSlot *s, s8 act) {
    if (animation_event_crosses_frame_candidate_00543460(o->unk20C, 1.0f, 1) != 0) {
        switch (Char_UseItem(o, 0, s->item, o->unkC84[o->unkC83], 1)) {
        case 3:
            o->unkB = 0xFF;
            break;
        default:
            break;
        }
    }
    tick_actor_animation_tracks_candidate(o->unkBA8, o);
    if (o->unk211 & 0x40) {
        if (s->unk24 == ((s16 *)ItemSlot_GetInfo(s->item))[4] || o->unkB == 0xFF) {
            o->unkB = 0xFF;
            o->unkA = act;
        } else if (((u8 *)o)[3] == D_0048BF7D[0] && !(o->unkF80 & 0x800)) {
            o->unkB = 0xFF;
            o->unkA = act;
        }
    }
}
#endif

typedef struct {
    u8 pad0[0x20C];
    f32 unk20C;
    u8 pad210;
    s8 unk211;
} UseMotionView;

void advance_actor_frame_request_and_select_completion_phase_c_candidate(DrawObjFull *o, ItemSlot *it, s8 nextAct);
#ifdef NON_MATCHING   /* 1 word: the original leaves a nop in the delay slot of the kind compare branch and loads the global's lui after it; mine fills that slot with the lui */
void advance_actor_frame_request_and_select_completion_phase_c_candidate(DrawObjFull *o, ItemSlot *it, s8 nextAct) {
    UseMotionView *v = (UseMotionView *)o;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, v->unk20C, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->unkC84[o->unkC83], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    tick_actor_animation_tracks_candidate(o, o->unkBA8);
    if (v->unk211 & 0x40) {
        if (it->unk24 == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (D_0048BF60.unk1D == o->kind && !(o->ctrl.cur & 0x800)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        }
    }
}
#endif
