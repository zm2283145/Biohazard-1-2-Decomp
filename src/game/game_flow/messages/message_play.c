// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > game flow > messages > message_play.c */
/* Playing messages: the state machine that runs one message from its stream start to its end or skip, and the queue
   that plays the messages waiting during a room change. */

#include "common.h"
#include "game_setup.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "enemy.h"
#include "gamedecl.h"

extern u32 gCtrl[];        /* buttons pressed this frame (unsized: not $gp-relative) */
extern s32 D_003AEF70[];
s32 query_stream_channel_start_ready(s32 a);
s32 Movie_GetState(void);
s32 Movie_IsRunning(void);
void conditionally_release_stream_start_wait(s32 a);
void Movie_Destroy(void);
void Msg_ShowNext();           /* (s16, unused: one call passes nothing) */
void Movie_PlayMessageMovies(void);
s32 LevelFade_ToColour(s16 frames, u32 color);
s32 LevelFade_IsDone(void);
void stop_stream_channel(s32 n);
void Letterbox_Start(s32 a, s32 b);
void Msg_ReleaseSceneResources(void);
#ifdef VERSION_F2
void func_005C10C0(void);
void func_005C1F60(void);   /* File 2's own Msg_Play */
#endif
void prepare_message_demo_stream(void);
void select_demo_streams_for_messages(void);
void Movie_StopPlayback(void);
void restore_channel_level_and_unpause(s32 n);
void stop_stream_channel_after_backend_noop(s32 n);
void interpolate_cutscene_light_position_colors_radius_and_mirror_kind_two_candidate(s8 i);
void MsgCam_UpdateCut(void);
void optionally_send_scene_ack_tuple_then_apply_local_ack_candidate(s16 *m);

#ifndef VERSION_F2
extern u8 MsgPlay_RunDueActions[];
extern u8 MsgPlay_StartDueCues[];
extern u8 MsgPlay_StartDueVibrations[];
extern u8 Msg_RunCameraCuts[];
extern u8 Msg_RunEffects[];
extern u8 Msg_RunEmptySlot[];
extern u8 Msg_RunLightChanges[];
extern u8 Msg_RunRoomLights[];
extern u8 Msg_RunSectionMoves[];
extern u8 Msg_RunSetMoves[];
extern u8 Msg_RunThingMoves[];
void Msg_CheckSkipRequest(void);
#endif

#ifndef VERSION_F2
void (*D_006D8A70[16])(void) = {
    (void (*)(void))Msg_RunSectionMoves,   (void (*)(void))Msg_RunSetMoves,
    (void (*)(void))Msg_RunThingMoves,     (void (*)(void))Msg_RunEffects,
    (void (*)(void))MsgPlay_StartDueCues,  (void (*)(void))Msg_RunLightChanges,
    (void (*)(void))MsgPlay_RunDueActions, (void (*)(void))MsgPlay_StartDueVibrations,
    (void (*)(void))Msg_RunCameraCuts,     (void (*)(void))Msg_RunRoomLights,
    (void (*)(void))Msg_RunEmptySlot,      (void (*)(void))Msg_RunEmptySlot,
    (void (*)(void))Msg_RunEmptySlot,      (void (*)(void))Msg_RunEmptySlot,
    (void (*)(void))Msg_RunEmptySlot,      (void (*)(void))Msg_CheckSkipRequest,
};
#endif

/* File 1: resumes stream channel 1 (File 2's twin is StreamChannel0_Resume in event_messages_f2.c).
   File 1 only. */
void Msg_ResumeStream(void) {
    restore_channel_level_and_unpause(1);
}

/* File 1: stops stream channel 1 (File 2's twin is StreamChannel0_Stop in event_messages_f2.c).
   File 1 only. */
void Msg_StopStream(void) {
    stop_stream_channel_after_backend_noop(1);
}

/* Each frame of a message: START, pressed outside its first and last 32 frames, asks to skip the message.
   Both games. */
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

/* NOT USED BY FILE 2: its own is in game/game_flow/messages/message_play_port_f2.c. */
/* Plays a message, one step per call: (0) starts the stream or movie, (1) waits for the stream, (2) waits for the
   movie to start, (3) runs each frame until the message ends or is skipped.
   File 1 only. */
