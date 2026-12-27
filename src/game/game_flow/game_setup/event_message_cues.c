// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > game flow > game setup > event_message_cues.c */
/* What a shown event message plays by time: its cues (caption lines), actions (scene flags, backdrop colour, camera
   words) and vibrations. Msg_RunFrame runs them once a frame; the MsgPlay_ versions serve a message played in a room
   change. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "src/game/game_flow/game_setup/event_messages.h"

/* The start of the room cameras' state (gRoomCameras): the two words a message's action sets. */
typedef struct {
    u8 unk0[0x1C];
    s32 unk1C;
    s32 unk20;
    u8 unk24[0x198 - 0x24];
} RoomCamsHead;
extern RoomCamsHead gRoomCameras[];


extern u8 *D_0023A950[2];
extern u8 D_00470090[];
void Msg_StartDueCues(void);
void Msg_RunDueActions(void);
void Msg_StartDueVibrations(void);
void Backdrop_RememberColourKey(MsgAction *e);

/* Runs what is due this frame in the messages being shown (a cue, actions, vibrations), counts the cue down and
   advances the message clock by one frame, or by two on half rate.
   Both games. */
void Msg_RunFrame(void) {
    Msg_StartDueCues();
    Msg_RunDueActions();
    Msg_StartDueVibrations();
    Backdrop_UpdateColour();
    Msg_TickCue();
    if (gOptions.halfRate != 0) {
        gMsgWork.frames += 2;
    } else {
        gMsgWork.frames += 1;
    }
}

/* Read through a call so the argument is loaded first.
   Both games. */
static inline s32 S32Val(s32 v) {
    return v;
}

/* Starts the next cue of the loaded messages once the message clock reaches its time: its caption lines are shown
   for the cue's duration.
   Both games. */
void Msg_StartDueCues(void) {
    MsgCue *e = gNextMsgCue;
    u16 now;
    u16 t;
    s32 n;
    s32 i;
    u8 **pp;
    u8 *base;
    s32 *tab;

    if (e == NULL) {
        return;
    }
    now = gMsgWork.frames;
    t = e->time;
    if (gOptions.halfRate != 0) {
        t >>= 1;
        now >>= 1;
    }
    if (t == now) {
        base = (u8 *)((s32)gOptions.unk6C + 0x10000);
        tab = (s32 *)(base + 4);
        memset(&gMsgCueFx, 0, sizeof(gMsgCueFx));
        if (*tab != 0) {
#ifdef VERSION_F2
            /* File 2 halves it only at half rate. */
            if (gOptions.halfRate != 0) {
                gMsgCueFx.dur = e->dur / 2;
            } else {
                gMsgCueFx.dur = e->dur;
            }
#else
            gMsgCueFx.dur = e->dur / 2;
#endif
            gMsgCueFx.index = e->fx;
            gMsgCueFx.data = (s32 *)(base + tab[gMsgCueFx.index * 2]);
            n = tab[gMsgCueFx.index * 2 + 1];
            pp = D_0023A950 + n - 1;
            for (i = 0; i < n; i++) {
                create_text_message_unless_suppressed(0, 0, *pp + i * 0x16, S32Val(gMsgCueFx.dur), 0x18,
                        base + gMsgCueFx.data[i]);
            }
        }
        e++;
        if (e->time == 0xFFFF) {
            e = NULL;
        }
    }
    gNextMsgCue = e;
}

/* Runs each action of the loaded messages whose time has come, once: kind 0 retires the entry, kind 1 sets the scene
   flag table and the camera's two words, kind 2 starts the backdrop colour change (probably).
   Both games. */
void Msg_RunDueActions(void) {
    MsgAction *e = D_0023BD6C;
    u16 t;
    u16 now;
    s32 i;
    s32 j;
    s32 k;
    u16 bits;

    if (e == NULL) {
        return;
    }
    for (i = 0; i < gMsgWork.n2; i++, e++) {
        now = gMsgWork.frames;
        t = e->time;
        if (gOptions.halfRate != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            if (e->kind == 0) {
                e->time = 0xFFFF;
            } else if (e->kind == 1) {
                for (j = 0; j < 8; j++) {
                    bits = e->bits[j];
                    for (k = 0; k < 16; k++) {
                        D_00470090[0x8A0 + j * 0x10 + k] = (bits & (1 << k)) != 0;
                    }
                }
                gRoomCameras[0].unk1C = e->a[0];
                gRoomCameras[0].unk1C |= e->a[1] << 16;
                gRoomCameras[0].unk20 = e->b[0];
                gRoomCameras[0].unk20 |= e->b[1] << 16;
                e->time = 0xFFFF;
            } else if (e->kind == 2) {
                Backdrop_RememberColourKey(e);
            }
        }
    }
}

/* Same as Msg_RunDueActions, timed by the message work that gMsgWorkPtr points to (no caller has been found yet, so
   it is not proven to be the message played in a room change).
   Both games. */
