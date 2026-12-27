// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > game flow > room change > game_task.c */
/* The game's main task: GameTask_RunPhase runs the phase in gGame.state once a frame. Phase 0 (start) and phase 1
   (enter the room) are here; the other phases are in the files beside it. Phases: 0 start, 1 enter room, 2 play, 3
   door to the next room, 4 a message plays, 5 before the online wait, 6 wait for the exit request, 7 online wait for
   the players, 8 back in the room, 12 scenario end, 13 results, 14 scenario intro, 15 leave the game. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"
#include "src/game/game_flow/room_change/game_phases.h"

typedef struct {
    u8 unk0[0x280];
    u8 players[4][3];   /* 0x280: (byte 1) the player's id */
} ScenePlayers;

extern s32 D_0023BE98;
extern ScenePlayers D_0048AC10;
void GameTask_Init(void);
void Effect_ResetPool(void);
void route_session_op_810200_or_811DE0(void);
void route_session_op_810840_or_812920(void);
void advance_queued_text_lifetimes(void);
void GamePhase_LeaveGame(void);
void GamePhase_Start(void);
void GamePhase_EnterRoom(void);
void GamePhase_ReturnToRoom(void);
void GamePhase_ChangeRoom(void);
void GamePhase_PlayMessage(void);
void GamePhase_BeforeOnlineWait(void);
void GamePhase_WaitForExitRequest(void);
void GamePhase_WaitForOnlinePlayers(void);
void GamePhase_ScenarioEnd(void);
void GamePhase_ShowResults(void);
void GamePhase_ScenarioIntro(void);
void func_001B69A0();
void set_session_byte_3243CD(void);
void Scenario_LoadAllResources(void);
void restore_saved_players(void);

#ifdef VERSION_F1_PAL
/* SLES_515.89 only: the game runs at 50 frames a second there, so every so often (gOptions.unkCF reaching 4
   while gOptions.unkCE is 1) the phase runs twice in a frame. */
extern s32 gPhaseRanTwice;         /* the second run of this frame is done */
void GameTask_ReadPadsAgain(void);  /* reads the controllers for the second run (SLES_515.89 only, 0x5BA510) */
void Fade_StepFullAndArea(void);
#endif

#ifdef VERSION_F2
s32 func_1AC0A0(void);
void func_1AC0F0(void);
void func_005CEED0(void);
void GamePhase_ChangeRoom(void);
void GamePhase_PlayMessage(void);
void func_005CEB70(void);
void func_005CFFF0(void);
void func_005D3A00(void);
void func_005D3D80(void);
void GamePhase_LeaveGame(void);
#endif


/* Runs the current game phase (gGame.state) once a frame, between the session's start-of-frame and end-of-frame work
   (phase 15 returns before the end-of-frame work); File 2 skips the phase while func_1AC0A0() is not 0.
   Both games. */
void GameTask_RunPhase(void) {
#ifdef VERSION_F1_PAL
    /* SLES_515.89 runs the phase a second time in the same frame when it is due (see the end). */
    gPhaseRanTwice = 0;
again:
#endif
    route_session_op_810200_or_811DE0();
#ifdef VERSION_F2
    if (func_1AC0A0() == 0) {
#endif
    advance_queued_text_lifetimes();
    switch (gGame.state) {
    case GAME_PHASE_START:
        GamePhase_Start();
        break;
    case GAME_PHASE_ENTER_ROOM:
        GamePhase_EnterRoom();
        break;
    case GAME_PHASE_PLAYING:
#ifdef VERSION_F2
            func_005CEED0();
#else
        GamePhase_Playing();
#endif
        break;
    case GAME_PHASE_CHANGE_ROOM:
#ifdef VERSION_F2
            GamePhase_ChangeRoom();
#else
        GamePhase_ChangeRoom();
#endif
        break;
    case GAME_PHASE_PLAY_MESSAGE:
#ifdef VERSION_F2
            GamePhase_PlayMessage();
#else
        GamePhase_PlayMessage();
#endif
        break;
    case GAME_PHASE_BEFORE_ONLINE_WAIT:
        GamePhase_BeforeOnlineWait();
        break;
    case GAME_PHASE_WAIT_FOR_EXIT_REQUEST:
        GamePhase_WaitForExitRequest();
        break;
    case GAME_PHASE_WAIT_FOR_ONLINE_PLAYERS:
        GamePhase_WaitForOnlinePlayers();
        break;
    case GAME_PHASE_RETURN_TO_ROOM:
#ifdef VERSION_F2
            func_005CEB70();
#else
        GamePhase_ReturnToRoom();
#endif
        break;
    case GAME_PHASE_SCENARIO_END:
#ifdef VERSION_F2
            func_005CFFF0();
#else
        GamePhase_ScenarioEnd();
#endif
        break;
    case GAME_PHASE_SHOW_RESULTS:
#ifdef VERSION_F2
            func_005D3A00();
#else
        GamePhase_ShowResults();
#endif
        break;
    case GAME_PHASE_SCENARIO_INTRO:
#ifdef VERSION_F2
            func_005D3D80();
#else
        GamePhase_ScenarioIntro();
#endif
        break;
    case GAME_PHASE_LEAVE_GAME:
#ifdef VERSION_F2
            GamePhase_LeaveGame();
#else
        GamePhase_LeaveGame();
#endif
        return;
    }
#ifdef VERSION_F2
    }
    func_1AC0F0();
#endif
    route_session_op_810840_or_812920();
#ifdef VERSION_F1_PAL
    if (gOptions.unkCE == 1 && gOptions.unkCF == 4 && gPhaseRanTwice == 0) {
        GameTask_ReadPadsAgain();
        gPhaseRanTwice = 1;
        Fade_StepFullAndArea();
        goto again;
    }
#endif
}

