// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > game flow > room change > room_change.c */
/* GAME.BIN: the game's main task (slot 4) and its top-level states. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

/* After the event: the pools are reset and each character gets its player's id (offline, all of
   them get ours); Options.unk1E is the table entry for our id. */

typedef struct {
    u8 unk0[0x280];
    u8 players[4][3];   /* 0x280: (byte 1) the player's id */
} ScenePlayers;

/* A 2D sprite (12 bytes): its picture (D_006D8F80), or (kind not 0) a plain box. */
typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Sprite2;

typedef struct {
    s32 tex;
    u16 u;
    u16 v;
    u16 w;
    u16 h;
} SpritePicW;          /* a picture: its texture (in D_0023BEA4's table) and where in it */

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} SpriteQuad;

typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} SpriteBox;

typedef struct {
    u16 id;
    u8 unk2[10];
} Entry358F00;

/* D_0023BEA4's work as func_005D2170 reads it. */
typedef struct {
    u8 unk0[0x31C];
    u16 unk31C;         /* 0x31C: counts 0 to 0x1F, a step per sprite drawn */
    u8 unk31E[0x525 - 0x31E];
    u8 unk525;          /* 0x525: a bit per entry */
    s8 unk526;          /* 0x526: how many entries count */
    u8 unk527[0x530 - 0x527];
    s32 unk530[3];      /* 0x530: per entry (2: does not count) */
} Work23BEA4;

extern u8 D_00306659[];         /* (Options) how the title is entered next */
extern s32 D_0023BE98;
extern u32 D_0023BE14;          /* players */
extern u32 D_003064D0[];        /* buttons pressed this frame (unsized: not $gp-relative) */
extern ScenePlayers D_0048AC10;
extern DrawObjFull D_00476DD0[];
extern u8 D_00825400[][3];      /* (online) the players: character, ... */
extern char *D_006DA350[];      /* room 1's music by our character: without Kevin */
extern char *D_006DA370[];      /* ... with Kevin */
extern char D_0070AEA0[];
extern char D_0070AEC0[];
extern char D_0070AEE0[];
extern SpritePicW D_006D8F80[];
extern u32 *D_0023BEA4;

extern s8 D_0048BF88[];
extern u8 D_0035FFFB[];         /* (the next room's) */
extern u8 D_0035FFFF[];
extern Entry358F00 D_00358F00[];        /* ends with id 999 */
extern char D_0070AC40[];
extern SpriteQuad D_006D8F60;
extern u8 D_006D9A78[];
extern Sprite2 D_006D9A60[];
extern SpritePicW D_006D98F0[];
extern char D_0070A7A0[];

void clear_two_scene_state_blocks(void);
void route_session_op_8101D0_or_811BB0(s32 a);
void initialize_model_part_record_arena(s32 count);
void set_callback_slot_cleanup(s16 slot, void (*onKill)(void));
void clear_float_overlay_state_and_status(void);
void func_005CD880(void);
void set_palette_entry_opaque(s32 i);
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void);
void func_006200C0(void);
void route_session_op_810200_or_811DE0(void);
void route_session_op_810840_or_812920(void);
void advance_queued_text_lifetimes(void);
void teardown_scenario_services_and_choose_runtime_mode_specific_callback_install_candidate(void);
void sequence_scenario_initial_primary_zero_mode_and_restore_admission_candidate(void);
void load_scenario_stage_resources_then_enter_active_primary_two_candidate(void);
void func_005CDA50(void);
void run_room_transition_step(void);
void sequence_six_phase_scenario_shutdown_restore_and_actor_reload_candidate(void);
void finish_scenario_primary_five_cleanup_and_request_primary_seven_candidate(void);
void request_scenario_exit_primary_c_when_control_byte_f9_set_candidate(void);
void func_005CE900(void);
void func_005CECA0(void);
void func_005D25D0(void);
void func_005D2A90(void);
void func_001B69A0();
void set_session_byte_3243CD(void);
void reset_pools_initialize_roster_and_session_actor_flags_candidate(void);
void prepare_current_scenario_resource_subsystems_candidate(void);
void func_005BA9D0(void);
void func_0034E9E0(void);
void start_owned_e3_mix_adx_on_channel_zero(s32 a);
s32 query_stream_channel_start_ready(s32 a);
void func_00349D00(void);
s32 func_0034A290(void);
s32 func_0034A2F0(void);
void conditionally_release_stream_start_wait(s32 a);
void func_00349E20(void);
void Script_RunRoomStart(void);
void func_005D2920(s16 a);
void Msg_ShowNext();           /* (s16, unused: one call passes nothing) */
void Msg_Finish(void);
void func_00349B40(void);
void func_005BDC80(void);
s32 get_session_mode_byte(void);
void route_registry_member_state_type_one_notice(s32 a);
void cancel_profile_fade_clear_fullscreen(void);
void refresh_room_selection_and_four_actor_room_ids_candidate(void);
int flSetRenderState(int state, u32 value);
void emit_textured_sprite_from_desc(SpriteQuad *q);
void net_flps0004(SpriteBox *b);
void load_actor_weapon_sound_bank_sync(DrawObjFull *obj);

