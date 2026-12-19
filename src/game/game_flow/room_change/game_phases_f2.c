/* FILE 2 ONLY | game > game flow > room change > game_phases_f2.c */
/* File 2's phases for a door to the next room (3) and leaving the game (15), and its scenario opening music. */

#include "common.h"
#include "scenarios.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "gamecond.h"
#include "rwork.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "message.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "talkcond.h"
#include "job.h"
#include "sce.h"
#include "task.h"
#include "tim2.h"
#include "itemm.h"
#include "gamem.h"
#include "src/game/game_flow/room_change/game_phases.h"

/* GAME.BIN, File 2: functions between 0x5C0000 and 0x640000. Those under NON_MATCHING behave like the original but do
   not match yet. */
extern char D_007526E0[];

extern char D_00752700[];
void prepare_stream_channel_afs_start(s32 n, s32 byId, s32 file, s32 ptid);
s32 sprintf(char *buf, const char *fmt, ...);
s32 func_1D6FA0(s32 at);
void func_1D6FE0(s32 at);
void func_1AEDF0(void);
void release_room_resources(void);
void func_1B7A10(void);
void flPS2VramFullClear(void);

/* File 2 behaviour drafts: readable C that does what the original does but is not byte-identical. Build with
   -DNON_MATCHING to compile them; the matching build ignores them. */
#ifdef NON_MATCHING
extern GameState gGame;
extern u8 gRoomVariant[];
void clear_message_queue(void);
void zero_scene_auxiliary_sixteen_record_pool(void);
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 c);
s32 func_1BB080(void);
void set_background_colour(s32 a);
void flSndAllStop(void);
void end_room_sounds_and_clear_twin(void);
void func_006ABD70(u8 room, s32 a, s32 b, s32 c);
void Camera_SetDefaults(void);
s32 LevelFade_FromColour(s16 frames, u32 color);
void GamePhase_Enter(s8 state);
void AdxDelete__Fv(void);
void clear_text_window(void);
void select_font6_reset_text_workspace(void);



/* REWRITE | 111 words off (140 vs 128) | confidence high | next: the original tests the phase with a jump table and
   gives case 5 and 6 the same increment as two separate stores. */
/* Phase 3, a door to the next room, in eight steps: fade out and start the sound level ramps, wait for the fade,
   stop the sound and tear down the old room, take the next scenario and room, reload the scene, finish loading, then
   fade back in and go to phase 2.
   File 2 only. */
void GamePhase_ChangeRoom(void) {
    switch (*(s8 *)0x4912A1) {
    case 0:
        clear_message_queue();
        zero_scene_auxiliary_sixteen_record_pool();
        LevelFade_ToColour(0x20, 0xFF000000);
        gGame.step++;
        configure_stream_channel_level_ramp(0, 0, 0xA);
        configure_stream_channel_level_ramp(0, 0, 0xA);
    case 1:
        if (func_1BB080() != 0) {
            set_background_colour(0);
            gGame.step++;
            *(s8 *)0x3137B2 = 1;
        }
        break;
    case 2:
        pause_ADXT_channel(0);
        pause_ADXT_channel(0);
        flSndAllStop();
        end_room_sounds_and_clear_twin();
        request_bank0_event_sound(0);
        Room_ClearForLeaving();
        *(u16 *)0x3137BA = *(u16 *)0x3137C0;
        *(u16 *)0x3137BC = *(u16 *)0x3137C2;
        *(s16 *)0x3137BE = gRoomVariant[*(u16 *)0x3137C2];
        gGame.step++;
        break;
    case 3:
        func_006ABD70(*(u16 *)0x3137BC, 0, 0, 1);
        reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
        Room_ReloadResources();
        gGame.step++;
        break;
    case 4:
        Room_FinishLoading();
        Camera_SetDefaults();
        flCompact();
        gGame.step++;
        *(s8 *)0x3137B2 = 0;
        break;
    case 5:
        gGame.step++;
    case 6:
        gGame.step++;
        break;
    case 7:
        request_bank0_event_sound(1);
        LevelFade_FromColour(0x78, 0xFF000000);
        GamePhase_Enter(GAME_PHASE_PLAYING);
        *(s8 *)0x3137B8 = 0;
        AdxDelete__Fv();
        clear_text_window();
        select_font6_reset_text_workspace();
        break;
    }
}
#endif

/* Passes the next multiple of 64 bytes after the speech data's block to the map loader.
   File 2 only. */
void Game_LoadMapAfterSpeech(void) {
    s32 at = (s32)gOptions.speech;

    func_1D6FE0((at + func_1D6FA0(at) + 0x3F) & ~0x3F);
}

/* Phase 15: clears the screen after the scenario and goes to the network screens (online) or to the front end.
   File 2 only. */
void GamePhase_LeaveGame(void) {
    func_1AEDF0();
    LevelFade_Stop();
    AreaFade_ResetAndClearPause();
    Backdrop_Init(0);
    Letterbox_Start(1, 1);
    GameTask_Cleanup();
    gOptions.unkB = 0;
    if (gOptions.online == 1) {
        Game_LoadMapAfterSpeech();
        release_room_resources();
        func_1B7A10();
    } else {
        clr_shell_work();
        go_to_front_end();
    }
    flPS2VramFullClear();
}

/* Starts the opening music, on stream channel 0, of End of the Road, Wild Things, Underbelly, Desperate Times and
   Flashback, from a file named by the scenario number.
   File 2 only. */
void ScenarioIntro_StartMusic(void) {
    char name[256];
    u16 room = gOptions.scenario;

    switch (room) {
    case SCENARIO_END_OF_THE_ROAD:
    case SCENARIO_WILD_THINGS:
        sprintf(name, D_007526E0, room);
        break;
    case SCENARIO_UNDERBELLY:
    case SCENARIO_DESPERATE_TIMES:
    case SCENARIO_FLASHBACK:
        sprintf(name, D_00752700, room);
        break;
    default:
        goto end; /* match: a plain return here adds a second branch after the last case */
    }
    prepare_stream_channel_afs_start(0, 0, (s32)name, 0);
end:
    ;
}
