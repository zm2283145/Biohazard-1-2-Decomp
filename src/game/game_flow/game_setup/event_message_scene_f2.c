/* FILE 2 ONLY | game > game flow > game setup > event_message_scene_f2.c */
/* File 2's staging of a message's characters and the players' acknowledgement of a message. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "gamecond.h"
#include "rwork.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "enemy.h"
#include "src/game/game_flow/game_setup/event_messages.h"
extern u8 gMsgPlayerAcks[];


#ifdef NON_MATCHING

#endif

#ifdef NON_MATCHING

/* A scene slot record (File 2 layout): what is placed in it and by which actor. */
typedef struct SceneSlot {
    s8 unk0; /* 0x00 */
    s8 index; /* 0x01: the table entry copied, or -1 */
    s8 unk2; /* 0x02 */
    s8 unk3; /* 0x03 */
    ActorScene *actor; /* 0x04 */
} SceneSlot;
extern u8 D_3618D0[];
void CharModel_ClearSlot(s32 slot, void *obj);
#endif

extern char D_00751F90[];
extern s8 D_00755BA0[];
extern s32 D_24AFCC;
s32 func_006B4BC0(u16 id, char *name);


#ifdef NON_MATCHING

/* REWRITE | 27 words off (97 vs 98) | confidence high | next: the original keeps the found index as an s8 in s4 and
   tests it again after the stores (dsll32/dsra32 pairs). */
/* Fills a scene slot's actor: copies the table actor whose id matches the actor's id (or marks the slot as new),
   resets its action and state, and ties the slot to it; when the slot is of kind 1 and a table actor was copied,
   releases that table actor's resource slot.
   File 2 only. */
void configure_scene_actor(ActorScene *actor, SceneSlot *slot, s8 kind) {
    u8 wanted = actor->unkBB0;
    s8 found = -1;
    u8 keepKind;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (gMsgWork.chr[i] == wanted) {
            slot->unk2 = 0;
            keepKind = actor->kind;
            memcpy(actor, &gPlayers[i], 0x1100);
            actor->kind = keepKind;
            found = i;
            break;
        }
    }
    if (i >= 8) {
        slot->unk2 = 1;
    }
    actor->active = 1;
    actor->visible = 0;
    actor->act[0] = 6;
    actor->act[3] = 0;
    actor->act[2] = 0;
    actor->act[1] = 0;
    actor->unkB50 = 0;
    actor->unkBC8 = 0;
    actor->unkBB0 = wanted;
    actor->unk1E2 = *(u16 *)&gOptionsRoom;
    memset(actor->unkB54, 0, 0x50);
    slot->unk0 = 0;
    slot->actor = actor;
    slot->unk3 = kind;
    actor->unk549 = kind;
    slot->index = found;
    if (found != -1 && slot->unk3 == 1) {
        slot->unk2 = 1;
        CharModel_ClearSlot(found, &gPlayers[found]);
        D_3618D0[found] = 0xFF;
    }
}
#endif

/* Marks a player's acknowledgement of a message: finds the message's slot by its file name and sets the player's bit
   in the slot's byte (our own player bit 0, any other the first free bit); offline it only raises a flag.
   File 2 only. */
void Msg_MarkPlayerAcknowledged(s32 player, u16 *rec) {
    char name[0x80];
    s32 slot;
    s32 bit;

    if (is_session_offline() == 1) {
        *(s8 *)gMsgPlayerAcks = 1;
        return;
    }
    sprintf(name, D_00751F90, rec[1], rec[2]);
    slot = func_006B4BC0(rec[0], name);
    if (slot >= 0) {
        if ((player & 0xFF) == gGamePlayerNo[0]) {
            D_00755BA0[slot] |= 1;
            return;
        }
        for (bit = 1; bit < D_24AFCC; bit++) {
            if (!(D_00755BA0[slot] & (1 << bit))) {
                D_00755BA0[slot] |= 1 << bit;
                return;
            }
        }
    }
}
