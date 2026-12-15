/* GAME.BIN (File 1 only): actor ticks, light and effect constructors, the menu player cycle and its backdrop pass (run 10, second batch) */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "uiscreen.h"

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    u8 pad12[4];
    s16 unk16;
} PlaceView;
u16 func_001ADEF0(s32 n);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(void *rec, s8 *seq);
s8 sample_first_route_point_with_unrestricted_following_node_candidate(f32 *pos, s32 to, s8 from);
s8 lookup_direct_or_recursive_route_neighbor_and_edge_candidate(s8 from, s32 to, u8 *next);
s8 find_nearest_route_point_index_for_neighbor_filters_candidate(f32 *pos, s32 to, s8 a, s8 b);
s8 sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(f32 *pos, s32 to, s8 a, s8 b, s32 c);
void seed_record_route_work_timer(u8 *rec, void *place);
void send_type3a_record_state_auxiliary_position_event_candidate(void *e, s32 to, s32 edge, s16 r);
void write_record40_and_optionally_send_type39_event_candidate(u8 *rec, u8 value);
typedef struct {
    f32 color[4];
    f32 unk10[4];
    f32 pos[3];
    f32 range;
    f32 reach;
} LightDef;
extern LightDef D_006EC1B0;
void *create_callback_task(void *owner, void *fn);
s32 allocate_lighting_primary_record(LightDef *def, u8 group, u8 kind);
void func_005A7D70(void);
extern LightDef D_006EC1F0;
s32 allocate_lighting_auxiliary_record(LightDef *def, u8 group);
f32 query_floor_height_and_return_class_with_local_scratch_candidate(const f32 *p, u8 *sub, s32 want);
void func_005A7B30(void);
extern LightDef D_006EC130;
typedef struct {
    u8 pad[0x175];
    u8 group;
} GroupView;
extern LightDef D_006EC0F0;
void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, Thing *t, s32 mode, s32 sound, f32 speed);
void wait_global4_then_resolve_target_enqueue(Thing *t);
void start_motion_six_then_wait_fcc(Thing *t);
void func_00692560(Thing *t);
void func_00692820(Thing *t);
void func_00692A20(Thing *t);
typedef struct {
    s16 v[4];
} Rot4;
extern void (*D_006FE380[])(Thing *t);
extern s32 D_006FE498[];
extern s32 D_0023B1A0[2];
void flmatInit(f32 *m);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void flmatSetTrans(f32 x, f32 y, f32 z, f32 *m);
void *memset(void *p, s32 c, u32 n);
typedef struct {
    u8 v;
    u8 pad[0x10DF];
} Byte10E0;
extern Byte10E0 D_0047731F[];
extern u8 D_0048BF7D[];
extern u8 *D_00720B84[];
extern u8 D_006FFD00[];
extern u8 D_006FFD68[];
extern u8 D_006FFDD0[];
void flSetRenderState(s32 state, void *value);
void emit_full_viewport_color_packet(s32 a, s32 b);
void func_00345800(void);
void func_00345740(void);
void func_006B6CA0(u8 *out, u8 *src, s32 flag, s32 c);
void func_003424B0(u8 *p);
void initialize_actor_6d6de0_command_fields(void);
void start_actor_6d6de0_related_record_retry(void);
void tick_actor_6d6de0_normal(void);
void actor_6d6de0_command_transition_poll(void);
void actor_6d6de0_saved_transform_restore(void);
void actor_6d6de0_route_transfer_adapter(void);
void actor_6d6de0_related_record_retry(void);
void actor_6d6de0_primary_four_original_noop(void);
void service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Thing *t);
void flush_queued_actor_control_publication_candidate(Thing *t);
void schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Thing *t);
void actor_command_post_update_original_noop(Thing *t);

/* Steps a record's route to the next node for the target, samples the next route point into the place (first and
   then jittered endpoint), restarts its work timer and publishes the type 3A and 39 state events; returns 0 when no
   neighbour exists. */
