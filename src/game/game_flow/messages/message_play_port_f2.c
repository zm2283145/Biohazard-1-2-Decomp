// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > game flow > messages > message_play_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Playing messages: the state machine that runs one message from its stream start to its end or skip, and the queue
   that plays the messages waiting during a room change. */

#include "common.h"
#include "world_state.h"
#include "game_setup.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "enemy.h"
#include "gamedecl.h"
#include "demo_streams.h"
#include "room_change_decls.h"
#include "engine_starting_up_decls.h"
#include "game_camera_decls.h"
#include "game_game_flow_decls.h"
#include "game_rooms_lights_decls.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "game_game_flow_messages_decls.h"
#include "message_play_decls.h"
#ifdef VERSION_F2
#include "message_play_f2_names.h"
#endif

extern u32 gCtrl[];        /* buttons pressed this frame (unsized: not $gp-relative) */
s32 Movie_GetState(void);
#ifdef VERSION_F2
void func_005C10C0(void);
void Msg_Play(void);   /* File 2's own Msg_Play */
s32 func_1BB080(void);       /* File 2's LevelFade_IsDone */
#endif
void optionally_send_scene_ack_tuple_then_apply_local_ack_candidate(s16 *m);

extern unsigned char func_005C2DA0[];
void MsgPlay_RunDueActions();
void MsgPlay_StartDueCues();
void MsgPlay_StartDueVibrations();
void Msg_CheckSkipRequest();
void Msg_RunCameraCuts();
void Msg_RunEffects();
void Msg_RunLightChanges();
void Msg_RunRoomLights();
void Msg_RunSectionMoves();
void Msg_RunSetMoves();
void func_005C25E0();

void (*D_006D8A70[16])(void) = {
    (void (*)(void))Msg_RunSectionMoves, (void (*)(void))Msg_RunSetMoves, (void (*)(void))func_005C2DA0,
    (void (*)(void))Msg_RunEffects, (void (*)(void))MsgPlay_StartDueCues, (void (*)(void))Msg_RunLightChanges,
    (void (*)(void))MsgPlay_RunDueActions, (void (*)(void))MsgPlay_StartDueVibrations,
    (void (*)(void))Msg_RunCameraCuts, (void (*)(void))Msg_RunRoomLights, (void (*)(void))func_005C25E0,
    (void (*)(void))func_005C25E0, (void (*)(void))func_005C25E0, (void (*)(void))func_005C25E0,
    (void (*)(void))func_005C25E0, (void (*)(void))Msg_CheckSkipRequest,
};

/* File 1: resumes stream channel 1 (File 2's twin is StreamChannel0_Resume in event_messages_f2.c).
   File 1 only. */
#if 0
void Msg_ResumeStream(void) {
    restore_channel_level_and_unpause(1);
}
#endif

/* File 1: stops stream channel 1 (File 2's twin is StreamChannel0_Stop in event_messages_f2.c).
   File 1 only. */
#if 0
void Msg_StopStream(void) {
    stop_stream_channel_after_backend_noop(1);
}
#endif

/* Each frame of a message: START, pressed outside its first and last 32 frames, asks to skip the message.
   Both games. */
#if 0
void Msg_CheckSkipRequest(void) {
    s16 m[5];
    u16 now;
    u16 end;

    m[0] = gMsgWork.kind;
    m[1] = gMsgWork.a;
    m[2] = gMsgWork.b;
    m[3] = gMsgWork.who;
    m[4] = gMsgWork.who2;
    now = gMsgWorkPtr->frames;
    end = gMsgWorkPtr->count;
    if (gOptions.halfRate != 0) {
        now >>= 1;
        end >>= 1;
    }
    if (now >= 0x20 && end - now >= 0x20 && (gCtrl[0] & 0x8000)) {
        optionally_send_scene_ack_tuple_then_apply_local_ack_candidate(m);
    }
}
#endif