/* Entering a room: its data, then everything in it. */
void close_sound_bank_loader(void);
void request_room_sound_variants_clear_pool(void);
void configure_stream_channel_level_ramp(s32 n, s32 a, s32 b);
s32 start_float_overlay_rise(s16 frames, u32 color);
void service_deferred_room_flag_clears(void);
s32 test_float_overlay_status_equals_63(void);
void pause_ADXT_channel(s32 n);
void stop_stream_channel(s32 n);
void service_scenario_gameplay_workers_with_signed_control_flag_and_late_phase_gate_candidate(void);
void func_00348DA0(void);
void collect_roster_for_cutscene_and_begin_scene_transition_candidate(void);
s32 func_005BDA70(void);
void update_active_transition_actors_in_fixed_and_linked_sets_candidate(u8 a);
void func_0064A6E0(void);
void apply_376cf0_to_eight_active_transition_actor_records_candidate(void);
void apply_pose_work_to_visible_transition_actor_sets_candidate(void);
void service_active_category_ten_model_records_in_fixed_sixteen_slot_bank(void);
void func_005BCBF0(void);
void release_actor_model_resource_slot_candidate(s32 slot, DrawObjFull *obj);
void release_motion_family0(void);
void reload_current_room_resources_and_publish_room_group_under_loading_gate_candidate(void);
void rescache_alloc_load_variantA(s32 id, void *buf);
void initialize_render_state_if_flag_clear(void);
void func_001CFC50(void);
void func_005BA2B0(void);

/* NOT USED BY FILE 2: its own is in game/game_flow/room_change/room_change_f2.c. */
void initialize_scenario_service_state_model_arena_and_cleanup_callback_candidate(void) {
    func_005BA2B0();
    clear_two_scene_state_blocks();
    D_00306590.unk0 = 1;
    D_0023BB94 = 0;
    set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0);
    initialize_model_part_record_arena(0x12C0);
    clear_float_overlay_state_and_status();
    D_00306590.unk10[2] = 0;
    route_session_op_8101D0_or_811BB0(0);
    set_callback_slot_cleanup(4, func_005CD880);
    D_00306659[0] = 1;
}

