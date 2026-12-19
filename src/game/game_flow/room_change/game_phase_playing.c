/* BOTH GAMES | game > game flow > room change > game_phase_playing.c */
/* Phase 2, playing: the frame of the game world, the play time and the game-over countdown. */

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
#include "src/game/game_flow/room_change/game_phases.h"

void Job_UnregisterDrawFunctions(void);
void EffectMovie_StartRequested(void);
void Script_Update(void);
void func_0034B260(void);
void update_all_hit_shapes(void);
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
void ScenarioEnd_Countdown(void);
void configure_stream_channel_level_ramp(s32 stream, s32 a, s32 frames);
s32 is_session_submode_1_or_2(void);

/* Clears the playing phase's screen work: the message queue, the vibration and the render callbacks.
   Both games. */
void GamePhase_LeavePlay(void) {
    close_status_menu();
    hide_virus_meter();
    clear_message_queue();
    stop_pad0_vibration();
    Job_UnregisterDrawFunctions();
}

/* Whether the map cannot be opened: never when the map state byte (0xC7) is set; otherwise it is blocked when
   gGame.unkA7 or unkBD is set, bit 0 of unkB9 is set, or player 0 is in motion 0x43.
   Both games. */
s32 Map_IsBlocked(s32 unused) {
    if (FIELD(&gGame, u8, 0xC7) != 0) {
        return 0;
    }
    if (gGame.unkA7 != 0) {
        return 1;
    }
    if (gGame.unkBD != 0) {
        return 1;
    }
    if (gGame.unkB9 & 1) {
        return 1;
    }
    return gPlayers[0].motionKind == 0x43;
}

/* Runs one frame of the game world: script, players, enemies, collisions, camera, sound and screen work.
   Both games. */
void Game_UpdateFrame(void) {
    reset_room_entity_payload_and_owner_change_queue_counts();
    EffectMovie_StartRequested();
    Script_Update();
    if (Msg_IsUp() != 0) {
        func_0034B260();
        return;
    }
    rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate();
    Players_Update();
    func_00651340();
    func_006897A0();
    update_all_hit_shapes();
    func_005A9D20();
    Players_PoseSkeletons();
    Npcs_PoseSkeletons();
    Enemies_PoseSkeletons();
    postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate();
    func_00651660();
    reset_and_transform_collision_points_for_eight_active_primary_actors_candidate();
    func_005ABB40();
    func_005ABB80();
    RoomCamera_UpdateOverride();
    dispatch_active_callback_bank_zero_and_session_mode_extra_banks_candidate();
    apply_model_style_override_and_advance_interaction_records_candidate();
    update_resource_instance_list_and_conditional_followup_candidate();
    func_00551FF0();
    func_005437C0();
    Effect_UpdateAll();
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
        ScenarioEnd_Countdown();
        func_0034B260();
    }
}

/* Whether a message is up (gGame.unk28).
   Both games. */
s32 Msg_IsUp(void) {
    return gGame.unk28;
}

/* Adds one frame (two on half rate) to the play time clock of hours, minutes, seconds and frames.
   Both games. */
void PlayTime_Count(void) {
    GameState *g = &gGame;
    u8 n;

    if (gOptions.halfRate != 0) {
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

/* Once a frame: when gGame.unkA7 is set, fades the screen and the two sound streams out, counts 80 frames, then sets
   the scenario-ending flag (online it tells the others instead of setting our player's bit in unkB6); who sets unkA7
   is not shown here.
   Both games. */
void ScenarioEnd_Countdown(void) {
    u8 msg[6];
    u8 *g;

    if (D_0023BB98 != 0) {
        return;
    }
    g = (u8 *)&gGame;
    switch (FIELD(&gGame, s8, 0xAA)) {
    case 0:
        if (FIELD(g, s8, 0xA7) == 0) {
            break;
        }
        FIELD(g, s8, 0xAA)++;
    case 1:
        AreaFade_Start(5);
        configure_stream_channel_level_ramp(0, 0, 0xA);
        configure_stream_channel_level_ramp(VER(1, 0), 0, 0xA);
        FIELD(g, s8, 0xAA)++;
        FIELD(g, s8, 0xAB) = 0x50;
        break;
    case 2:
        if (--FIELD(g, s8, 0xAB) <= 0) {
            gGame.unkA6 = 1;
            if (is_session_submode_1_or_2() == 1) {
                msg[0] = 4;
                msg[1] = 6;
                msg[2] = 0;
                msg[3] = 0;
                msg[5] = 0;
                msg[4] = gGame.playerNo;
                func_001AF000(6, msg, 0, 4);
                return;
            }
            gGame.unkB6 |= 1 << gGame.playerNo;
        }
        break;
    }
}