s32 advance_record_route_segment(u8 *rec, PlaceView *place, s32 to, s8 *seq) {
    u8 edge;
    f32 pos[3];
    s8 from;
    s8 a;

    if (lookup_direct_or_recursive_route_neighbor_and_edge_candidate(rec[0x22], to, &edge) < 0) {
        return 0;
    }
    advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(rec, seq);
    a = seq[rec[0x40] + 1];
    from = rec[0x22];
    if (a < 0) {
        a = seq[0];
    }
    place->unk16 = sample_first_route_point_with_unrestricted_following_node_candidate(pos, to, from);
    if (place->unk16 >= 0) {
        place->unk10 = find_nearest_route_point_index_for_neighbor_filters_candidate(pos, to, a, from);
        place->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, to, a, from, (s8)place->unk10);
    }
    seed_record_route_work_timer(rec, place);
    send_type3a_record_state_auxiliary_position_event_candidate(rec, (u8)to, edge, func_001ADEF0(1) & 7);
    write_record40_and_optionally_send_type39_event_candidate(rec, rec[0x40]);
    return 1;
}

/* Builds a light from the preset at D_006EC1B0 placed at pos, binds it to the actor's surface group (byte 0x175)
   and creates the callback task that holds the light record and the actor. */
void construct_actor_surface_tagged_orange(Thing *t, f32 *pos) {
    LightDef l = D_006EC1B0;
    u8 *task;

    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, func_005A7D70)) != NULL) {
        *(s32 *)(task + 0x28) = allocate_lighting_primary_record(&l, FIELD(t, u8, 0x175), 0);
        *(Thing **)(task + 0x24) = t;
    }
}

/* Builds a light from the preset at D_006EC1F0 placed at pos, looks up the surface class under pos and creates the
   callback task holding its primary and auxiliary records. */
void construct_dual_pool_blue_tinted_transient_light_from_surface_query_candidate(f32 *pos) {
    LightDef l = D_006EC1F0;
    u8 *task;
    u8 sub;

    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, func_005A7B30)) != NULL) {
        query_floor_height_and_return_class_with_local_scratch_candidate(pos, &sub, 0xFF);
        *(s32 *)(task + 0x28) = allocate_lighting_primary_record(&l, sub, 0);
        *(s32 *)(task + 0x24) = allocate_lighting_auxiliary_record(&l, sub);
    }
}

/* Same as the blue variant with the preset at D_006EC130. */
void construct_dual_pool_white_transient_light_from_point_surface_query_candidate(f32 *pos) {
    LightDef l = D_006EC130;
    u8 *task;
    u8 sub;

    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, func_005A7B30)) != NULL) {
        query_floor_height_and_return_class_with_local_scratch_candidate(pos, &sub, 0xFF);
        *(s32 *)(task + 0x28) = allocate_lighting_primary_record(&l, sub, 0);
        *(s32 *)(task + 0x24) = allocate_lighting_auxiliary_record(&l, sub);
    }
}

/* Builds a light from the preset at D_006EC0F0 placed at pos and creates the callback task holding its primary and
   auxiliary records for the actor's surface group (byte 0x175). */
void construct_positioned_dual_pool_transient(Thing *t, f32 *pos) {
    LightDef l = D_006EC0F0;
    u8 *task;

    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, func_005A7B30)) != NULL) {
        *(s32 *)(task + 0x28) = allocate_lighting_primary_record(&l, ((GroupView *)t)->group, 0);
        *(s32 *)(task + 0x24) = allocate_lighting_auxiliary_record(&l, FIELD(t, u8, 0x175));
    }
}

/* For motions 0x64-0x66, 0x6F/0x72 and 0x70/0x73 requests the frame-crossing sounds and collision events with the
   given playback speed. */
void dispatch_actor_6edec0_motion_timed_sounds_and_collision_events_candidate(Thing *t, f32 speed) {
    switch (FIELD(t, u16, 0x1F2)) {
    case 0x64:
    case 0x65:
    case 0x66:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 4, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3E, t, 0, 4, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7A, t, 0, 4, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB6, t, 0, 4, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD2, t, 0x32, 2, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(4, t, 0, 0x5E, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(2, t, 2, 0, speed);
        break;
    case 0x6F:
    case 0x72:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 4, 0, speed);
        break;
    case 0x70:
    case 0x73:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0x30, 2, speed);
        break;
    }
}

/* Room 8 runs one of four demo phase steps by the phase word at 0x1150; room 11 runs its waypoint cycle step. */
void dispatch_room8_four_demo_phases(Thing *t) {
    u16 room = t->scenario;

    if (room == 8) {
        switch (FIELD(t, s32, 0x1150)) {
        case 0:
            wait_global4_then_resolve_target_enqueue(t);
            return;
        case 1:
            start_motion_six_then_wait_fcc(t);
            return;
        case 2:
            func_00692560(t);
            return;
        case 3:
            func_00692820(t);
            return;
        }
    } else if (room == 11) {
        func_00692A20(t);
    }
}