#ifdef VERSION_F2
s32 func_1AC0A0(void);
void func_1AC0F0(void);
void func_005CEED0(void);
void sequence_eight_phase_scenario_room_destination_resource_transition_candidate_005CF3D0(void);
void func_005CF640(void);
void func_005CEB70(void);
void func_005CFFF0(void);
void func_005D3A00(void);
void func_005D3D80(void);
void f2_func_005CE900(void);
#endif
void dispatch_scenario_phase(void) {
    route_session_op_810200_or_811DE0();
#ifdef VERSION_F2
    if (func_1AC0A0() == 0) {
#endif
    advance_queued_text_lifetimes();
    switch (D_0048BF60.state) {
    case 0:
        sequence_scenario_initial_primary_zero_mode_and_restore_admission_candidate();
        break;
    case 1:
        load_scenario_stage_resources_then_enter_active_primary_two_candidate();
        break;
    case 2:
#ifdef VERSION_F2
            func_005CEED0();
#else
        GameState_Playing();
#endif
        break;
    case 3:
#ifdef VERSION_F2
            sequence_eight_phase_scenario_room_destination_resource_transition_candidate_005CF3D0();
#else
        run_room_transition_step();
#endif
        break;
    case 4:
#ifdef VERSION_F2
            func_005CF640();
#else
        sequence_six_phase_scenario_shutdown_restore_and_actor_reload_candidate();
#endif
        break;
    case 5:
        finish_scenario_primary_five_cleanup_and_request_primary_seven_candidate();
        break;
    case 6:
        request_scenario_exit_primary_c_when_control_byte_f9_set_candidate();
        break;
    case 7:
        func_005CE900();
        break;
    case 8:
#ifdef VERSION_F2
            func_005CEB70();
#else
        func_005CDA50();
#endif
        break;
    case 12:
#ifdef VERSION_F2
            func_005CFFF0();
#else
        func_005CECA0();
#endif
        break;
    case 13:
#ifdef VERSION_F2
            func_005D3A00();
#else
        func_005D25D0();
#endif
        break;
    case 14:
#ifdef VERSION_F2
            func_005D3D80();
#else
        func_005D2A90();
#endif
        break;
    case 15:
#ifdef VERSION_F2
            f2_func_005CE900();
#else
        teardown_scenario_services_and_choose_runtime_mode_specific_callback_install_candidate();
#endif
        return;
    }
#ifdef VERSION_F2
    }
    func_1AC0F0();
#endif
    route_session_op_810840_or_812920();
}

void scenario_task_callback(Task *t) {
    switch (t->step) {
    case 0:
        initialize_scenario_service_state_model_arena_and_cleanup_callback_candidate();
        t->step++;
        break;
    case 1:
        dispatch_scenario_phase();
        break;
    }
}

void set_scenario_primary_and_clear_three_subphases_and_timer_candidate(s8 state) {
    D_0048BF60.state = state;
    D_0048BF60.step3 = 0;
    D_0048BF60.step2 = 0;
    D_0048BF60.step = 0;
    D_0048BF60.timer = 0;
}

/* State 0: the game starts. */
void sequence_scenario_initial_primary_zero_mode_and_restore_admission_candidate(void) {
    switch (D_0048BF60.step) {
    case 0:
        D_00306590.unk19 = 0;
        D_0023BE98 = 0;
        if (D_00306590.online == 1) {
            D_0048BF60.step++;
            break;
        }
        func_001B69A0(1);
        if (D_002F88B0[VER(0x20, 0x22)] != 0) {
            if (D_00306590.unk19 != 0) {
                D_0048BF60.unk29 = 0;
                D_00306590.unk19 = 0;
            }
            reset_pools_initialize_roster_and_session_actor_flags_candidate();
            func_0034E9E0();
            prepare_current_scenario_resource_subsystems_candidate();
            func_005BA9D0();
            set_scenario_primary_and_clear_three_subphases_and_timer_candidate(8);
        } else {
            if (D_00306590.unk19 != 0) {
                D_00306590.unk19 = 0;
                D_0048BF60.unk29 = 1;
            }
            set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xE);
        }
        AdxDelete__Fv();
        break;
    case 1:
        D_0048BF60.step++;
        break;
    case 2:
        set_session_byte_3243CD();
        func_001B69A0();
        if (D_00306590.unk19 != 0) {
            D_00306590.unk19 = 0;
            D_0048BF60.unk29 = 1;
        }
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(5);
        break;
    }
}
void initialize_scenario_from_launch_record_and_room_zero_candidate(GameState *g);