void Msg_Play(void) {
    s32 end;
    s32 i;

    switch (gMsgWorkPtr->sub) {
    case 0:
        if (gMsgWorkPtr->kind == 1) {
            if (gGame.msgCount == 1) {
                prepare_message_demo_stream();
            } else {
                select_demo_streams_for_messages();
            }
        } else {
            prepare_message_demo_stream();
        }
        gMsgWorkPtr->sub++;
        break;
    case 1:
        if (gMsgWorkPtr->kind == 1) {
            if (gGame.msgCount == 1 && query_stream_channel_start_ready(1) == 0) {
                break;
            }
        } else if (query_stream_channel_start_ready(1) == 0) {
            break;
        }
        if (gMsgWorkPtr->kind == 0) {
            gMsgWorkPtr->sub = 3;
            conditionally_release_stream_start_wait(1);
            LevelFade_FromColour(1, 0xFF000000);
            Backdrop_Init(0xFF000000);
        } else {
            Movie_PlayMessageMovies();
            gMsgWorkPtr->sub++;
        }
        gMsgWorkPtr->frames = 0;
        gMsgWorkPtr->done = 0;
        gMsgWorkPtr->scene = 0;
        gMsgWorkPtr->ended = 0;
        break;
    case 2:
        if (Movie_GetState() == 2) {
            gMsgWorkPtr->sub++;
            if (gGame.msgCount == 1) {
                conditionally_release_stream_start_wait(1);
            }
            if (gGame.msgCount > 1) {
                Msg_ResumeStream();
            }
            Backdrop_Init(0xFF000000);
            LevelFade_FromColour(1, 0xFF000000);
        }
        break;
    case 3:
        end = 0;
        if (gMsgWorkPtr->kind != 0) {
            if (Movie_IsRunning() == 0) {
                end = 1;
            }
        } else {
            end |= gMsgWorkPtr->done;
        }
        if (Msg_AllSeenToEnd() != 0) {
            gMsgWorkPtr->step++;
            gMsgWorkPtr->sub = 0;
            gMsgWorkPtr->sub2 = 0;
            gGame.unk3D[1] = 0;
            clear_message_queue();
            stop_stream_channel(1);
            stop_stream_channel(2);
            flSndAllStop();
            if (gMsgWorkPtr->kind != 0) {
                Movie_StopPlayback();
                Movie_Destroy();
                Msg_StopStream();
            }
            if (is_session_submode_1_or_2() == 1) {
                Msg_RunNothing();
            }
        } else if (end != 0) {
            if (gMsgWorkPtr->kind != 0) {
                Movie_StopPlayback();
                Msg_StopStream();
            }
            gMsgWorkPtr->step++;
            gMsgWorkPtr->sub = 0;
            gMsgWorkPtr->sub2 = 0;
            gGame.unk3D[1] = 0;
            stop_stream_channel(1);
            stop_stream_channel(2);
            flSndAllStop();
            clear_message_queue();
        } else {
            for (i = 0; i < 16; i++) {
                D_006D8A70[i]();
            }
            MsgCam_UpdateKeys();
            for (i = 0; i < gMsgWork.unk1C; i++) {
                interpolate_cutscene_light_position_colors_radius_and_mirror_kind_two_candidate(i);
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
#define MSG_SKIP_BYTE VER_LABEL(gGame.unkCA, ((s8 *)&gGame)[0xD0])

/* During a room change: plays the queued messages one after the other. Returns 1 when the queue is empty.
   File 2 calls its own message player and stops stream channels 0 and 1, not 1 and 2.
   Both games. */
s32 Msg_PlayQueued(void) {
    s32 r;

    gMsgWorkPtr = &gMsgWork;
    r = 0;
    switch (gMsgWorkPtr->step) {
    case 0:
        gMsgWorkPtr->step++;
        break;
    case 1:
        VER_LABEL(Msg_Play, func_005C1F60)();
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
        if (LevelFade_IsDone() == 0) {
            break;
        }
        /* File 2 stops channels 0 and 1 */
        stop_stream_channel(VER(1, 0));
        stop_stream_channel(VER(2, 1));
        Msg_ShowNext();
        if (gMsgWork.item == 0) {
            gMsgWork.owner = 0;
        } else {
            gMsgWork.owner = gEventFlagOwners[gMsgWork.item];
        }
        memset(gMsgWork.sets, 0, 0x9D8);
        VER_LABEL(Msg_ReleaseSceneResources, func_005C10C0)();
        Room_ClearForLeaving();
        if (Msg_LoadResources() != 0) {
            gGame.unk28 = 0;
            MSG_SKIP_BYTE = 0;
        } else {
            gGame.unk28 = 1;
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

/* Takes the next queued message: collects the players it is for (those in the room of its item's owner, or all),
   loads it and starts the fade.
   File 1 only. */
#ifdef VERSION_F1
void Msg_BeginNext(void) {
    s32 i;
    s32 n;
    s32 cnt;
    s32 st;
    DrawObjFull *o;

    gGame.unk3A = 0;
    gGame.unk1E[0] = 0;
    gGame.unk3D[1] = 0;
    memset(&gMsgWork, 0, sizeof(gMsgWork));
    if (gMsgQueueReadPos == gMsgQueueWritePos) {
        gGame.unk28 = 0;
        gGame.unkCA = 0;
        return;
    }
    Msg_ShowNext(gMsgQueueReadPos);
    gGame.unk28 = 1;
    gGame.unkCA = 1;
    Msg_ClearActors();
    if (gMsgWork.item == 0) {
        gMsgWork.owner = 0;
    } else {
        gMsgWork.owner = gEventFlagOwners[gMsgWork.item];
    }
    cnt = D_0023BE14;
    gMsgWork.n = 0;
    for (i = 0, n = 0; i < cnt; i++) {
        o = &gPlayers[i];
        o->visible = 0;
        st = o->status;
        if (st & 0x5E0) {
            continue;
        }
        if (gMsgWork.who2 == 4 || gMsgWork.who2 == 5) {
            if (gMsgWork.owner == 0) {
                continue;
            }
            if ((&gPlayers[-1])[gMsgWork.owner].room != o->room) {
                continue;
            }
        } else if (gMsgWork.who2 == 6) {
            if (gMsgWork.owner - 1 != i && D_0048AC10.players[gMsgWork.owner - 1][1] != o->room) {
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
        gGame.unk28 = 0;
        gGame.unkCA = 0;
    }
    LevelFade_FromColour(1, 0xFF000000);
    Letterbox_Start(1, 0);
    select_font6_reset_text_workspace();
}
#endif
