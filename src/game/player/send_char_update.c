// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > send_char_update.c */
/* Online: telling the other machines about a character this one runs, in messages of a few kinds (char_update_msg.h).
   In an offline game the parts that concern other characters are done here at once. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "enums/actor_type.h"
#include "game.h"
#include "npc.h"
#include "object.h"
#include "options.h"
#include "thing.h"
#include "game_player_decls.h"
#include "send_char_update.h"

/* Marks in the status whether the character stands (File 2 also: whether it aims).
   Written this way so it rebuilds the original exactly; the game plays the same. match: a macro: the original reads
   the status again after each step. */
#ifdef VERSION_F2
#define MARK_STANDING(o)                    \
    if (func_00638BB0(o)) {                 \
        o->status |= 0x20000;               \
    } else {                                \
        o->status &= ~0x20000;              \
    }                                       \
    if (o->status & 0x20000) {              \
        if (Char_IsAiming((ActorD *)o)) {             \
            o->status |= 0x40000;           \
        } else {                            \
            o->status &= ~0x40000;          \
        }                                   \
    } else {                                \
        o->status &= ~0x40000;              \
    }
#else
#define MARK_STANDING(o)                    \
    if (Char_IsStandingStep(o)) {           \
        o->status |= 0x8000000;             \
    } else {                                \
        o->status &= ~0x8000000;            \
    }
#endif