/* State 14: an event (a movie with the game paused behind it), then on to state 1. */
void func_005D2A90(void) {
    GameState *g = &D_0048BF60;
    u32 i;
    s32 n;

    switch (g->step) {
    case 0:
        initialize_scenario_from_launch_record_and_room_zero_candidate(g);
        D_0048BF60.unk29 = 0;
        reset_pools_initialize_roster_and_session_actor_flags_candidate();
        prepare_current_scenario_resource_subsystems_candidate();
        g->unkA = 0;
        g->unkC = 0;
        g->step++;
        break;
    case 1:
        if (get_session_mode_byte() == 1) {
            g->step += 5;
            break;
        }
        if (D_00306590.scenario != 1) {
            g->step += 5;
            break;
        }
        g->timer = 0;
        g->step++;
        start_owned_e3_mix_adx_on_channel_zero(1);
        break;
    case 2:
        if (query_stream_channel_start_ready(0) != 0) {
            D_00306590.unk3C =1;
            func_00349D00();
            g->step++;
        }
        break;
    case 3:
        if (func_0034A290() == 2) {
            conditionally_release_stream_start_wait(0);
            g->step++;
        }
        break;
    case 4:
        if (func_0034A2F0() == 0) {
            D_00306590.unk3C =0;
            func_00349E20();
            g->timer = 0x28;
            g->step++;
            break;
        }
        if (g->unkA == 1) {
            D_00306590.unk3C =0;
            func_00349E20();
            stop_three_stream_channels();
            g->timer = 0x5A;
            g->step++;
        }
        switch (D_003064D0[0] & 0x8000) {
        case 0:
            break;
        default:
            g->unkA = 1;
            break;
        }
        break;
    case 5:
        if (--g->timer == 0) {
            g->step++;
            stop_three_stream_channels();
        }
        break;
    case 6:
        Script_RunRoomStart();
        if (disabled_feature_query_zero(0x62) == 0 && D_0023BD7C != D_0023BD78) {
            func_005D2920(D_0023BD7C);
            g->step++;
            break;
        }
        for (;;) {
            if (D_0023BD7C == D_0023BD78) {
                break;
            }
            Msg_ShowNext(D_0023BD7C);
        }
        g->unk28 = 0;
        g->unkCA = 0;
        g->step += 3;
        g->unkC = 5;
        break;
    case 7:
        if (query_stream_channel_start_ready(1) != 0) {
            D_00306590.unk3C =1;
            if (D_0023BD7C != D_0023BD78) {
                Msg_ShowNext(D_0023BD7C);
                Msg_Finish();
                func_00349B40();
            }
            g->step++;
        }
        break;
    case 8:
        if (func_0034A2F0() == 0) {
            g->step++;
            g->unkC = 10;
            g->unk28 = 0;
            g->unkCA = 0;
            func_00349E20();
            stop_three_stream_channels();
            clear_resident_text_queue_work_only();
            break;
        }
        if (g->step2 == 0 && func_0034A290() == 2) {
            conditionally_release_stream_start_wait(1);
            g->step2 = 1;
        }
        func_005BDC80();
        if (get_session_mode_byte() == 1) {
            n = 0;
            for (i = 0; i < D_0023BE14; i++) {
                if (g->unkCB & (1 << i)) {
                    n++;
                }
            }
            if (n == D_0023BE14) {
                func_00349E20();
                stop_three_stream_channels();
                break;
            }
        } else if (g->unkC != 0) {
            func_00349E20();
            stop_three_stream_channels();
            break;
        }
        if (D_003064D0[0] & 0x8000) {
            if (get_session_mode_byte() == 1) {
                route_registry_member_state_type_one_notice(2);
            } else {
                g->unkC = 5;
            }
        }
        break;
    case 9:
        func_001BA7A0(6);
        if (--g->unkC == 0) {
            cancel_profile_fade_clear_fullscreen();
            refresh_room_selection_and_four_actor_room_ids_candidate();
            set_scenario_primary_and_clear_three_subphases_and_timer_candidate(1);
        }
        break;
    }
}

