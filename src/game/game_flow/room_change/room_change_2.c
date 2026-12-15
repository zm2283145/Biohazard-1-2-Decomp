/* BOTH GAMES | game > game flow > room change > room_change_2.c */
/* Changing rooms, and the results screen. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "talkcond.h"
#include "item.h"
#include "effect.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"

extern u32 D_003064D0;          /* buttons pressed this frame */
extern u32 D_00306500;          /* buttons held */
extern DrawObjFull D_00476DD0[];
extern u16 D_0023BBA0;

s32 get_session_mode_byte(void);
void func_006AE930(void);
void reset_ui_aux_flags_and_callback(void);
void unregister_two_callback_render_functions(void);
void func_00341A70(void);
void Script_Update(void);
void func_0034B260(void);
void tick_registered_actor_collision_shapes_and_auxiliary_boundary_candidate(void);
void func_005A9D20(void);
void reset_and_transform_collision_points_for_eight_active_primary_actors_candidate(void);
void func_005ABB40(void);
void func_005ABB80(void);
void dispatch_active_callback_bank_zero_and_session_mode_extra_banks_candidate(void);
void update_resource_instance_list_and_conditional_followup_candidate(void);
void func_00551FF0(void);
void service_active_room_sounds(void);
void func_00602160(void);
void publish_changed_local_actor_action(void);
void advance_three_phase_control_gate(void);
void clr_eft_work(void);
void func_001B9140(s32 a);
void invalidate_local_registry_ownership(void);
void reload_current_scene_and_reinitialize_roster_actor_bindings_candidate(void);
void finalize_room_loading_and_recreate_actor_resource_instances_candidate(void);
void func_0034EBC0(void);
void func_0034F050(void);
void configure_stream_channel_level_ramp(s32 stream, s32 a, s32 frames);
s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 cmd, u8 *data, s32 a, s32 size);
extern u8 *D_0023BEA4;
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void);
u32 strlen(const char *s);
extern u8 D_00306659[];
extern u8 D_0030665B[];
extern GameState *D_0023AAD4;
extern GameState *D_0023BEA0;
extern s32 D_0023BE9C;
extern u8 D_0023C290;
extern s8 D_0048C029[];
extern u8 D_825400[];
void func_005D2390(void);
void clear_float_overlay_state_and_status(void);
void cancel_profile_fade_clear_fullscreen(void);
void start_letterbox_alpha_ramp(s32 a, s32 b);
void func_1CFC50(void);
void func_836F70(void);
s32 func_837040(void);
void func_005D21E0(void);
void func_1BA7A0(s32 a);
void func_1C0940(s32 a, s32 b);
void func_005D2270(void);
s32 func_1C0C20(void);
void func_005D2240(void);
s32 func_34CA70(void);
s32 func_34B0C0(s32 a);
void func_822300(void);
s32 func_822330(void);
u8 func_822940(void);
s32 func_8219A0(void);
void func_8219F0(s32 a);
void func_1B9140(s32 a);
void route_fixed_eight_byte_scenario_roster(void);
void route_scenario_rng_seed_reply_message(void);
void service_scenario_gameplay_workers_with_signed_control_flag_and_late_phase_gate_candidate(void);
s32 read_signed_scenario_gameplay_gate_byte(void);
s32 read_signed_scenario_transition_gate(void);
void PlayTime_Count(void);

/* Empty function. */
void func_005CD880(void) {
}

/* State 8: back in the room (after a movie, say). */
void func_005CDA50(void) {
    D_00306590.unk10[2] = 1;
    D_0048BF60.unk64 = 1;
    reload_current_scene_and_reinitialize_roster_actor_bindings_candidate();
    func_0034EBC0();
    D_002F88D0[0] = 0;
    finalize_room_loading_and_recreate_actor_resource_instances_candidate();
    D_0048BF60.unk64 = 0;
    func_00345480();
    func_0034F050();
    start_float_overlay_fall(0x10, 0xFF000000);
    set_scenario_primary_and_clear_three_subphases_and_timer_candidate(2);
    AdxDelete__Fv();
    select_font6_reset_text_workspace();
    D_00306590.unk10[2] = 0;
}

/* likely: yn_proxy_wk_load (low; automodellista near match, 1 of 15 words differ) */
void func_005CDAD0(void) {
    func_006AE930();
    reset_ui_aux_flags_and_callback();
    clear_resident_text_queue_work_only();
    stop_port_zero_controller_vibration();
    unregister_two_callback_render_functions();
}

/* Whether the map can't be opened now. */
s32 func_005CDB10(s32 unused) {
    if (FIELD(&D_0048BF60, u8, 0xC7) != 0) {
        return 0;
    }
    if (D_0048BF60.unkA7 != 0) {
        return 1;
    }
    if (D_0048BF60.unkBD != 0) {
        return 1;
    }
    if (D_0048BF60.unkB9 & 1) {
        return 1;
    }
    return D_00476DD0[0].unk54F == 0x43;
}

