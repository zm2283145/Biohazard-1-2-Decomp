// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > game flow > game setup > event_message_cues_f1.c */
/* File 1's start of a cue for a message played in a room change (MsgPlay_StartDueCues). */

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


extern u8 *D_0023A948[2];

/* Read through a call so the argument is loaded first.
   File 1 only. */
static inline s32 S32Val(s32 v) {
    return v;
}

/* Same as Msg_StartDueCues, timed by the message work that gMsgWorkPtr points to and reading the lines from the
   room's speech data (no caller has been found yet).
   File 1 only. */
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
        if (*tab != 0) {
            gMsgCueFx.dur = e->dur / 2;
            gMsgCueFx.index = e->fx;
            gMsgCueFx.data = (s32 *)(base + tab[gMsgCueFx.index * 2]);
            n = tab[gMsgCueFx.index * 2 + 1];
            pp = D_0023A948 + n - 1;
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