#pragma push

#pragma optimize_for_size off

/* Draws n sprites in color (blend mode 5, or 1 when opaque); the original's loop jumps to its
   test first, as pools.c's draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate. */
void func_005D1B20(Sprite2 *s, s32 n, u32 color, s32 opaque) {
    /* match: the loop is written with gotos because that form compiles to the original. */
    u32 tex;
    SpriteBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    SpritePicW *d;
    s32 i;

    i = 0;
    goto test;
loop: {
    if (s->kind == 0) {
        d = &D_006D8F80[s->id];
        tex = D_0023BEA4[d->tex + 3];
        qp = &q;
        if (tex != 0) {
            if (opaque == 0) {
                publish_combined_render_mode(4, 5);
            } else {
                publish_combined_render_mode(4, 1);
            }
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x6C, 0);
            admit_texture_palette_residency(1, &tex);
            flSetRenderState(4, tex);
            qp->x = s->x;
            qp->y = s->y;
            qp->w = s->w;
            qp->h = s->h;
            qp->color = color;
            if (s->flip) {
                qp->u0 = d->u + d->w - 1;
                qp->u1 = d->u;
                qp->v0 = d->v;
                qp->v1 = d->v + d->h - 1;
            } else {
                qp->u0 = d->u;
                qp->u1 = d->u + d->w - 1;
                qp->v0 = d->v;
                qp->v1 = d->v + d->h - 1;
            }
            emit_textured_sprite_from_desc(qp);
        }
    } else {
        publish_combined_render_mode(4, 5);
        b.x0 = s->x;
        b.y0 = s->y;
        b.x1 = b.x0 + s->w;
        b.y1 = b.y0 + s->h;
        b.color = color;
        net_flps0004(&b);
    }
    i++;
    s++;
}
test:
    if (i < n) {
        goto loop;
    }
}

/* Draws n sprites in color using an explicit picture UV rectangle (or solid boxes when kind is nonzero). */
void RoomChange_DrawSprites(Sprite2 *s, SpritePicW *d, s32 n, u32 color, s32 opaque) {
    /* match: kept in the optimize_for_size off block and written with gotos to match the original loop. */
    u32 tex;
    SpriteBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    s32 i;

    i = 0;
    goto test;
loop: {
    if (s->kind == 0) {
        tex = D_0023BEA4[d->tex + 3];
        qp = &q;
        if (tex != 0) {
            if (opaque == 0) {
                publish_combined_render_mode(4, 5);
            } else {
                publish_combined_render_mode(4, 1);
            }
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x6C, 0);
            admit_texture_palette_residency(1, &tex);
            flSetRenderState(4, tex);
            qp->x = s->x;
            qp->y = s->y;
            qp->w = s->w;
            qp->h = s->h;
            qp->color = color;
            if (s->flip) {
                qp->u0 = d->u + d->w - 1;
                qp->u1 = d->u;
                qp->v0 = d->v;
                qp->v1 = d->v + d->h - 1;
            } else {
                qp->u0 = d->u;
                qp->u1 = d->u + d->w - 1;
                qp->v0 = d->v;
                qp->v1 = d->v + d->h - 1;
            }
            emit_textured_sprite_from_desc(qp);
        }
    } else {
        publish_combined_render_mode(4, 5);
        b.x0 = s->x;
        b.y0 = s->y;
        b.x1 = b.x0 + s->w;
        b.y1 = b.y0 + s->h;
        b.color = color;
        net_flps0004(&b);
    }
    i++;
    s++;
}
test:
    if (i < n) {
        goto loop;
    }
}

#pragma pop

/* Kevin (character 1) is playing. */
s32 func_005D2860(void) {
    s32 i;

    if (get_session_mode_byte() == 1) {
        for (i = 0; i < 4; i++) {
            if (D_00825400[i][0] == 1) {
                return 1;
            }
        }
        return 0;
    }
    for (i = 0; i < D_0023BE14; i++) {
        if (D_00476DD0[i].unkB98 == 1) {
            return 1;
        }
    }
    return 0;
}