/* State 2: playing (or the map, while unkC4). */
#ifdef NON_MATCHING /* not matching: 207 instructions differ (original: 171) */
void GameState_Playing(void) {
    if (D_0048BF60.unkC4 != 0) {
        func_006AE420(4, D_0048BF60.unk1D);
        gameplay_ui_update_dispatch();
        if (FIELD(&D_0048BF60, u8, 0xC7) == 2) {
            func_005CDAD0();
            clr_eft_work();
            func_001B9140(3);
            set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xF);
            return;
        }
        goto map;
    }
    service_scenario_gameplay_workers_with_signed_control_flag_and_late_phase_gate_candidate();
    if (read_signed_scenario_gameplay_gate_byte() != 0) {
        invalidate_local_registry_ownership();
        func_005CDAD0();
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(4);
        return;
    }
    if (read_signed_scenario_transition_gate() != 0) {
        func_005CDAD0();
        stop_three_stream_channels();
        flSndAllStop();
        route_session_op_810AC0_or_812B80();
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xC);
        return;
    }
    PlayTime_Count();
    D_0048BF60.unk18++;
    if (D_00306590.unk18 != 0) {
        func_006AE930();
        reset_ui_aux_flags_and_callback();
        D_0048BF60.unk2B = 1;
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(3);
        if (is_idle() == 0) {
            if (FIELD(&D_00306590, u8, 0xB7) != 0) {
                D_0048BF60.unk18 += 150;
            } else {
                D_0048BF60.unk18 += 360;
            }
        }
    }
    if (disabled_feature_query_zero(0x52) != 0 && (D_00306500 & 0x100)) {
        D_0048BF60.unk29 = 1;
    }
    if (D_0048BF60.unk29 != 0) {
        D_0048BF60.unk2B = 1;
        D_0048BF60.unkA6 = 1;
        func_005CDAD0();
        route_session_op_810AC0_or_812B80();
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xC);
        return;
    }
map:
    if (get_session_mode_byte() != 1 && D_0023BB98 == 0) {
        if (FIELD(&D_0048BF60, u8, 0xC7) == 1) {
            D_0048BF60.unkC4 = 1;
        } else if (func_005CDB10(1) == 0) {
            if (D_003064D0 & 0x4000) {
                if (D_0048BF60.unkC4 != 0) {
                    func_006AE930();
                }
                D_0048BF60.unkC4 ^= 1;
            }
        } else {
            if (D_0048BF60.unkC4 != 0) {
                func_006AE930();
            }
            D_0048BF60.unkC4 = 0;
        }
    }
}
#endif

/* A frame of the game. */
void service_scenario_gameplay_workers_with_signed_control_flag_and_late_phase_gate_candidate(void) {
    reset_room_entity_payload_and_owner_change_queue_counts();
    func_00341A70();
    Script_Update();
    if (read_signed_scenario_gameplay_gate_byte() != 0) {
        func_0034B260();
        return;
    }
    rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate();
    Players_Update();
    func_00651340();
    func_006897A0();
    tick_registered_actor_collision_shapes_and_auxiliary_boundary_candidate();
    func_005A9D20();
    func_00346810();
    func_00346900();
    func_00346990();
    postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate();
    func_00651660();
    reset_and_transform_collision_points_for_eight_active_primary_actors_candidate();
    func_005ABB40();
    func_005ABB80();
    tick_camera_override_modes_effect_tasks();
    dispatch_active_callback_bank_zero_and_session_mode_extra_banks_candidate();
    apply_model_style_override_and_advance_interaction_records_candidate();
    update_resource_instance_list_and_conditional_followup_candidate();
    func_00551FF0();
    func_005437C0();
    CpSnd_pause_on();
    run_four_active_large_callbacks();
    gameplay_ui_update_dispatch();
    service_active_room_sounds();
    Talk_Update();
    if (D_0023BB94 == 0) {
        RoomObj_BuildBlockedGrid();
        func_00602160();
        service_linked_contact_packets_dispatch();
        service_room_entity_owner_changes_and_flush_queued_payloads();
        publish_changed_local_actor_action();
        advance_three_phase_control_gate();
        func_0034B260();
    }
}

/* Returns the gameplay gate byte of the session settings. */
s32 read_signed_scenario_gameplay_gate_byte(void) {
    return D_0048BF60.unk28;
}

/* Returns the transition gate byte of the session settings. */
s32 read_signed_scenario_transition_gate(void) {
    return D_0048BF60.unkA6;
}

