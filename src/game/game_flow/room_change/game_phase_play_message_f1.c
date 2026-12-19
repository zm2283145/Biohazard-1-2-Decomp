// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > game flow > room change > game_phase_play_message_f1.c */
/* File 1's phase 4: a message comes up and plays. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"
#include "src/game/game_flow/room_change/game_phases.h"

extern s8 D_0048BF88[];
extern u8 D_0035FFFB[];         /* the scenario the message goes on to */
extern u8 D_0035FFFF[];
void load_actor_weapon_sound_bank_sync(DrawObjFull *obj);

void close_sound_bank_loader(void);

void configure_stream_channel_level_ramp(s32 n, s32 a, s32 b);
void run_pending_player_resets(void);
void stop_stream_channel(s32 n);
void Vram_DeleteAllTextures(void);
void Msg_BeginNext(void);
s32 Msg_PlayQueued(void);
void func_0064A6E0(void);
void Players_RunTransition(void);
void Players_FinishFaces(void);
void service_active_category_ten_model_records_in_fixed_sixteen_slot_bank(void);
void MsgPlay_End(void);
void CharModel_ClearSlot(s32 slot, DrawObjFull *obj);
void release_motion_family0(void);
void Room_Reload(void);


/* Phase 4, a message that is played: fades out, collects the characters, runs the staged message until it ends, then
   reloads the room and goes back to phase 2 (or leaves for phase 12 when the scenario ends).
   File 1 only. */
void GamePhase_PlayMessage(void) {
    GameState *g = &gGame;
    DrawObjFull *p;
    s32 i;

    switch (gGame.step) {
    case 0:
        g->timer = 0;
        announce_own_player_left_room(gGame.playerNo);
        close_sound_bank_loader();
        if ((s8)g->unk65 != 0) {
            g->step = 2;
            break;
        }
        end_room_sounds_and_clear();
        configure_stream_channel_level_ramp(0, 0, 10);
        configure_stream_channel_level_ramp(1, 0, 10);
        LevelFade_ToColour(0x10, 0xFF000000);
        run_pending_player_resets();
        g->step++;
        break;
    case 1:
        if (LevelFade_IsDone() != 0) {
            set_background_colour(0);
            func_00341B20();
            pause_ADXT_channel(0);
            stop_stream_channel(1);
            stop_stream_channel(2);
            flSndAllStop();
            g->step++;
            break;
        }
        Game_UpdateFrame();
        break;
    case 2:
        pause_ADXT_channel(0);
        stop_stream_channel(1);
        stop_stream_channel(2);
        flSndAllStop();
        end_room_sounds_and_clear();
        Vram_DeleteAllTextures();
        Msg_BeginNext();
        if (D_0048BF88[0] == 0) {
            LevelFade_ToColour(0x10, 0xFF000000);
            g->step = 4;
            break;
        }
        select_font6_reset_text_workspace();
        g->step++;
        break;
    case 3:
        if (Msg_PlayQueued() != 0) {
            LevelFade_ToColour(1, 0xFF000000);
            g->step++;
        }
        if (D_0035FFFF[0] != 1) {
            MsgPlay_UpdateActors(D_0035FFFF[0]);
            func_006897A0();
            func_0064A6E0();
            Players_RunTransition();
            Npcs_PoseSkeletons();
            Enemies_PoseSkeletons();
            Players_FinishFaces();
            apply_model_style_override_and_advance_interaction_records_candidate();
            service_active_category_ten_model_records_in_fixed_sixteen_slot_bank();
            func_005437C0();
            Effect_UpdateAll();
            run_four_active_large_callbacks();
        }
        break;
    case 4:
        if (g->unk29 != 0) {
            MsgPlay_End();
            g->unkA6 = 1;
            g->unkA7 = 0;
            gOptions.scenario = D_0035FFFB[0];
            route_session_op_810AC0_or_812B80();
            GamePhase_Enter(GAME_PHASE_SCENARIO_END);
            stop_pad0_vibration();
            break;
        }
        if (g->unkA7 != 0) {
            MsgPlay_End();
            g->unkA6 = 1;
            g->unk29 = 1;
            gOptions.scenario = D_0035FFFB[0];
            route_session_op_810AC0_or_812B80();
            GamePhase_Enter(GAME_PHASE_SCENARIO_END);
            stop_pad0_vibration();
            break;
        }
        func_00341B20();
        set_background_colour(0);
        g->step++;
        break;
    case 5:
        reset_room_entity_payload_and_owner_change_queue_counts();
        for (p = gPlayers, i = 0; i < 8; p++, i++) {
            CharModel_ClearSlot(i, p);
        }
        release_motion_family0();
        Room_ClearForLeaving();
        MsgPlay_End();
        D_0048BF50[0] = 0;
        if ((s8)g->unk65 != 0) {
            g->unk65 = 0;
            Players_RestoreRooms();
        } else {
            g->unk2B = 1;
        }
        if (gGame.unk37 == 0) {
            g->unk37 = 3;
        }
        Room_Reload();
        gOptions.unk18 = 0;
        for (p = gPlayers, i = 0; i < 8; p++, i++) {
            load_actor_weapon_sound_bank_sync(p);
        }
        Players_Update();
        func_006897A0();
        Npcs_PoseSkeletons();
        Enemies_PoseSkeletons();
        LevelFade_FromColour(0x10, 0xFF000000);
        GamePhase_Enter(GAME_PHASE_PLAYING);
        AdxDelete__Fv();
        select_font6_reset_text_workspace();
        ItemSlot_ClearAllReservations();
        service_room_entity_owner_changes_and_flush_queued_payloads();
        break;
    }
}