/* Plays a message, one step per call: (0) starts the stream or movie, (1) waits for the stream, (2) waits for the
   movie to start, (3) runs each frame until the message ends or is skipped.
   Runs when Msg_PlayQueued calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Msg_Play(void) {
    s32 end;
    s32 i;

    switch (gMsgWorkPtr->sub) {
    case 0:
        if (gMsgWorkPtr->kind == 1) {
            if (gGame.msgCount == 1) {
                VER_LABEL(prepare_message_demo_stream, prepare_message_demo_stream_f2)();
            } else {
                select_demo_streams_for_messages();
            }
        } else {
            VER_LABEL(prepare_message_demo_stream, prepare_message_demo_stream_f2)();
        }
        gMsgWorkPtr->sub++;
        break;
    case 1:
        if (gMsgWorkPtr->kind == 1) {
            if (gGame.msgCount == 1 && query_stream_channel_start_ready(VER(1, 0)) == 0) {
                break;
            }
        } else if (query_stream_channel_start_ready(VER(1, 0)) == 0) {
            break;
        }
        if (gMsgWorkPtr->kind == 0) {
            gMsgWorkPtr->sub = 3;
            conditionally_release_stream_start_wait(VER(1, 0));
            LevelFade_FromColour(1, 0xFF000000);
            Backdrop_Init(0xFF000000);
        } else {
            VER_LABEL(Movie_PlayMessageMovies, func_34D220)();
            gMsgWorkPtr->sub++;
        }
        gMsgWorkPtr->frames = 0;
        gMsgWorkPtr->done = 0;
        gMsgWorkPtr->scene = 0;
        gMsgWorkPtr->ended = 0;
        break;
    case 2:
        if (VER_LABEL(Movie_GetState, func_34D9D0)() == 2) {
            gMsgWorkPtr->sub++;
            if (gGame.msgCount == 1) {
                conditionally_release_stream_start_wait(VER(1, 0));
            }
            if (gGame.msgCount > 1) {
                VER_LABEL(Msg_ResumeStream, StreamChannel0_Resume)();
            }
            Backdrop_Init(0xFF000000);
            LevelFade_FromColour(1, 0xFF000000);
        }
        break;
    case 3:
        end = 0;
        if (gMsgWorkPtr->kind != 0) {
            if (VER_LABEL(Movie_IsRunning, func_34DA30)() == 0) {
                end = 1;
            }
        } else {
            end |= gMsgWorkPtr->done;
        }
#ifdef VERSION_F2
        Msg_LoadAckFlags();
#endif
        if (Msg_AllSeenToEnd() != 0) {
            gMsgWorkPtr->step++;
            gMsgWorkPtr->sub = 0;
            gMsgWorkPtr->sub2 = 0;
            gGame.unk3D[1] = 0;
            clear_message_queue();
            stop_stream_channel(VER(1, 0));
            stop_stream_channel(VER(2, 1));
            flSndAllStop();
            if (gMsgWorkPtr->kind != 0) {
                VER_LABEL(Movie_StopPlayback, Movie_StopPlayback)();
                VER_LABEL(Movie_Destroy, func_34D560)();
                VER_LABEL(Msg_StopStream, StreamChannel0_Stop)();
            }
            if (is_session_submode_1_or_2() == 1) {
                VER_LABEL(Msg_RunNothing, func_005C5670)();
            }
        } else if (end != 0) {
            if (gMsgWorkPtr->kind != 0) {
                VER_LABEL(Movie_StopPlayback, Movie_StopPlayback)();
                VER_LABEL(Msg_StopStream, StreamChannel0_Stop)();
            }
            gMsgWorkPtr->step++;
            gMsgWorkPtr->sub = 0;
            gMsgWorkPtr->sub2 = 0;
            gGame.unk3D[1] = 0;
            stop_stream_channel(VER(1, 0));
            stop_stream_channel(VER(2, 1));
            flSndAllStop();
            clear_message_queue();
        } else {
            for (i = 0; i < 16; i++) {
                D_006D8A70[i]();
            }
            MsgCam_UpdateKeys();
            for (i = 0; i < gMsgWork.unk1C; i++) {
                VER_LABEL(LightKey_Interpolate, func_0068F4A0)(i);
            }
            MsgCam_UpdateCut();
            Backdrop_UpdateColour();
            Msg_TickCue();
            if (gOptions.halfRate != 0) {
                gMsgWorkPtr->frames += 2;
            } else {
                gMsgWorkPtr->frames += 1;
            }
            if (gMsgWorkPtr->frames >= gMsgWorkPtr->count) {
                gMsgWorkPtr->done = 1;
            }
        }
        break;
    }
}

/* The byte Msg_PlayQueued clears when the message loads: gGame.unkCA in File 1, the byte at 0xD0 in File 2, past
   the end of File 1's GameState. */
#define MSG_SKIP_BYTE VER(gGame.unkCA, ((s8 *)&gGame)[0xD0])

/* During a room change: plays the queued messages one after the other. Returns 1 when the queue is empty.
   File 2 calls its own message player and stops stream channels 0 and 1, not 1 and 2.
   Both games. */