/* The play time (frames at 60 a second, twice as fast with Options.unkC). */
void PlayTime_Count(void) {
    GameState *g = &D_0048BF60;
    u8 n;

    if (D_00306590.unkC != 0) {
        n = 2;
    } else {
        n = 1;
    }
    g->timeF += n;
    if (g->timeF >= 60) {
        g->timeF -= 60;
        g->timeS = (g->timeS + 1) % 60;
        if (g->timeS == 0) {
            g->timeM = (g->timeM + 1) % 60;
            if (g->timeM == 0) {
                g->timeH = (g->timeH + 1) % 100;
            }
        }
    }
}

/* Loads the room again: model slots, scene, actors and their resources, with Options.unk10[2] set meanwhile. */
void reload_current_room_resources_and_publish_room_group_under_loading_gate_candidate(void) {
    D_00306590.unk10[2] = 1;
    reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
    D_00306590.unk1E = D_0048AEB0[D_00306590.unk1C];
    reload_current_scene_and_reinitialize_roster_actor_bindings_candidate();
    finalize_room_loading_and_recreate_actor_resource_instances_candidate();
    func_00345480();
    flCompact();
    D_00306590.unk10[2] = 0;
}

/* State 5. */
void finish_scenario_primary_five_cleanup_and_request_primary_seven_candidate(void) {
    GameState *g = &D_0048BF60;

    switch (D_0048BF60.step) {
    case 0:
        if (D_0048BF60.unk29 != 0) {
            D_0048BF60.unk29 = 0;
        }
        func_00341B20();
        g->step++;
    case 1:
        g->step++;
    case 2:
        AdxDelete__Fv();
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(7);
        break;
    }
}

/* Tells the others (message 1) our player's number and D_002F88B0's bytes 8 and 0xC and word
   0x10. */
void route_fixed_eight_byte_scenario_roster(void) {
    u8 msg[8];

    msg[0] = 1;
    msg[1] = 8;
    msg[2] = 0;
    msg[3] = 0;
    msg[4] = D_0048BF60.unk1D;
    msg[5] = D_002F88B0[8];
    msg[6] = D_002F88B0[0xC];
    msg[7] = FIELD(D_002F88B0, s16, 0x10);
    func_001AF000(6, msg, 0, 4);
}

/* When is_session_up says so: tells the others (message 0) the word D_0023BBA0. */
void route_scenario_rng_seed_reply_message(void) {
    u8 msg[8];

    if (is_session_up() != 0) {
        msg[1] = 8;
        msg[0] = 0;
        msg[2] = 0;
        msg[3] = 0;
        msg[4] = 0;
        msg[5] = 0;
        msg[6] = D_0023BBA0;
        msg[7] = (D_0023BBA0 & 0xFF00) >> 8;
        func_001AF000(6, msg, 0, 4);
    }
}

/* Starts an online game: waits for the other players, telling them about ours every 32 frames, sends the random seed
   and goes on to game state 0xE; after 3600 frames or an error it leaves for state 0xC. */
/* match: case four reads the state pointer through a volatile read after the call (a plain read reuses the pointer
   cached before it; the original reloads it and keeps it in a0). */
void func_005CE900(void) {
    GameState *g;
    s8 *p;
    s32 i;
    s32 j;
    s32 r;
    GameState *q;

    D_0023BEA0 = &D_0048BF60;
    g = D_0023BEA0;
    p = &g->step;
    switch (*p) {
    case 0:
        func_822300();
        D_0023BEA0->step++;
        D_0023BEA0->step2 = 0;
        break;
    case 1:
        if (func_822330() != 0) {
            D_0023BE9C = 0;
            D_0023BEA0->step++;
            D_0023BEA0->unkB6 = 0;
            *(u8 *)&D_0023BEA0->unk62 = 0xFF;
            for (i = 0; i < 4; i++) {
                for (j = 2; j >= 0; j--) {
                    D_825400[i * 3 + j] = 0xFF;
                }
            }
        }
        break;
    case 2:
        *(u8 *)&D_0023BEA0->unk62 = func_822940();
        if (*(u8 *)&D_0023BEA0->unk62 != 0) {
            D_0023BEA0->step++;
        }
        break;
    case 3:
        (*p)++;
        route_fixed_eight_byte_scenario_roster();
        select_font6_reset_text_workspace();
        break;
    case 4:
        r = func_8219A0();
        q = *(GameState * volatile *)&D_0023BEA0;
        if (r == *(u8 *)&q->unk62) {
            q->step++;
        } else {
            q->unkA++;
            if ((D_0023BEA0->unkA & 0x1F) == 0) {
                route_fixed_eight_byte_scenario_roster();
            }
        }
        break;
    case 5:
        route_scenario_rng_seed_reply_message();
        D_0023BEA0->step++;
        break;
    case 6:
        if (g->step2 != 0) {
            (*p)++;
        }
        break;
    case 7:
        func_8219F0(*(u8 *)&g->unk62);
        func_1B9140(3);
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xE);
        break;
    }
    if (D_0023BEA0->step >= 2 && D_0023BEA0->step < 7) {
        D_0023BE9C++;
        if (D_0023BE9C >= 0xE10) {
            D_0048C029[0] = -2;
        }
    }
    if (D_0048C029[0] < 0) {
        D_0048C029[0] = -2;
        D_0023C290 = 1;
        route_session_op_810AC0_or_812B80();
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xC);
    }
}

