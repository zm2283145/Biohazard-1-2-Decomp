/* FILE 1 ONLY | game > game flow > room change > game_phases_f1.c */
/* File 1's phases for a door to the next room (3), back in the room (8) and leaving the game (15). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "game.h"
#include "item.h"
#include "options.h"
#include "enemy.h"
#include "gamedecl.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "talkcond.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "savedtarget.h"
#include "job.h"
#include "camera.h"
#include "src/game/game_flow/room_change/game_phases.h"

extern u8 gRoomVariant[];
void AdxDelete__Fv(void);
void clear_message_queue(void);
void configure_stream_channel_level_ramp(s32 stream, s32 a, s32 frames);
void flSndAllStop(void);
void Camera_SetDefaults(void);
void clear_text_window(void);
void func_006ABD70(u8 a, u8 b, s32 c, s32 d);
void play_health_state_sound(s32 n);
void select_font6_reset_text_workspace(void);
s32 LevelFade_FromColour(s16 frames, u32 color);
void zero_scene_auxiliary_sixteen_record_pool(void);
void restore_saved_world(void);
void func_0034F050(void);
extern u8 *D_00306608[];
extern u8 *D_00306648[];
s32 load_item_message_event_list(u32 addr);
s32 load_item_message_text_table(u8 *buf);
s32 Map_LoadFile(u8 *buf);
void clear_session_byte_3243CD(void);
void release_scene_caches_variant(void);
void go_to_network_screens_second_task(void);

/* Phase 3, a door to the next room: fades out and stops the sound (steps 0 to 2), takes the next scenario and room,
   reloads the room (3, 4), then fades in and goes back to phase 2 (step 7).
   File 1 only. */
void GamePhase_ChangeRoom(void) {
    GameState *game = &gGame;

    switch (gGame.step) {
    case 0:
        clear_message_queue();
        zero_scene_auxiliary_sixteen_record_pool();
        LevelFade_ToColour(0x20, 0xFF000000);
        game->step++;
        configure_stream_channel_level_ramp(0, 0, 10);
        configure_stream_channel_level_ramp(1, 0, 10);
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
        pause_ADXT_channel(1);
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

/* Phase 8: puts the players back in the room: reloads the scene, fades in and goes to phase 2.
   File 1 only. */
void GamePhase_ReturnToRoom(void) {
    gOptions.unk10[2] = 1;
    gGame.unk64 = 1;
    Room_ReloadResources();
    restore_saved_world();
    D_002F88D0[0] = 0;
    Room_FinishLoading();
    gGame.unk64 = 0;
    Camera_SetDefaults();
    func_0034F050();
    LevelFade_FromColour(0x10, 0xFF000000);
    GamePhase_Enter(GAME_PHASE_PLAYING);
    AdxDelete__Fv();
    select_font6_reset_text_workspace();
    gOptions.unk10[2] = 0;
}

/* Loads the item message lists and the map file into the message buffer one after the other, each starting at a
   multiple of 64 bytes.
   File 1 only. */
void Game_LoadItemMessagesAndMap(void) {
    u8 *buf = D_00306608[0];

    buf = (u8 *)(((s32)buf + load_item_message_event_list((u32)buf) + 0x3F) & -0x40);
    buf = (u8 *)(((s32)buf + load_item_message_text_table(buf) + 0x3F) & -0x40);
    D_00306648[0] = buf;
    Map_LoadFile(buf);
}

/* Phase 15: clears the screen after the scenario; online it loads the item messages and the map and goes to the
   network screens, offline it releases the shell's work and goes to the front end.
   File 1 only. */
void GamePhase_LeaveGame(void) {
    clear_session_byte_3243CD();
    LevelFade_Stop();
    AreaFade_ResetAndClearPause();
    Backdrop_Init(0);
    Letterbox_Start(1, 1);
    GameTask_Cleanup();
    if (gOptions.online == 1) {
        Game_LoadItemMessagesAndMap();
        release_scene_caches_variant();
        go_to_network_screens_second_task();
    } else {
        clr_shell_work();
        go_to_front_end();
    }
}