/* Sends the other machines a message of a kind about a character this one runs (our player, or an NPC whose status
   says so): 1 its whole state, 2 where it is, 3 the door it goes through, 4 what it picks up, 5 the hit it took, 6
   where it is moved to (File 2: what it holds), 7 what happens to items, 8 a joint action, 9 the object it pushes, 10,
   12 and 15 what it carries, 11 what it says, 14 its health. Not while a message plays, nor when the last one was of
   the same kind.
   Both games. */
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind) {
    CharUpdateMsg m;
    s32 pri = 4;
    DrawObjFull *p;

    if (is_session_submode_1_or_2() && gGame.msgPlaying == 0) {
        switch (o->type) {
        case ACTOR_TYPE_PLAYER:
            if (o->kind != gGame.playerNo) {
                return;
            }
            break;
        case ACTOR_TYPE_NPC:
            if (!(o->status & VER(0x10000000, 0x80000))) {
                return;
            }
            break;
        default:
            return;
        }
        if (!(o->status & VER(4, 0x200)) && D_0023BF0C != kind) {
            m.unk3 = 0;
            m.unk2 = 0;
            switch (kind) {
            case 0:
                return;
            case 1:
                pri = 4;
                MARK_STANDING(o);
#ifdef VERSION_F2
                if (get_session_mode_byte() == 1) {
                    o->f2_unkBD3[0] = roll_eight_chances((ActorD *)o, (u16)o->weaponKind,
                                                            D_00726F9C[(u16)o->weaponKind][0]);
                }
#endif
                m.kind = kind;
                m.len = 0x2C;
                m.u.state.act[0] = o->act[0];
                m.u.state.act[1] = o->act[1];
                m.u.state.act[2] = o->act[2];
                m.u.state.act[3] = o->act[3];
#ifdef VERSION_F2
                m.u.state.x = o->pos[0];
                m.u.state.y = o->pos[1];
                m.u.state.z = o->pos[2];
                m.u.state.heading = o->rot[1];
                m.u.state.hp = o->hp;
                m.u.state.status = o->status;
                m.u.state.room = o->room;
                m.u.state.virusBand = Player_GetVirusBandLocal();
                m.u.state.handItem = o->handItem;
                m.u.state.useItem = o->useItem;
                m.u.state.unkC80 = o->unkC80[0];
                m.u.state.unkCB0 = o->unkCB0;
                m.u.state.aimPitch = o->aimPitch;
                m.u.state.unkCDC = o->unkCDC;
                m.u.state.unkCAA[0] = o->loadItem;
                m.u.state.unkCAA[1] = o->loadWith;
                m.u.state.chance = o->f2_unkBD3[0];
#else
                m.u.state.room = o->room;
                m.u.state.x = o->pos[0];
                m.u.state.y = o->pos[1];
                m.u.state.z = o->pos[2];
                m.u.state.heading = o->rot[1];
                m.u.state.hp = o->hp;
                m.u.state.status = o->status;
                m.u.state.handItem = o->handItem;
                m.u.state.useItem = o->useItem;
                m.u.state.unkC80 = o->unkC80[0];
                m.u.state.unkCB0 = o->unkCB0;
                m.u.state.aimPitch = o->aimPitch;
                m.u.state.aimPitchAdd = o->aimPitchAdd;
                m.u.state.unkCDC = o->unkCDC;
                m.u.state.virusBand = Player_GetVirusBandLocal();
                m.u.state.unkCAA[0] = o->loadItem;
                m.u.state.unkCAA[1] = o->loadWith;
#endif
                if (o->flags & 0x20000000) {
                    m.u.state.flag29 = 1;
                } else {
                    m.u.state.flag29 = 0;
                }
                if (o->type == ACTOR_TYPE_NPC) {
                    m.u.state.npcModel = o->npcModel;
                }
                D_0023BF0C = kind;
                break;
            case 2:
                pri = 2;
                MARK_STANDING(o);
                m.kind = kind;
#ifdef VERSION_F2
                m.len = 0x14;
                m.u.place.status = o->status;
                m.u.place.x = o->pos[0];
                m.u.place.y = o->pos[1];
                m.u.place.z = o->pos[2];
                m.u.place.heading = o->rot[1];
#else
                m.len = 0x18;
                m.u.place.x = o->pos[0];
                m.u.place.y = o->pos[1];
                m.u.place.z = o->pos[2];
                m.u.place.heading = o->rot[1];
                m.u.place.status = o->status;
#endif
                m.u.place.virusBand = Player_GetVirusBandLocal();
                break;
            case 3:
                m.kind = kind;
                pri = 4;
                m.len = 0x20;
                m.u.door = *(CharDoorMsg *)&o->doorPending;
                break;
            case 4:
                m.kind = kind;
                m.len = 8;
                pri = 4;
                m.u.pickUp = *(CharPickUpMsg *)&o->pickUpAsked;
                break;
            case 5:
#ifdef VERSION_F2
                pri = 4;
#endif
#ifdef VERSION_F2
                o->status &= ~0x60000;
#endif
                m.kind = kind;
                m.len = VER(0x34, 0x38);
#ifndef VERSION_F2
                pri = 4;
#endif
                m.u.hit.act[0] = o->act[0];
                m.u.hit.act[1] = o->act[1];
                m.u.hit.act[2] = o->act[2];
                m.u.hit.act[3] = o->act[3];
                m.u.hit.x = o->pos[0];
                m.u.hit.y = o->pos[1];
                m.u.hit.z = o->pos[2];
                m.u.hit.heading = o->rot[1];
                m.u.hit.hp = o->hp;
#ifdef VERSION_F2
                m.u.hit.status = o->status;
                m.u.hit.room = o->room;
#else
                m.u.hit.room = o->room;
                m.u.hit.status = o->status;
#endif
                m.u.hit.hitterType = o->hitterType;
                m.u.hit.hitterIndex = o->hitterIndex;
                m.u.hit.hitterOwnerType = o->hitterOwnerType;
                m.u.hit.hitterOwnerIndex = o->hitterOwnerIndex;
                m.u.hit.hitStrength = o->hitStrength;
                m.u.hit.hitMotion = o->hitMotion;
                m.u.hit.unk14C = o->unk14C;
                m.u.hit.hitKind = o->hitKind;
#ifdef VERSION_F2
                m.u.hit.hitWeapon = o->hitWeapon;
#endif
                m.u.hit.hitFlags = o->hitFlags;
                m.u.hit.virusBand = Player_GetVirusBandLocal();
                m.u.hit.hitDir = *(Vec3 *)o->hitDir;
                m.u.hit.partner = o->partner;
                if (o->type == ACTOR_TYPE_NPC) {
                    m.u.hit.npcModel = o->npcModel;
                }
                D_0023BF0C = kind;
                break;
            case 6:
                m.kind = kind;
                m.len = VER(0x14, 8);
                pri = 4;
#ifdef VERSION_F2
                m.u.move.handItem = o->handItem;
                m.u.move.unkFB0 = o->unk_FB0[0];
#else
                m.u.move.x = o->moveStart[0];
                m.u.move.y = o->moveStart[1];
                m.u.move.z = o->moveStart[2];
                m.u.move.heading = o->moveHeading;
#endif
                break;
            case 7:
                m.kind = kind;
                m.len = 0xC;
                pri = 4;
                m.u.item.events = o->itemEvents;
                m.u.item.itemA = o->itemA;
                m.u.item.itemB = o->itemB;
                m.u.item.holder = o->itemHolder;
                m.u.item.unkDA5 = o->unkDA5;
                m.u.item.useItem = o->useItem;
                if (is_session_offline() == 1) {
                    if ((o->itemEvents & 1) && o->itemB) {
                        gPlayers[o->itemB - 1].pickUpAsked = 2;
                        gPlayers[o->itemB - 1].pickUpHeight = 0;
                        gPlayers[o->itemB - 1].pickUpItem = o->pickUpItem;
                    }
                    if ((o->itemEvents & 4) && o->itemHolder) {
                        gPlayers[o->itemHolder - 1].pickUpAsked = 2;
                        gPlayers[o->itemHolder - 1].pickUpHeight = 1;
                    }
                    if ((o->itemEvents & 0x100) && o->itemHolder) {
                        gPlayers[o->itemHolder - 1].pickUpAsked = 2;
                        gPlayers[o->itemHolder - 1].pickUpHeight = 0;
                        gPlayers[o->itemHolder - 1].pickUpItem = o->pickUpItem;
                    }
                }
                break;
            case 8:
                m.kind = kind;
                m.len = 0xC;
                pri = 4;
                m.u.joint = *(CharJointMsg *)&o->unkC64;
                if (is_session_offline() == 1) {
                    switch ((m.u.joint.with & 0x8000) >> 15) {
                    case 0:
                        p = (DrawObjFull *)&gPlayers[m.u.joint.with & 0x7FFF];
                        break;
                    case 1:
                        p = Npc_FindInUseByModel(m.u.joint.with & 0x7FFF);
                        break;
                    }
                    if (p == NULL) {
                        return;
                    }
                    *(CharJointMsg *)&p->unkC64 = m.u.joint;
                    p->unkC66 = o->kind;
                }
                break;
            case 9:
                m.kind = kind;
                m.len = 8;
                pri = 4;
                m.u.push.object = o->unkCB0;
                m.u.push.x = gRoomObjects[o->unkCB0].x;
                m.u.push.y = gRoomObjects[o->unkCB0].y;
#ifdef VERSION_F2
                m.u.push.unk3 = gRoomObjects[o->unkCB0].unk1B;
#endif
                break;
            case 10:
                pri = 4;
                m.kind = kind;
                m.len = VER(0x10, 0xC);
                m.u.carry.unkCAA[0] = o->loadItem;
                m.u.carry.unkCAA[1] = o->loadWith;
                flMemcpy(m.u.carry.items, o->items, 4);
                break;
            case 11:
                m.kind = kind;
                m.len = 0x14;
                pri = 4;
                m.u.talk.entry = o->talkEntry;
                m.u.talk.listener = o->listener;
                m.u.talk.listenerPlayer = o->listenerPlayer;
#ifdef VERSION_F2
                m.u.talk.unkDC1 = (u8)o->unkDC1;
#else
                m.u.talk.unkDC1 = o->unkDC1;
#endif
                m.u.talk.picked = o->talkPicked;
                m.u.talk.cmd = o->talkCmd;
#ifdef VERSION_F2
                m.u.talk.unk5F = *(s32 *)o->unkDD4;
#endif
                m.u.talk.infected = Player_GetVirusPercent() >= 90.0f ? 1 : 0;
                o->unk_DB8 = m.u.talk.infected;
                break;
            case 12:
                pri = 4;
                m.kind = kind;
                m.len = 8;
                flMemcpy(m.u.items, o->items, 4);
                break;
            case 13:
                return;
            case 14:
                m.kind = kind;
                m.len = 0xC;
                pri = 4;
                m.u.health.status = o->status;
                m.u.health.hp = o->hp;
                break;
            case 15:
                pri = 4;
                m.kind = kind;
                m.len = 8;
                flMemcpy(m.u.items, &o->extraItems[1], 4);
                break;
            }
            switch (o->type) {
            case ACTOR_TYPE_PLAYER:
                Session_SendMessage(o->kind + 1, &m, 0, pri);
                break;
            case ACTOR_TYPE_NPC:
                Session_SendMessage(get_first_room_owner(gOptions.room) + 1, &m, 0, pri);
                break;
            }
        }
    }
}