/* The music for the rooms that start with some (the event's arg is unused). */
void func_005D2920(s16 a) {
    switch (D_00306590.scenario) {
    case 1:
        if (func_005D2860() == 0) {
            prepare_stream_channel_afs_start(1, 0, (s32)D_006DA350[D_00476DD0[D_0048BF60.unk1D].unkB98], 0);
        } else {
            prepare_stream_channel_afs_start(1, 0, (s32)D_006DA370[D_00476DD0[D_0048BF60.unk1D].unkB98], 0);
        }
        break;
    case 2:
        break;
    case 0x1C:
        prepare_stream_channel_afs_start(1, 0, (s32)D_0070AEA0, 0);
        break;
    case 0x23:
        prepare_stream_channel_afs_start(1, 0, (s32)D_0070AEC0, 0);
        break;
    case 0x29:
        prepare_stream_channel_afs_start(1, 0, (s32)D_0070AEE0, 0);
        break;
    }
}

void refresh_room_selection_and_four_actor_room_ids_candidate(void) {
    s32 i;
    u8 id;

    reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
    func_006200C0();
    func_005BA9D0();
    if (D_0023BB98 == 0) {
        id = D_0048AC10.players[D_0048BF60.unk1D][1];
        if (id != 0) {
            D_00306590.unk1C = id;
            for (i = 3; i >= 0; i--) {
                D_00476DD0[i].unk1E2 = D_0048AC10.players[i][1];
            }
        } else {
            for (i = 3; i >= 0; i--) {
                D_00476DD0[i].unk1E2 = D_00306590.unk1C;
            }
        }
    }
    D_00306590.unk1E = D_0048AEB0[D_00306590.unk1C];
}
void reload_current_scene_and_reinitialize_roster_actor_bindings_candidate(void);

#ifdef VERSION_F2
void func_1B2B20(void);
void func_006965E0(void);
void func_00662DC0(void);
void rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate(void);
void func_006897A0(void);
void func_006402B0(void);
void func_00688AE0(void);
void func_00651340(void);
void Players_Update(void);
void func_00346810(void);
void func_00346900(void);
void func_00346990(void);
void postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate(void);
void func_00651660(void);
void func_34AC40(void);
void func_1B8E30(void);
void func_006BA8C0(void);
void flCompact(void);
void func_006AB4E0(s32 n);
void func_1DABC0(DrawObjFull *o);
#endif
void finalize_room_loading_and_recreate_actor_resource_instances_candidate(void);

/* State 1's start: the room, then a fade in. */
void load_scenario_stage_resources_then_enter_active_primary_two_candidate(void) {
    D_00306590.unk10[2] = 1;
    D_0048BF60.unk64 = 1;
    reload_current_scene_and_reinitialize_roster_actor_bindings_candidate();
    finalize_room_loading_and_recreate_actor_resource_instances_candidate();
    D_0048BF60.unk64 = 0;
    func_00345480();
    start_float_overlay_fall(0x10, 0xFF000000);
    set_scenario_primary_and_clear_three_subphases_and_timer_candidate(2);
    AdxDelete__Fv();
    select_font6_reset_text_workspace();
    D_00306590.unk10[2] = 0;
}
void hide_roster_and_teardown_room_resources_by_transition_flags_candidate(void);

/* State 4: changing rooms: (0) out with a fade (or straight to 2 for a cut), (1) until the
   streams stop, (2) the old room goes, (3) the new one loads (func_005BDA70) and fades in, (4)
   online until everyone's there (else on to 5), (5) the room starts: the characters, the items,
   the fade in, back to state 2. */