#if 0
s32 Msg_PlayQueued(void) {
    s32 r;

    gMsgWorkPtr = &gMsgWork;
    r = 0;
    switch (gMsgWorkPtr->step) {
    case 0:
        gMsgWorkPtr->step++;
        break;
    case 1:
        VER_LABEL(Msg_Play, Msg_Play)();
        break;
    case 2:
        if (gMsgQueueReadPos == gMsgQueueWritePos) {
            gMsgWorkPtr->step = 0;
            r = 1;
            break;
        }
        LevelFade_ToColour(1, 0xFF000000);
        set_background_colour(0);
        gMsgWorkPtr->step++;
        gMsgWorkPtr->sub = 0;
        gMsgWorkPtr->sub2 = 0;
        gMsgWorkPtr->sub3 = 0;
        break;
    case 3:
        if (VER_LABEL(LevelFade_IsDone, func_1BB080)() == 0) {
            break;
        }
        /* File 2 stops channels 0 and 1 */
        stop_stream_channel(VER(1, 0));
        stop_stream_channel(VER(2, 1));
        Msg_ShowNext();
        if (gMsgWork.item == 0) {
            gMsgWork.owner = 0;
        } else {
            gMsgWork.owner = D_0048AC10.flagOwner[gMsgWork.item];
        }
        memset(gMsgWork.sets, 0, 0x9D8);
        VER_LABEL(func_005BC7D0, func_005C10C0)();
        Room_ClearForLeaving();
        if (Msg_LoadResources() != 0) {
            gGame.msgPlaying = 0;
            MSG_SKIP_BYTE = 0;
        } else {
            gGame.msgPlaying = 1;
        }
        gMsgWorkPtr->step = 1;
        gMsgWorkPtr->sub = 0;
        gMsgWorkPtr->sub2 = 0;
        gMsgWorkPtr->sub3 = 0;
        select_font6_reset_text_workspace();
        break;
    }
    return r;
}
#endif

/* Takes the next queued message: collects the players it is for (those in the room of its item's owner, or all),
   loads it and starts the fade.
   Runs when GamePhase_PlayMessage calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Msg_BeginNext(void) {
    s32 i;
    s32 n;
    s32 cnt;
    s32 st;
    s32 room;
    DrawObjFull *o;

    gGame.unk3A = 0;
    gGame.unk1E[0] = 0;
    gGame.unk3D[1] = 0;
    memset(&gMsgWork, 0, sizeof(gMsgWork));
    if (gMsgQueueReadPos == gMsgQueueWritePos) {
        gGame.msgPlaying = 0;
        VER_LABEL(gGame.unkCA, D_0048C02A[0]) = 0;
        return;
    }
    Msg_ShowNext(gMsgQueueReadPos);
    gGame.msgPlaying = 1;
    VER_LABEL(gGame.unkCA, D_0048C02A[0]) = 1;
    Msg_ClearActors();
    if (gMsgWork.item == 0) {
        gMsgWork.owner = 0;
    } else {
        gMsgWork.owner = D_0048AC10.flagOwner[gMsgWork.item];
    }
    cnt = D_0023BE14;
    gMsgWork.n = 0;
    for (i = 0, n = 0; i < cnt; i++) {
        o = &gPlayers[i];
        o->visible = 0; /* not drawn */
        st = o->status;
        if (st & VER(0x5E0, 0x1F0)) {
            continue;
        }
        if (gMsgWork.who2 == 4 || gMsgWork.who2 == 5) {
            if (gMsgWork.owner == 0) {
                continue;
            }
            room = gPlayers[gMsgWork.owner - 1].room;
            if (room != o->room) {
                continue;
            }
        } else if (gMsgWork.who2 == 6) {
            if (gMsgWork.owner - 1 != i && D_0048AC10.players[gMsgWork.owner - 1].room != o->room) {
                continue;
            }
        }
        gMsgWork.chr[n] = o->character;
        gMsgWork.status[n] = st;
        gMsgWork.pl[n] = o->kind;
        n++;
        gMsgWork.n++;
    }
    if (gMsgWork.owner != 0) {
        for (i = 0; i < gMsgWork.n; i++) {
            if (gMsgWork.pl[i] == gMsgWork.owner - 1) {
                gMsgWork.owner = i + 1;
                break;
            }
        }
    }
    gMsgWork.room[0] = gOptions.scenario;
    gMsgWork.room[1] = gOptions.room;
    gMsgWork.room[2] = gOptions.roomVariant;
    if (gMsgWork.kind != 1) {
        Room_ClearForLeaving();
        Msg_ReleaseForNext();
        AdxDelete__Fv();
    } else {
        func_00341B50();
    }
    D_003AEF6C[0] = 0;
    D_003AEF70[0] = -1;
    if (Msg_LoadResources() != 0) {
        gGame.msgPlaying = 0;
        VER_LABEL(gGame.unkCA, D_0048C02A[0]) = 0;
    }
    LevelFade_FromColour(1, 0xFF000000);
    Letterbox_Start(1, 0);
    select_font6_reset_text_workspace();
}