/* The game task's callback: step 0 starts the task (GameTask_Init), step 1 runs the game phase each frame
   (GameTask_RunPhase).
   Both games. */
void GameTask_Run(Task *t) {
    switch (t->step) {
    case 0:
        GameTask_Init();
        t->step++;
        break;
    case 1:
        GameTask_RunPhase();
        break;
    }
}

/* Switches to a game phase and clears its step counters and timer.
   Both games. */
void GamePhase_Enter(s8 state) {
    gGame.state = state;
    gGame.step3 = 0;
    gGame.step2 = 0;
    gGame.step = 0;
    gGame.timer = 0;
#ifdef VERSION_F1_PAL
    if ((u8)state == 0xF) {    /* SLES_515.89 starts phase 15 with 3 on the timer */
        gGame.timer = 3;
    }
#endif
}

/* Phase 0, the start of the game: offline it goes to phase 8 when byte gBootInfo[0x20] (File 2: 0x22) is set and to
   phase 14 otherwise (what the byte means is not known); online it steps through its steps 0 to 2 and goes to phase
   5.
   Both games. */
void GamePhase_Start(void) {
    switch (gGame.step) {
    case 0:
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
        D_0023BE98 = 0;    /* SLES_515.89 clears the two the other way round */
        gOptions.unk19 = 0;
#else
        gOptions.unk19 = 0;
        D_0023BE98 = 0;
#endif
        if (gOptions.online == 1) {
            gGame.step++;
            break;
        }
        func_001B69A0(1);
        if (gBootInfo[VER(0x20, 0x22)] != 0) {
            if (gOptions.unk19 != 0) {
                gGame.unk29 = 0;
                gOptions.unk19 = 0;
            }
            Game_InitSession();
            restore_saved_players();
            Scenario_LoadData();
            Scenario_LoadAllResources();
            GamePhase_Enter(GAME_PHASE_RETURN_TO_ROOM);
        } else {
            if (gOptions.unk19 != 0) {
                gOptions.unk19 = 0;
                gGame.unk29 = 1;
            }
            GamePhase_Enter(GAME_PHASE_SCENARIO_INTRO);
        }
        AdxDelete__Fv();
        break;
    case 1:
        gGame.step++;
        break;
    case 2:
        set_session_byte_3243CD();
        func_001B69A0();
        if (gOptions.unk19 != 0) {
            gOptions.unk19 = 0;
            gGame.unk29 = 1;
        }
        GamePhase_Enter(GAME_PHASE_BEFORE_ONLINE_WAIT);
        break;
    }
}

/* Phase 1: loads the current room, fades in and goes on to phase 2 (playing).
   Both games. */
void GamePhase_EnterRoom(void) {
    gOptions.unk10[2] = 1;
    gGame.unk64 = 1;
    Room_ReloadResources();
    Room_FinishLoading();
    gGame.unk64 = 0;
    Camera_SetDefaults();
    LevelFade_FromColour(0x10, 0xFF000000);
    GamePhase_Enter(GAME_PHASE_PLAYING);
    AdxDelete__Fv();
    select_font6_reset_text_workspace();
    gOptions.unk10[2] = 0;
}

/* Clears the model slots and interaction records and, from the room saved for each player (or the current room),
   sets the room of our player and of the four players.
   Both games. */
void Players_RestoreRooms(void) {
    s32 i;
    u8 id;

    reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
    Effect_ResetPool();
    Scenario_LoadAllResources();
    if (D_0023BB98 == 0) {
        id = D_0048AC10.players[gGame.playerNo][1];
        if (id != 0) {
            gOptions.room = id;
            for (i = 3; i >= 0; i--) {
                gPlayers[i].room = D_0048AC10.players[i][1];
            }
        } else {
            for (i = 3; i >= 0; i--) {
                gPlayers[i].room = gOptions.room;
            }
        }
    }
    gOptions.roomVariant = gRoomVariant[gOptions.room];
}
