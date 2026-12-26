#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | game > game flow > game setup > event_messages.h */
#ifndef EVENT_MESSAGES_H
#define EVENT_MESSAGES_H

#include "common.h"
#include "ver.h"
#include "game.h"
#include "object.h"
#include "message.h"

/* Declarations the event message files and the model loading share. */

extern MsgWork *gMsgWorkPtr;
void MsgPlay_UpdateActors(u8 unused);
void *memset(void *p, s32 c, u32 n);
void create_text_message_unless_suppressed(s32 a, s32 b, u8 *c, s16 d, s32 e, u8 *f);
extern DrawObjFull gPlayers[];

/* The cue's effect, from the room's dm file. */
typedef struct {
    s32 unk0;
    s32 index;          /* 0x04 */
    s16 dur;            /* 0x08 */
    s16 unkA;
    s32 unkC;
    s32 *data;          /* 0x10: offsets in the dm file */
} MsgFx;

extern MsgFx gMsgCueFx;

#endif

#else
#ifndef EVENT_MESSAGES_H
#define EVENT_MESSAGES_H

#include "common.h"
#include "ver.h"
#include "game.h"
#include "object.h"
#include "message.h"

/* Declarations the event message files and the model loading share. */

extern MsgWork *gMsgWorkPtr;
void MsgPlay_UpdateActors(u8 unused);
void *memset(void *p, s32 c, u32 n);
void create_text_message_unless_suppressed(s32 a, s32 b, u8 *c, s16 d, s32 e, u8 *f);
extern DrawObjFull gPlayers[];

/* The cue's effect, from the room's dm file. */
typedef struct {
    s32 unk0;
    s32 index;          /* 0x04 */
    s16 dur;            /* 0x08 */
    s16 unkA;
    s32 unkC;
    s32 *data;          /* 0x10: offsets in the dm file */
} MsgFx;

extern MsgFx gMsgCueFx;

#endif

#endif