void sequence_six_phase_scenario_shutdown_restore_and_actor_reload_candidate(void) {
    GameState *g = &D_0048BF60;
    DrawObjFull *p;
    s32 i;

    switch (D_0048BF60.step) {
    case 0:
        g->timer = 0;
        request_room_owner_by_session_mode(D_0048BF60.unk1D);
        close_sound_bank_loader();
        if ((s8)g->unk65 != 0) {
            g->step = 2;
            break;
        }
        request_room_sound_variants_clear_pool();
        configure_stream_channel_level_ramp(0, 0, 10);
        configure_stream_channel_level_ramp(1, 0, 10);
        start_float_overlay_rise(0x10, 0xFF000000);
        service_deferred_room_flag_clears();
        g->step++;
        break;
    case 1:
        if (test_float_overlay_status_equals_63() != 0) {
            set_palette_entry_opaque(0);
            func_00341B20();
            pause_ADXT_channel(0);
            stop_stream_channel(1);
            stop_stream_channel(2);
            flSndAllStop();
            g->step++;
            break;
        }
        service_scenario_gameplay_workers_with_signed_control_flag_and_late_phase_gate_candidate();
        break;
    case 2:
        pause_ADXT_channel(0);
        stop_stream_channel(1);
        stop_stream_channel(2);
        flSndAllStop();
        request_room_sound_variants_clear_pool();
        func_00348DA0();
        collect_roster_for_cutscene_and_begin_scene_transition_candidate();
        if (D_0048BF88[0] == 0) {
            start_float_overlay_rise(0x10, 0xFF000000);
            g->step = 4;
            break;
        }
        select_font6_reset_text_workspace();
        g->step++;
        break;
    case 3:
        if (func_005BDA70() != 0) {
            start_float_overlay_rise(1, 0xFF000000);
            g->step++;
        }
        if (D_0035FFFF[0] != 1) {
            update_active_transition_actors_in_fixed_and_linked_sets_candidate(D_0035FFFF[0]);
            func_006897A0();
            func_0064A6E0();
            apply_376cf0_to_eight_active_transition_actor_records_candidate();
            func_00346900();
            func_00346990();
            apply_pose_work_to_visible_transition_actor_sets_candidate();
            apply_model_style_override_and_advance_interaction_records_candidate();
            service_active_category_ten_model_records_in_fixed_sixteen_slot_bank();
            func_005437C0();
            CpSnd_pause_on();
            run_four_active_large_callbacks();
        }
        break;
    case 4:
        if (g->unk29 != 0) {
            func_005BCBF0();
            g->unkA6 = 1;
            g->unkA7 = 0;
            D_00306590.scenario = D_0035FFFB[0];
            route_session_op_810AC0_or_812B80();
            set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xC);
            stop_port_zero_controller_vibration();
            break;
        }
        if (g->unkA7 != 0) {
            func_005BCBF0();
            g->unkA6 = 1;
            g->unk29 = 1;
            D_00306590.scenario = D_0035FFFB[0];
            route_session_op_810AC0_or_812B80();
            set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xC);
            stop_port_zero_controller_vibration();
            break;
        }
        func_00341B20();
        set_palette_entry_opaque(0);
        g->step++;
        break;
    case 5:
        reset_room_entity_payload_and_owner_change_queue_counts();
        for (p = D_00476DD0, i = 0; i < 8; p++, i++) {
            release_actor_model_resource_slot_candidate(i, p);
        }
        release_motion_family0();
        hide_roster_and_teardown_room_resources_by_transition_flags_candidate();
        func_005BCBF0();
        D_0048BF50[0] = 0;
        if ((s8)g->unk65 != 0) {
            g->unk65 = 0;
            refresh_room_selection_and_four_actor_room_ids_candidate();
        } else {
            g->unk2B = 1;
        }
        if (D_0048BF60.unk37 == 0) {
            g->unk37 = 3;
        }
        reload_current_room_resources_and_publish_room_group_under_loading_gate_candidate();
        D_00306590.unk18 = 0;
        for (p = D_00476DD0, i = 0; i < 8; p++, i++) {
            load_actor_weapon_sound_bank_sync(p);
        }
        Players_Update();
        func_006897A0();
        func_00346900();
        func_00346990();
        start_float_overlay_fall(0x10, 0xFF000000);
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(2);
        AdxDelete__Fv();
        select_font6_reset_text_workspace();
        ItemSlot_ClearAllReservations();
        service_room_entity_owner_changes_and_flush_queued_payloads();
        break;
    }
}