/* Resets an actor to its spawn state: rebuilds the matrix from rotation and position, sets the init flags, clears the previous-frame copies and counters, runs the per-type setup from D_006FE380 and picks action 3 (no health) or 1. */
void func_006A4F80(Thing *t) {
    flmatInit(t->mtx);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    flmatSetTrans(t->pos[0], t->pos[1], t->pos[2], t->mtx);
    t->unk32 = 0xFF;
    t->unkC94 |= 0x1707;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    FIELD(t, s8, 0x551) = 0;
    FIELD(t, s8, 0x552) = 0;
    memset((u8 *)t + 0xBE8, 0, 4);
    memset(t->unkC, 0, 8);
    if (t->unk4 >= 3) {
        t->unk4 = 3;
    }
    D_006FE380[t->unk4](t);
    FIELD(t, s32, 0x1A8) = D_0023B1A0[FIELD(t, u8, 0xBAF)];
    FIELD(t, s32, 0x1D8) = D_006FE498[FIELD(t, u8, 0xBAE)];
    if (t->hp <= 0) {
        t->act[0] = 3;
        t->act[3] = 0;
        t->act[2] = 0;
        t->act[1] = 0;
    } else {
        t->act[0] = 1;
        t->act[3] = 0;
        t->act[2] = 0;
        t->act[1] = 0;
    }
}

/* Returns the next player in the menu's player list (forward when button bit 3 is held, else backward, skipping
   empty entries) after the selected one, or -1 when there is none. */
s32 func_006B3200(u16 buttons) {
    u8 *selp;
    s32 me;
    UiScreen *s;
    s32 k;
    s32 n;

    s = D_0023BFBC;
    selp = &s->sel;
    for (me = 0; me < 4; me++) {
        if (s->players[me] == *selp) {
            break;
        }
    }
    k = me;
    if (buttons & 8) {
        for (n = 0; n < 4; n++) {
            k = (k + 1) & 3;
            if (k == me) {
                break;
            }
            if (s->players[k] != 0xFF) {
                return s->players[k];
            }
        }
    } else {
        for (n = 0; n < 4; n++) {
            k = (k - 1) & 3;
            if (k == me) {
                break;
            }
            if (s->players[k] != 0xFF) {
                return s->players[k];
            }
        }
    }
    return -1;
}

/* When byte 0 of the menu state is 0: picks the record at 0x1CA0 of the menu state (or D_00720B84 when the local player's byte 0x54F is not 9), and if its first byte is set draws it with the shared render states and packet helpers. */
void func_006B6F00(void) {
    u8 buf[0x250];
    UiScreen *ui = D_0023BFBC;
    u8 *sel;

    if (ui->unk0[0] == 0) {
        if (D_0047731F[D_0048BF7D[0]].v == 9) {
            sel = (u8 *)ui + 0x1CA0;
        } else {
            sel = D_00720B84[0];
        }
        if (sel[0] != 0) {
            flSetRenderState(0x6C, (void *)1);
            emit_full_viewport_color_packet(0, 0);
            func_00345800();
            flSetRenderState(0x63, 0);
            flSetRenderState(0x67, (void *)-1);
            flSetRenderState(0xE, (void *)-1);
            flSetRenderState(0x5A, D_006FFD00);
            flSetRenderState(0x5B, D_006FFD68);
            flSetRenderState(0x5C, D_006FFDD0);
            func_006B6CA0(buf, sel, sel[0x4D] != 0, 0);
            func_003424B0(buf);
            func_00345740();
        }
    }
}

/* Runs the actor's command step selected by byte 0xFCF (0 to 7), then the resource and pose helpers, the queued
   control publication and the transition message scheduler. */
void update_actor_6d6de0_primary_command_dispatch_candidate(Thing *t) {
    switch (FIELD(t, s8, 0xFCF)) {
    case 0:
        initialize_actor_6d6de0_command_fields();
        break;
    case 1:
        start_actor_6d6de0_related_record_retry();
        break;
    case 2:
        tick_actor_6d6de0_normal();
        break;
    case 3:
        actor_6d6de0_command_transition_poll();
        break;
    case 5:
        actor_6d6de0_saved_transform_restore();
        break;
    case 6:
        actor_6d6de0_route_transfer_adapter();
        break;
    case 7:
        actor_6d6de0_related_record_retry();
        break;
    case 4:
        actor_6d6de0_primary_four_original_noop();
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(t);
    flush_queued_actor_control_publication_candidate(t);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(t);
    actor_command_post_update_original_noop(t);
}