void MsgPlay_RunDueActions(void) {
    MsgAction *e = D_0023BD6C;
    u16 t;
    u16 now;
    s32 i;
    s32 j;
    s32 k;
    u16 bits;

    if (e == NULL) {
        return;
    }
    for (i = 0; i < gMsgWork.n2; i++, e++) {
        now = gMsgWorkPtr->frames;
        t = e->time;
        if (gOptions.halfRate != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            if (e->kind == 0) {
                e->time = 0xFFFF;
            } else if (e->kind == 1) {
                for (j = 0; j < 8; j++) {
                    bits = e->bits[j];
                    for (k = 0; k < 16; k++) {
                        D_00470090[0x8A0 + j * 0x10 + k] = (bits & (1 << k)) != 0;
                    }
                }
                gRoomCameras[0].unk1C = e->a[0];
                gRoomCameras[0].unk1C |= e->a[1] << 16;
                gRoomCameras[0].unk20 = e->b[0];
                gRoomCameras[0].unk20 |= e->b[1] << 16;
                e->time = 0xFFFF;
            } else if (e->kind == 2) {
                Backdrop_RememberColourKey(e);
            }
        }
    }
}

/* Starts the controller vibration of each vibration entry whose time has come, once.
   Both games. */
void Msg_StartDueVibrations(void) {
    MsgCall *e = D_0023BD68;
    u16 t;
    u16 now;
    s32 i;

    if (e == NULL) {
        return;
    }
    for (i = 0; i < gMsgWork.n3; i++, e++) {
        now = gMsgWork.frames;
        t = e->time;
        if (gOptions.halfRate != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            start_pad0_vibration(e->arg);
            e->time = 0xFFFF;
        }
    }
}

/* Same as Msg_StartDueVibrations, timed by the message work that gMsgWorkPtr points to (no caller has been found
   yet).
   Both games. */
void MsgPlay_StartDueVibrations(void) {
    MsgCall *e = D_0023BD68;
    u16 t;
    u16 now;
    s32 i;

    if (e == NULL) {
        return;
    }
    for (i = 0; i < gMsgWork.n3; i++, e++) {
        now = gMsgWorkPtr->frames;
        t = e->time;
        if (gOptions.halfRate != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            start_pad0_vibration(e->arg);
            e->time = 0xFFFF;
        }
    }
}

/* Counts the running cue's duration down and clears the cue when it reaches 0.
   Both games. */
void Msg_TickCue(void) {
    MsgFx *fx = &gMsgCueFx;
    s16 d;

    if (gMsgCueFx.dur != 0) {
        d = fx->dur - 1;
        fx->dur = d;
        if (d <= 0) {
            fx->dur = 0;
            fx->data = NULL;
        }
    }
}

extern u8 *D_0023A948[2];

/* Same as Msg_StartDueCues, timed by the message work that gMsgWorkPtr points to and reading the lines from the
   room's speech data.
   Both games. */
void MsgPlay_StartDueCues(void) {
    MsgCue *e = gNextMsgCue;
    u16 t;
    u16 now;
    s32 n;
    s32 i;
    u8 **pp;
    u8 *base;
    s32 *tab;

    if (e == NULL) {
        return;
    }
    now = gMsgWorkPtr->frames;
    t = e->time;
    if (gOptions.halfRate != 0) {
        t >>= 1;
        now >>= 1;
    }
    if (t == now) {
        base = gOptions.speech;
        tab = (s32 *)(base + 4);
        memset(&gMsgCueFx, 0, sizeof(gMsgCueFx));
#ifdef VERSION_F1_PAL
        if (tab[gMsgCueFx.index * 2] != 0) {    /* SLES_515.89 reads the entry through the index it has just cleared */
#else
        if (*tab != 0) {
#endif
#ifdef VERSION_F2
            if (gOptions.halfRate != 0) {
                gMsgCueFx.dur = e->dur / 2;
            } else {
                gMsgCueFx.dur = e->dur;
            }
#else
            gMsgCueFx.dur = e->dur / 2;
#endif
            gMsgCueFx.index = e->fx;
            gMsgCueFx.data = (s32 *)(base + tab[gMsgCueFx.index * 2]);
            n = tab[gMsgCueFx.index * 2 + 1];
#ifdef VERSION_F1_PAL
            if (n != 0 && n < 4) {    /* SLES_515.89 shows one to three lines only */
                pp = D_0023A948 + n - 1;
                for (i = 0; i < n; i++) {
                    create_text_message_unless_suppressed(0, 0, *pp + i * 0x16, S32Val(gMsgCueFx.dur), 0x18,
                            base + gMsgCueFx.data[i]);
                }
            }
#else
            pp = D_0023A948 + n - 1;
            for (i = 0; i < n; i++) {
                create_text_message_unless_suppressed(0, 0, *pp + i * 0x16, S32Val(gMsgCueFx.dur), 0x18,
                        base + gMsgCueFx.data[i]);
            }
#endif
        }
        e++;
        if (e->time == 0xFFFF) {
            e = NULL;
        }
    }
    gNextMsgCue = e;
}