/* The index of id in D_00358F00; 999 when it is not there. */
u16 func_005D1FF0(u16 id) {
    u16 r = 999;
    u16 i;
    s32 cur;

    for (i = 0; (cur = D_00358F00[i].id) != 999; i++) {
        if (id == cur) {
            r = i;
            break;
        }
    }
    return r;
}

/* Counts in unk526 of D_0023BEA4's work the first three entries whose bit of unk525 is set and
   whose unk530 word is not 2. */
void func_005D2170(void) {
    u16 i;

    ((Work23BEA4 *)D_0023BEA4)->unk526 = 0;
    for (i = 0; i < 3; i++) {
        if (((Work23BEA4 *)D_0023BEA4)->unk525 & (1 << i)) {
            if (((Work23BEA4 *)D_0023BEA4)->unk530[i] != 2) {
                ((Work23BEA4 *)D_0023BEA4)->unk526++;
            }
        }
    }
}

/* Loads the picture named D_0070AC40 as resource 0x2600 unless it is loaded already. */
void func_005D21E0(void) {
    void *buf;

    if (rescache_lookup_current(0x2600) == 0) {
        buf = (void *)D_00306590.unk4C;
        if (gfx_decode_image_dispatch(D_0070AC40, buf, 1, 0) != 0) {
            rescache_alloc_load_variantA(0x2600, buf);
        }
    }
}

/* Draws the quad D_006D8F60 with resource 0x4000's texture when that is loaded. */
void func_005CEBF0(void) {
    u32 tex;

    tex = rescache_lookup_current(0x4000);
    if (tex != 0) {
        set_palette_entry_opaque(0);
        initialize_render_state_if_flag_clear();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        admit_texture_palette_residency(1, &tex);
        flSetRenderState(4, tex);
        publish_combined_render_mode(4, 5);
        emit_textured_sprite_from_desc(&D_006D8F60);
    }
}

/* Draws the picture D_006D9A78 (0x20 by 0x19) and the two sprites of D_006D9A60, and steps the
   work's unk31C. */
void func_005D2050(void) {
    SpritePicW at;

    at.tex = 5;
    at.u = ((Work23BEA4 *)D_0023BEA4)->unk31C;
    at.w = 0x20;
    at.h = 0x19;
    at.v = 0;
    RoomChange_DrawSprites((Sprite2 *)D_006D9A78, &at, 1, 0xFF804000, 0);
    func_005D1B20(D_006D9A60, 2, -1, 0);
    ((Work23BEA4 *)D_0023BEA4)->unk31C = (((Work23BEA4 *)D_0023BEA4)->unk31C + 1) & 0x1F;
}

/* Draws picture n + 5 of D_006D98F0 (0x20 square) and steps the work's unk31C. */
void func_005D20E0(u16 n) {
    SpritePicW at;

    at.tex = 5;
    at.u = ((Work23BEA4 *)D_0023BEA4)->unk31C;
    at.w = 0x20;
    at.h = 0x20;
    at.v = 0;
    RoomChange_DrawSprites((Sprite2 *)&D_006D98F0[n + 5], &at, 1, 0xFF804000, 0);
    ((Work23BEA4 *)D_0023BEA4)->unk31C = (((Work23BEA4 *)D_0023BEA4)->unk31C + 1) & 0x1F;
}

/* func_001CFC50, then loads the picture named D_0070A7A0 as resource 0x4000 unless it is loaded
   already. */
void func_005CEB60(void) {
    void *buf;

    func_001CFC50();
    if (rescache_lookup_current(0x4000) == 0) {
        buf = (void *)D_00306590.unk4C;
        if (gfx_decode_image_dispatch(D_0070A7A0, buf, 1, 0) != 0) {
            rescache_alloc_load_variantA(0x4000, buf);
        }
    }
}
