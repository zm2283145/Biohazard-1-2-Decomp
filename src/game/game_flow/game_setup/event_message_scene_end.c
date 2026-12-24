/* BOTH GAMES | game > game flow > game setup > event_message_scene_end.c */
/* File 1's staging of a message's characters, the players' acknowledgement of a message and the end of a played
   message. */

#include "common.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"
#include "ver.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "vu0.h"
#include "room.h"
#include "message.h"
#include "src/game/game_flow/game_setup/event_messages.h"

extern s8 D_0048BF88[];
extern s8 D_0048C02A[];
extern u8 gMsgPlayerAcks[];
extern u8 D_0048AE90[];
extern u8 D_0048AE91[];
extern u32 D_0023BE14;          /* how many players */
void Msg_ReleaseSceneResources(void);
#ifdef VERSION_F2
void func_005C10C0(void);   /* File 2's version of Msg_ReleaseSceneResources */
#endif
void Letterbox_Start(s32 a, s32 b);
extern u8 D_0035FFFF[];
extern u8 D_00360000[];
extern u8 D_00360001[];
extern u32 D_00360004[];
s32 is_session_offline(void);

typedef struct {
    u8 pad0[2];
    u16 id;
    u8 pad4[2];
    s16 value;
    s32 extra;
    u8 padC[0x18];
} ListEntry;

typedef struct {
    u8 pad0[0x140];
    s32 count;
    s32 value[16];
    s32 extra[16];
} ListOut;

extern struct { ListEntry *list; u8 pad[0x1C]; } D_360E8C[];
extern u8 D_360110[];

/* A scene actor's record: its slot in the roster table and the actor behind it. */
typedef struct {
    s8 active;
    s8 index;
    s8 reused;
    s8 owner;
    DrawObjFull *obj;
} SceneActorSlot;

/* The members of a scene actor that object.h does not name yet. */
typedef struct {
    u8 pad0[VER(0xB38, 0xB38)];
    s8 unkB38;
    u8 padB39[0xB3C - 0xB39];
    u8 work[0x50];
} SceneActorView;

extern u8 D_003600C0[];
void *memcpy(void *d, const void *s, u32 n);
void CharModel_ClearSlot(s32 slot, DrawObjFull *obj);

/* Ends a played message: releases the models of its characters, gives the room and our player back to the scenario
   and clears the staging, the text queue and the vibration. When our player has no saved room, File 2 also
   copies the room it takes to gOptionsScenario[4].
   Both games. */
void MsgPlay_End(void) {
    s32 i;
    u32 n;

    D_0048BF88[0] = 0;
    D_0048C02A[0] = 0;
    gMsgPlayerAcks[0] = 0;
    VER(Msg_ReleaseSceneResources, func_005C10C0)();
    Letterbox_Start(1, 1);
    for (i = 0; i < 16; i++) {
        if (gMsgWork.sets[i].type == 0 && gMsgWork.sets[i].loaded != 0) {
            void *o = (void *)gMsgWork.sets[i].id;
            CharModel_ClearSlot(((u8 *)o)[3], o);
        }
    }
    release_motion_family0();
    gOptionsScenario[0] = gMsgWork.room[0];
    gOptionsScenario[2] = gMsgWork.room[2];
    if (D_0048AE90[gGamePlayerNo[0] * 3] != 0) {
        gOptionsScenario[1] = gMsgWork.room[1];
    } else {
        gOptionsScenario[1] = D_0048AE91[gGamePlayerNo[0] * 3];
#ifdef VERSION_F2
        gOptionsScenario[4] = gOptionsScenario[1];
#endif
    }
    for (n = 0; n < D_0023BE14; n++) {
        gPlayers[n].flags |= 0x80;
    }
    gMsgWork.objs = 0;
    gMsgWork.things = 0;
    clear_text_queue_and_unregister();
    flCompact();
    stop_pad0_vibration();
    Backdrop_Init(0);
}

#ifdef NON_MATCHING
/* 20 of 42 words differ, registers and address order only: the original keeps the entry pointer in $t2 and reuses
   the slot offset for the output base */

#ifdef VERSION_F1
/* Copies up to 15 (value, extra) entries of a character's list into the message set of the same slot and counts
   them.
   File 1 only. */
void MsgSet_LoadMoves(s32 slot) {
    s32 i;
    s32 *cnt;
    ListOut *out;
    ListEntry *e;

    e = D_360E8C[slot].list;
    *(s32 *)(D_360110 + slot * 0x8C) = 0;
    if (e->id != 0xFFFF) {
        out = (ListOut *)((u8 *)&gMsgWork + slot * 0x8C);
        cnt = &out->count;
        for (i = 0; i < 15; i++, e++) {
            if (e->id == 0xFFFF) {
                break;
            }
            *cnt = *cnt + 1;
            out->value[i] = e->value;
            out->extra[i] = e->extra;
        }
    }
}
#endif
#endif

#ifdef NON_MATCHING   /* 9 words differ (registers in the item-owner branch) */

/* Fills a scene actor from the roster entry whose character matches (copying the whole actor but keeping its kind),
   or sets it up fresh when none does, and starts it in action 6; an entry taken over from a roster slot of owner 1
   frees that slot's model.
   File 1 only. */
#pragma push
#pragma opt_loop_invariants off
#ifdef VERSION_F1
void configure_scene_actor(DrawObjFull *o, SceneActorSlot *slot, s8 owner) {
    SceneActorView *v = (SceneActorView *)o;
    s32 i;
    u8 kind;
    s32 found;
    u8 savedKind;
    s16 index;

    found = -1;
    kind = o->character;
    for (i = 0; i < 8; i++) {
        if (gMsgWork.chr[i] == kind) {
            slot->reused = 0;
            savedKind = o->kind;
            memcpy(o, &gPlayers[i], 0x10E0);
            o->kind = savedKind;
            found = (s8)i;
            goto placed;
        }
    }
    slot->reused = 1;
placed:
    o->active = 1;
    o->visible = 0;
    o->act[0] = 6;
    o->act[3] = 0;
    o->act[2] = 0;
    o->act[1] = 0;
    v->unkB38 = 0;
    o->npcModel = 0;
    o->character = kind;
    o->room = gOptions.room;
    memset(v->work, 0, 0x50);
    slot->active = 0;
    slot->obj = o;
    slot->owner = owner;
    o->form = owner;
    slot->index = found;
    index = (s8)found;
    if (index != -1 && slot->owner == 1) {
        slot->reused = 1;
        CharModel_ClearSlot(index, &gPlayers[index]);
        D_003600C0[index] = 0xFF;
    }
}
#endif
#pragma pop
#endif

#ifdef VERSION_F1
/* Marks a player's acknowledgement of the message that is up: our own player sets bit 0, any other the first free
   bit, but only when the record is the one being shown; offline it only raises bit 0.
   File 1 only. */
void Msg_MarkPlayerAcknowledged(u8 slot, u16 *ack) {
    u32 i;

    if (is_session_offline() == 1) {
        gMsgPlayerAcks[0] = 1;
        return;
    }
    if (D_0035FFFF[0] == ack[0] && D_00360000[0] == ack[1] && D_00360001[0] == ack[2] && D_00360004[0] == ack[4]) {
        if (slot == gGame.playerNo) {
            gMsgPlayerAcks[0] |= 1;
            return;
        }
        for (i = 1; i < D_0023BE14; i++) {
            if (!(gMsgPlayerAcks[0] & (1 << i))) {
                gMsgPlayerAcks[0] |= (1 << i);
                return;
            }
        }
    }
}
#endif