/* Decodes a line of a page of the text at 0x4C (0x1000 bytes a page, 0x40 a line, every byte inverted) into the
   buffer at 0x50 and returns that. */
u8 *func_005D1F70(s32 page, s32 line) {
    s8 *src = *(s8 **)(D_0023BEA4 + 0x4C);
    u8 *dst = D_0023BEA4 + 0x50;
    s32 i;
    s32 n;

    src += page * 0x1000;
    src += line * 0x40;
    n = strlen((char *)src);

    for (i = 0; i < n; i++) {
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
    return D_0023BEA4 + 0x50;
}

/* Outside session mode 1 (func_005D2390 does that one): prepares the next part, fades the save picture
   (func_005D2270) in and out and goes on to game state 0xF. */
/* match: `p` is the step byte's address, taken before the switch (the original keeps it in a3) and used by case
   three's increment. */
void func_005D25D0(void) {
    GameState *g;
    s8 *p;

    if (get_session_mode_byte() == 1) {
        func_005D2390();
        return;
    }
    g = D_0023AAD4;
    p = &g->step;
    switch (*p) {
    case 0:
        clear_float_overlay_state_and_status();
        cancel_profile_fade_clear_fullscreen();
        init_cutscene_fullscreen_color(0);
        start_letterbox_alpha_ramp(1, 1);
        func_1CFC50();
        D_0023AAD4->step++;
        break;
    case 1:
        func_836F70();
        D_0023AAD4->step++;
    case 2:
        if (func_837040() != 0) {
            D_0023AAD4->step++;
        }
        break;
    case 3:
        (*p)++;
    case 4:
        D_0023AAD4->step++;
        D_0023AAD4->step2 = 1;
        break;
    case 5:
        if (--g->step2 == 0) {
            func_005D21E0();
            func_1BA7A0(0xA);
            D_0023AAD4->step2 = 0xA;
            D_0023AAD4->step++;
        }
        break;
    case 6:
        if (--g->step2 == 0) {
            cancel_profile_fade_clear_fullscreen();
            func_1C0940(2, 1);
            D_0023AAD4->step++;
        }
        func_005D2270();
        break;
    case 7:
        if (func_1C0C20() == 0) {
            D_0023AAD4->step++;
            func_1BA7A0(9);
            D_0023AAD4->step2 = 0xA;
        }
        func_005D2270();
        break;
    case 8:
        if (--g->step2 == 0) {
            cancel_profile_fade_clear_fullscreen();
            func_005D2240();
            D_0023AAD4->step2 = 0xA;
            D_0023AAD4->step++;
        } else {
            func_005D2270();
        }
        break;
    case 9:
        if (func_34CA70() == 0) {
            D_00306659[0] = 0;
            D_0030665B[0] = func_34B0C0(0);
        } else {
            D_0030665B[0] = D_00306590.scenario;
        }
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0xF);
        break;
    }
}

/* Once a frame: the game over count-down (state in unkAA, timer unkAB). */
void advance_three_phase_control_gate(void) {
    u8 msg[6];
    u8 *g;

    if (D_0023BB98 != 0) {
        return;
    }
    g = (u8 *)&D_0048BF60;
    switch (FIELD(&D_0048BF60, s8, 0xAA)) {
    case 0:
        if (FIELD(g, s8, 0xA7) == 0) {
            break;
        }
        FIELD(g, s8, 0xAA)++;
    case 1:
        func_001BA7A0(5);
        configure_stream_channel_level_ramp(0, 0, 0xA);
        configure_stream_channel_level_ramp(VER(1, 0), 0, 0xA);
        FIELD(g, s8, 0xAA)++;
        FIELD(g, s8, 0xAB) = 0x50;
        break;
    case 2:
        if (--FIELD(g, s8, 0xAB) <= 0) {
            D_0048BF60.unkA6 = 1;
            if (is_session_submode_1_or_2() == 1) {
                msg[0] = 4;
                msg[1] = 6;
                msg[2] = 0;
                msg[3] = 0;
                msg[5] = 0;
                msg[4] = D_0048BF60.unk1D;
                func_001AF000(6, msg, 0, 4);
                return;
            }
            D_0048BF60.unkB6 |= 1 << D_0048BF60.unk1D;
        }
        break;
    }
}
