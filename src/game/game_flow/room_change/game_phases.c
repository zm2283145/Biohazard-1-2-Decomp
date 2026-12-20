/* BOTH GAMES | game > game flow > room change > game_phases.c */
/* The phases that wait or finish (5, 6 and 7) and the room reload; see game_task.c for the list of phases. */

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
#include "savedtarget.h"
#include "job.h"
#include "camera.h"
#include "src/game/game_flow/room_change/game_phases.h"

extern u16 D_0023BBA0;
extern GameState *D_0023BEA0;
extern s32 D_0023BE9C;
extern u8 D_0023C290;
extern s8 D_0048C029[];
extern u8 D_825400[];
void func_822300(void);
s32 func_822330(void);
s32 refresh_joined_player_flags(void);
s32 count_nonempty_peer_roster_slots(void);
void save_players_to_boot_info(s32 a);
extern u8 D_0048BF89[];
extern u8 D_0048BF8B[];
void route_session_op_810AC0_or_812B80(void);

/* Loads the current room again: model slots, scene, characters and their resources, with the loading flag set
   meanwhile.
   Both games. */
void Room_Reload(void) {
    gOptions.unk10[2] = 1;
    reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
    gOptions.roomVariant = gRoomVariant[gOptions.room];
    Room_ReloadResources();
    Room_FinishLoading();
    Camera_SetDefaults();
    flCompact();
    gOptions.unk10[2] = 0;
}

/* Phase 5: clears gGame.unk29 (the start phase and the load flag also set it), steps through and goes on to phase 7,
   the wait for the other players.
   Both games. */
void GamePhase_BeforeOnlineWait(void) {
    GameState *g = &gGame;

    switch (gGame.step) {
    case 0:
        if (gGame.unk29 != 0) {
            gGame.unk29 = 0;
        }
        func_00341B20();
        g->step++;
    case 1:
        g->step++;
    case 2:
        AdxDelete__Fv();
        GamePhase_Enter(GAME_PHASE_WAIT_FOR_ONLINE_PLAYERS);
        break;
    }
}

/* Tells the other players our player number and three boot-info bytes (message 1).
   Both games. */
void OnlineStart_SendPlayerInfo(void) {
    u8 msg[8];

    msg[0] = 1;
    msg[1] = 8;
    msg[2] = 0;
    msg[3] = 0;
    msg[4] = gGame.playerNo;
    msg[5] = gBootInfo[8];
    msg[6] = gBootInfo[0xC];
    msg[7] = FIELD(gBootInfo, s16, 0x10);
    func_001AF000(6, msg, 0, 4);
}

/* When the session is up, tells the other players the game's random seed (message 0).
   Both games. */
void OnlineStart_SendRandomSeed(void) {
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

/* match: case four reads the state pointer through a volatile read after the call (a plain read reuses the pointer
   cached before it; the original reloads it and keeps it in a0). */
/* Phase 7: starts an online game: waits for the other players, telling them about ours every 32 frames, sends the
   random seed and goes on to phase 14; after 3600 frames or an error it leaves for phase 12.
   Both games. */
void GamePhase_WaitForOnlinePlayers(void) {
    GameState *g;
    s8 *p;
    s32 i;
    s32 j;
    s32 r;
    GameState *q;

    D_0023BEA0 = &gGame;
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
        *(u8 *)&D_0023BEA0->unk62 = refresh_joined_player_flags();
        if (*(u8 *)&D_0023BEA0->unk62 != 0) {
            D_0023BEA0->step++;
        }
        break;
    case 3:
        (*p)++;
        OnlineStart_SendPlayerInfo();
        select_font6_reset_text_workspace();
        break;
    case 4:
        r = count_nonempty_peer_roster_slots();
        q = *(GameState * volatile *)&D_0023BEA0;
        if (r == *(u8 *)&q->unk62) {
            q->step++;
        } else {
            q->unkA++;
            if ((D_0023BEA0->unkA & 0x1F) == 0) {
                OnlineStart_SendPlayerInfo();
            }
        }
        break;
    case 5:
        OnlineStart_SendRandomSeed();
        D_0023BEA0->step++;
        break;
    case 6:
        if (g->step2 != 0) {
            (*p)++;
        }
        break;
    case 7:
        save_players_to_boot_info(*(u8 *)&g->unk62);
        Frame_RunSystemFrames(3);
        GamePhase_Enter(GAME_PHASE_SCENARIO_INTRO);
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
        GamePhase_Enter(GAME_PHASE_SCENARIO_END);
    }
}

/* Phase 6: when D_0048BF89 is set, sets D_0048BF8B, calls the session's end call and leaves for phase 12.
   Both games. */
void GamePhase_WaitForExitRequest(void) {
    if ((s8)D_0048BF89[0] != 0) {
        D_0048BF8B[0] = 1;
        route_session_op_810AC0_or_812B80();
        GamePhase_Enter(GAME_PHASE_SCENARIO_END);
    }
}

void func_006ABD70(u8 room, u8 b, s32 c, s32 d);

#ifdef VERSION_F2
/* File 2 has its own fade check and its own versions of the two sound helpers this phase calls. */
s32 func_1BB080(void);
void end_room_sounds_and_clear_twin(void);
void request_bank0_event_sound(s32 on);
#define LevelFade_IsDone func_1BB080
#define end_room_sounds_and_clear end_room_sounds_and_clear_twin
#define play_health_state_sound request_bank0_event_sound
#endif

/* Phase 3, a door to the next room: fades out and stops the sound (steps 0 to 2), takes the next scenario and room,
   reloads the room (3, 4), then fades in and goes back to phase 2 (step 7).
   Both games. */
void GamePhase_ChangeRoom(void) {
    GameState *game = &gGame;

    switch (gGame.step) {
    case 0:
        clear_message_queue();
        zero_scene_auxiliary_sixteen_record_pool();
        LevelFade_ToColour(0x20, 0xFF000000);
        game->step++;
        configure_stream_channel_level_ramp(0, 0, 10);
        /* File 2 ramps channel 0 a second time where File 1 ramps channel 1. */
        configure_stream_channel_level_ramp(VER(1, 0), 0, 10);
    case 1:
        switch (LevelFade_IsDone()) {
        case 0:
            break;
        default:
            set_background_colour(0);
            game->step++;
            gOptions.unk10[2] = 1;
        }
        break;
    case 2:
        pause_ADXT_channel(0);
        pause_ADXT_channel(VER(1, 0));
        flSndAllStop();
        end_room_sounds_and_clear();
        play_health_state_sound(0);
        Room_ClearForLeaving();
        gOptions.scenario = gOptions.unk20;
        gOptions.room = gOptions.nextRoom;
        gOptions.roomVariant = gRoomVariant[gOptions.nextRoom];
        game->step++;
        break;
    case 3:
        func_006ABD70(gOptions.room, 0, 0, 1);
        reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
        Room_ReloadResources();
        game->step++;
        break;
    case 4:
        Room_FinishLoading();
        Camera_SetDefaults();
        flCompact();
        game->step++;
        gOptions.unk10[2] = 0;
        break;
    case 5:
        game->step++;
    case 6:
        game->step++;
        break;
    case 7:
        play_health_state_sound(1);
        LevelFade_FromColour(0x78, 0xFF000000);
        GamePhase_Enter(GAME_PHASE_PLAYING);
        gOptions.unk18 = 0;
        AdxDelete__Fv();
        clear_text_window();
        select_font6_reset_text_workspace();
        break;
    }
}

#ifdef VERSION_F2
#undef LevelFade_IsDone
#undef end_room_sounds_and_clear
#undef play_health_state_sound
#endif
