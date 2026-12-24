// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > receive_char_update.c */
/* Online: taking over what another machine tells about a character it runs (serialize_actor_state_message_candidate, char_update_msg.h). */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "enums/actor_type.h"
#include "game.h"
#include "item.h"
#include "npc.h"
#include "object.h"
#include "options.h"
#include "actord.h"
#include "grabbed.h"
#include "receive_char_update.h"

#define TWO_PI 6.2831855f

/* An item's owner number for a character: players from 1 on, NPCs from 5 on.
   Both games. */
#define OWNER_NUMBER(o) ((o)->type == ACTOR_TYPE_PLAYER ? (o)->kind + 1 : (o)->npcModel + 5)

/* Sets a position number by number.
   Both games. */
#define SET_PLACE(pos, x, y, z) ((pos)[0] = x, (pos)[1] = y, (pos)[2] = z)

/* Copies a position as a whole.
   Both games. */
#define COPY_PLACE(pos, from) (*(Vec3 *)(pos) = *(Vec3 *)(from))

/* Puts a character somewhere at once, looking one way: endPush and move set the end of its push and its position.
   Both games. */
#define PUT_AT(o, endPush, move, yaw)                                               \
    (o)->pushTime = 0;                                                              \
    endPush;                                                                        \
    (o)->pushEndHeading = yaw;                                                      \
    move;                                                                           \
    (o)->rot[1] = yaw;                                                              \
    (o)->forward[0] = 0.0f;                                                         \
    (o)->forward[1] = 0.0f;                                                         \
    (o)->forward[2] = 1.0f;                                                         \
    flvecRotY((o)->forward, TWO_PI * (s32)(u16)(o)->rot[1] / 65536.0f)

/* Takes over a message another machine sent about character number `from` (1 to 4) or an NPC it runs, by kind: 1 its
   whole state, 2 where it is, 3 the door it goes through, 4 what it picks up, 5 the hit it took, 6 where it is moved
   to (File 2: the weapon it fires), 7 what happens to items, 8 a joint action, 9 the object it pushes, 10, 12 and 15
   what it carries, 11 what it says, 13 a notice, 14 its health. A character in our room moves there within 15 frames,
   one elsewhere at once. own says to take a message about our own character too. Nothing while our character is out
   of play.
   Both games. */
void Char_ReceiveUpdate(s32 from, CharUpdateMsg *msg, s32 own) {
    DrawObjFull *o;
    DrawObjFull *who;
    CharUpdateData *u;
    DrawObjFull *other;
    u8 kind;

    if (is_session_submode_1_or_2() == 0) {
        return;
    }
    if (own == 0 && from - 1 == gGamePlayerNo[0]) {
        return;
    }
    who = o = &gPlayers[from - 1];
    kind = msg->kind;
    u = &msg->u;
    o->itemEvents = 0;
    if (gPlayers[gGamePlayerNo[0]].status & VER(4, 0x200)) {
        return;
    }
    switch (kind) {
    case 0:
        return;
    case 1:
        if (u->state.status & VER(0x10000000, 0x80000)) {
            u->state.status &= ~VER(0x10000000, 0x80000);
            who = Npc_FindInUseByModel(u->state.npcModel);
            if (who == NULL) {
                break;
            }
        }
        if (who->type == ACTOR_TYPE_PLAYER && o->room != u->state.room) {
            announce_own_player_left_room(o->kind); /* tell the other players' machines it has left its room */
            o->room = u->state.room;
            route_session_op_two_zero_args(o->kind);
#ifndef VERSION_F2
            if (o->room == gOptions.room) {
                Effect_SpawnPlayerFollowers(o);
            }
#endif
        }
        who->status = u->state.status;
        if (u->state.flag29) {
            who->flags |= 0x20000000;
        }
#ifdef VERSION_F2
        if (who->room == gOptions.room && (who->status & 0x20000)) {
            f32 to[3];

            to[0] = u->state.x;
            to[1] = u->state.y;
            to[2] = u->state.z;
            who->status &= ~0x20000;
            who->pushTime = 15;
            Actor_StartPushTo(who, to, get_actor_d90_unsigned_halfword(who));
            who->pushEndHeading = u->state.heading;
        } else if (!(classify_actor_action_A2(who, &u->state) & 1)) {
            PUT_AT(who, SET_PLACE(who->pushEnd, u->state.x, u->state.y, u->state.z),
                   SET_PLACE(who->pos, u->state.x, u->state.y, u->state.z), u->state.heading);
        }
#else
        if (who->room == gOptions.room && (who->status & 0x8000000)) {
            who->status &= ~0x8000000;
            who->pushTime = 15;
            set_actor_d90_target_xyz(who, &u->state.x, get_actor_d90_unsigned_halfword(who));
            who->pushEndHeading = u->state.heading;
        } else if (!(classify_actor_action_A2(who, &u->state) & 1)) {
            PUT_AT(who, COPY_PLACE(who->pushEnd, &u->state.x),
                   SET_PLACE(who->pos, u->state.x, u->state.y, u->state.z), u->state.heading);
        }
#endif
        who->hp = u->state.hp;
        who->handItem = u->state.handItem;
        who->useItem = u->state.useItem;
        who->unkC80[0] = u->state.unkC80;
        who->unkCB0 = u->state.unkCB0;
        who->aimPitch = u->state.aimPitch;
#ifndef VERSION_F2
        who->aimPitchAdd = u->state.aimPitchAdd;
#endif
        who->unkCDC = u->state.unkCDC;
        who->virus = Virus_PointsForLevel(who, u->state.virusBand);
        who->loadItem = u->state.unkCAA[0];
        who->loadWith = u->state.unkCAA[1];
        if (!Char_GetHeldWeaponKind(who) && (u16)who->weaponKind != 0) {
            who->weaponKind = 0;
        }
        if (who->handItem != 0 && (u16)who->weaponKind == 0) {
            who->weaponKind = Char_GetHeldWeaponKind(who);
        }
        if (who->unkB9D[1] == 0) {
            if (!(classify_actor_action_A2(who, &u->state) & 2)) {
                who->act[0] = u->state.act[0];
                who->act[1] = u->state.act[1];
                who->act[2] = u->state.act[2];
                who->act[3] = u->state.act[3];
            }
#ifdef VERSION_F2
            if (who->act[0] == 2) {
                switch (who->act[1]) {
                case 2:
                case 3:
                case 4:
                case 0xC:
                case 0xD:
                case 0xE:
                case 0x12:
                case 0x15:
                case 0x32:
                    who->f2_unkBD3[0] = u->state.chance;
                    break;
                }
            }
#endif
            if (is_session_up() && who->act[0] == 1 && who->act[1] == 0x24 && who->act[2] == 0) {
                ItemSlot_Release(who->useItem, 0xFF);
            }
            if (who->room != gOptions.room) {
                Char_SaveStart(who); /* remember where it stands as this begins */
            }
#ifdef VERSION_F2
            else if (who->act[2] == 0) {
                Char_SaveStart(who); /* remember where it stands as this begins */
            }
#endif
            Player_PlayOffRoomSound(who, 1);
        }
        break;
    case 2: {
#ifdef VERSION_F2
        f32 to[3];
        Vec3 was;

#endif
        o->status = u->place.status;
        o->virus = Virus_PointsForLevel(o, u->place.virusBand);
        if (o->hp != 0 && (o->status & 0x100)) {
            if (o->room == gOptions.room) {
                o->visible = 1; /* drawn */
            }
            stand_again(o, 0.0f);
        }
#ifdef VERSION_F2
        was = *(Vec3 *)o->pos;
        to[0] = u->place.x;
        to[1] = u->place.y;
        to[2] = u->place.z;
        if (o->room == gOptions.room && (o->status & 0x20000)) {
            o->status &= ~0x20000;
            o->pushTime = 15;
            Actor_StartPushTo(o, to, get_actor_d90_unsigned_halfword(o));
            o->pushEndHeading = u->place.heading;
        } else {
            PUT_AT(o, COPY_PLACE(o->pushEnd, to), COPY_PLACE(o->pos, to), u->place.heading);
            if (flvecCalcDistance(to, &was.x) > 10.0f) {
                Player_PlayOffRoomSound(who, 0);
            }
        }
#else
        if (o->room == gOptions.room && (o->status & 0x8000000)) {
            o->status &= ~0x8000000;
            o->pushTime = 15;
            set_actor_d90_target_xyz(o, &u->place.x, get_actor_d90_unsigned_halfword(o));
            o->pushEndHeading = u->place.heading;
        } else {
            PUT_AT(o, COPY_PLACE(o->pushEnd, &u->place.x),
                   SET_PLACE(o->pos, u->place.x, u->place.y, u->place.z), u->place.heading);
            Player_PlayOffRoomSound(who, 0);
        }
#endif
        break;
    }
    case 3:
        *(CharDoorMsg *)&o->doorPending = u->door;
        o->fired = 0;
        break;
    case 4:
        *(CharPickUpMsg *)&o->pickUpAsked = u->pickUp;
        break;
    case 5:
        if (u->hit.status & VER(0x10000000, 0x80000)) {
            u->hit.status &= ~VER(0x10000000, 0x80000);
            who = Npc_FindInUseByModel(u->hit.npcModel);
            if (who == NULL) {
                break;
            }
        }
        who->act[0] = u->hit.act[0];
        who->act[1] = u->hit.act[1];
        who->act[2] = u->hit.act[2];
        who->act[3] = u->hit.act[3];
        who->room = u->hit.room;
        PUT_AT(who, SET_PLACE(who->pushEnd, u->hit.x, u->hit.y, u->hit.z),
               SET_PLACE(who->pos, u->hit.x, u->hit.y, u->hit.z), u->hit.heading);
        who->hp = u->hit.hp;
        who->status = u->hit.status;
        who->hitterType = u->hit.hitterType;
        who->hitterIndex = u->hit.hitterIndex;
        who->hitterOwnerType = u->hit.hitterOwnerType;
        who->hitterOwnerIndex = u->hit.hitterOwnerIndex;
        who->hitStrength = u->hit.hitStrength;
        who->hitMotion = u->hit.hitMotion;
        who->unk14C = u->hit.unk14C;
        who->hitKind = u->hit.hitKind;
#ifdef VERSION_F2
        who->hitWeapon = u->hit.hitWeapon;
#endif
        who->hitFlags = u->hit.hitFlags;
        who->hurtStep = who->act[1];
        who->virus = Virus_PointsForLevel(who, u->hit.virusBand);
        *(Vec3 *)who->hitDir = u->hit.hitDir;
        who->partner = u->hit.partner;
#ifdef VERSION_F2
        if (who->act[0] != 4 || who->act[1] != 9) {
            memset(&who->grabHeld, 0, 0x18);
        }
#else
        memset(&who->grabHeld, 0, 0x18);
#endif
        if (who->room != gOptions.room) {
            Char_SaveStart(who); /* remember where it stands as this begins */
        }
        break;
    case 6:
#ifdef VERSION_F2
        gRoomItems[u->move.handItem].flags |= 1;
        ItemSlot_UseUpShots(u->move.handItem, o, u->move.unkFB0);
#else
        o->moveStart[0] = u->move.x;
        o->moveStart[1] = u->move.y;
        o->moveStart[2] = u->move.z;
        o->moveHeading = u->move.heading;
#endif
        break;
    case 7:
        o->itemEvents = u->item.events;
        o->itemA = u->item.itemA;
        o->itemB = u->item.itemB;
        o->itemHolder = u->item.holder;
        o->unkDA5 = u->item.unkDA5;
        o->useItem = u->item.useItem;
        if (o->itemEvents) {
            if (o->itemEvents & 0x40) {
                if (o->handItem != o->useItem) {
                    gRoomItems[o->handItem].flags |= 1;
                    ItemSlot_PutAway(o->handItem);
                    o->handItem = o->useItem;
                    gRoomItems[o->handItem].flags |= 1;
                    gRoomItems[o->handItem].owner = OWNER_NUMBER(o);
                    ItemSlot_ShowInHand(o->handItem);
                    o->weaponKind = Char_GetHeldWeaponKind(o);
                } else {
                    gRoomItems[o->handItem].flags |= 1;
                    ItemSlot_PutAway(o->handItem);
                    o->handItem = 0;
                    o->weaponKind = 0;
                }
            }
            if (o->itemEvents & 1) {
                Item_PickUpFromRoom(o, 1, o->itemB, o->itemA);
                if (o->itemB) {
                    gPlayers[o->itemB - 1].pickUpAsked = 2;
                    gPlayers[o->itemB - 1].pickUpHeight = 0;
                    gPlayers[o->itemB - 1].pickUpItem = o->pickUpItem;
                }
            }
            if (o->itemEvents & 2) {
                Item_SwapRoomItemAndLog(o, 1, o->itemA, o->itemB);
            }
            if (o->itemEvents & 4) {
                swap_owned_resource_contents_with_peer_claims_and_authority_reporting_candidate(o, 1, o->itemHolder,
                                                                                                o->itemA, o->itemB);
                if (o->itemHolder) {
                    gPlayers[o->itemHolder - 1].pickUpAsked = 2;
                    gPlayers[o->itemHolder - 1].pickUpHeight = 1;
#ifdef VERSION_F2
                    if (is_locally_controlled_actor(&gPlayers[o->itemHolder - 1]) == 1 &&
                        ItemSlot_TestFlags(o->itemA, 0x10)) {
                        s8 flag = get_resource_template_signed_byte(o->itemA);

                        if (flag != -1) {
                            FlagBank_Set(flag);
                        }
                    }
#endif
                }
            }
            if (o->itemEvents & 0x10) {
                gRoomItems[o->useItem].flags |= 1;
                switch (Item_UseOnCharacter(o->useItem, &gPlayers[o->itemA])) {
                case 2:
                    Char_TakeOutItem(o, o->useItem);
                    Char_TidyItems(o);
                    o->useItem = 0;
                    if (o->useItem == o->handItem) {
                        o->handItem = 0;
                    }
                    o->weaponKind = Char_GetHeldWeaponKind(o);
                    break;
                case 3:
                    o->weaponKind = Char_GetHeldWeaponKind(o);
                    break;
                }
            }
            if (o->itemEvents & 0x20) {
                gRoomItems[o->useItem].flags |= 1;
                switch (Item_UseOne(o->useItem, &gPlayers[o->itemA])) {
                case 2:
                    Char_TakeOutItem(o, o->useItem);
                    Char_TidyItems(o);
                    if (o->useItem == o->handItem) {
                        o->handItem = 0;
                    }
                    o->weaponKind = Char_GetHeldWeaponKind(o);
                    o->useItem = 0;
                    break;
                case 3:
#ifdef VERSION_F2
                    if (gRoomItemId[o->handItem][0] == 450) {
                        ItemSlot_PutAway(o->handItem);
                        o->handItem = 0;
                        o->weaponKind = Char_GetHeldWeaponKind(o);
                        Char_TidyItems(o);
                    } else {
                        o->weaponKind = Char_GetHeldWeaponKind(o);
                    }
#else
                    o->weaponKind = Char_GetHeldWeaponKind(o);
#endif
                    break;
                }
            }
            if (o->itemEvents & 0x80) {
                switch (Item_GetCombineKind(o->itemA, o->itemB)) {
#ifdef VERSION_F2
                case 7:
                case 8:
                case 0x16:
                case 0x17:
                case 0x18:
                case 0x19:
#else
                case 0x16:
                case 0x17:
#endif
                    break;
                default:
                    if (o->itemA == o->handItem || o->itemB == o->handItem) {
                        ItemSlot_PutAway(o->handItem);
                        o->handItem = 0;
                        o->weaponKind = 0;
                    }
                    break;
                }
                switch (Item_Combine(o->itemA, o->itemB)) {
                case 2:
                    Char_TakeOutItem(o, o->itemA);
                    break;
                case 3:
                    Char_TakeOutItem(o, o->itemB);
                    break;
                }
                Char_TidyItems(o);
#ifdef VERSION_F2
                o->weaponKind = Char_GetHeldWeaponKind(o);
#endif
            }
            if (o->itemEvents & 0x100) {
                if (o->itemHolder) {
                    gPlayers[o->itemHolder - 1].pickUpAsked = 2;
                    gPlayers[o->itemHolder - 1].pickUpHeight = 0;
                    gPlayers[o->itemHolder - 1].pickUpItem = o->pickUpItem;
                }
                Item_CombineRoomAndHeld(o, 1, o->itemHolder, o->itemA, o->itemB);
            }
            if (o->itemEvents & 0x200) {
                Char_ThrowHeldItem(o, 1);
            }
            if (o->itemEvents & 0x400) {
                consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate(o, 1);
            }
            if (o->itemEvents & 0x800) {
                Item_RemoveFromRoomForActor(o, 1, o->itemA);
            }
            if (o->itemEvents & 0x1000) {
                Char_UseItem(o, 1, o->itemA, o->itemB, o->itemHolder);
            }
            if (o->itemEvents & 0x2000) {
                Char_DropHeldItems(o, 1);
            }
            if (o->itemEvents & 0x4000) {
                remove_bank_item(o, 1, (s8)o->itemB, o->itemA);
            }
            if (o->itemEvents & 0x8000) {
                remap_item_content(o, 1, o->itemA);
            }
            o->itemEvents = 0;
        }
        break;
    case 8:
        *(CharJointMsg *)&o->unkC64 = u->joint;
        switch ((u->joint.with & 0x8000) >> 15) {
        case 0:
            other = &gPlayers[u->joint.with & 0x7FFF];
            break;
        case 1:
            other = Npc_FindInUseByModel(u->joint.with & 0x7FFF);
            break;
        }
        if (other == NULL) {
            return;
        }
        *(CharJointMsg *)&other->unkC64 = u->joint;
        other->unkC66 = o->kind;
        break;
    case 9: {
#ifdef VERSION_F2
        s32 i;

#endif
        o->unkCB0 = u->push.object;
#ifdef VERSION_F2
        if (o->room != gOptions.room) {
            gRoomObjects[o->unkCB0].x = u->push.x;
            gRoomObjects[o->unkCB0].y = u->push.y;
        } else {
            gRoomObjects[o->unkCB0].unk1B = u->push.unk3;
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: the empty name
               is five bytes or more, as the place of the data after it shows */
            printf("%08x : Res09 : nboStartMove    PLID %02d %s\n", gGame.playFrames, o->kind,
                   o->status & 0x20000000 ? "BOX MASTER" : " \0\0\0");
            Grid_MarkFlag80(o->unkCB0);
        }
        for (i = 0; i < gCharacterCount; i++) {
            if (i == o->kind) {
                o->status |= 0x20000000;
            } else if ((1 << i) & gRoomObjects[o->unkCB0].unk1B) {
                gPlayers[i].status &= ~0x20000000;
            }
        }
#else
        gRoomObjects[o->unkCB0].x = u->push.x;
        gRoomObjects[o->unkCB0].y = u->push.y;
#endif
        break;
    }
    case 10:
        o->loadItem = u->carry.unkCAA[0];
        o->loadWith = u->carry.unkCAA[1];
        flMemcpy(o->items, u->carry.items, 4);
        break;
    case 11:
        remember_far_player_position(from - 1);
        if ((o->talkCmd = u->talk.cmd) != 0 || o->room == gOptions.room) {
            o->talkEntry = u->talk.entry;
            o->listener = u->talk.listener;
            o->listenerPlayer = u->talk.listenerPlayer;
            o->unkDC1 = u->talk.unkDC1;
            o->talkPicked = u->talk.picked;
            o->unk_DB8 = u->talk.infected;
#ifdef VERSION_F2
            *(s32 *)o->unkDD4 = u->talk.unk5F;
#endif
        }
        break;
    case 12:
        flMemcpy(o->items, u->items, 4);
        break;
    case 13:
        Item_ShowNoticeFromMessage(from, (u8 *)msg);
        return;
    case 14:
        o->status = u->health.status;
        o->hp = u->health.hp;
        break;
    case 15:
        flMemcpy(&o->extraItems[1], u->items, 4);
        break;
    }
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(Rot4 *)o->prevRot = *(Rot4 *)o->rot;
    /* The animation must not move it this frame. */
    o->rootMove[0] = 0.0f;
    o->rootMove[1] = 0.0f;
    o->rootMove[2] = 0.0f;
    if (o->handItem) {
        if (gRoomItems[o->handItem].obj == NULL || gRoomItems[o->handItem].owner != OWNER_NUMBER(o)) {
            gRoomItems[o->handItem].owner = OWNER_NUMBER(o);
            gRoomItems[o->handItem].flags |= 1;
            gRoomItems[o->handItem].owner = OWNER_NUMBER(o);
            ItemSlot_ShowInHand(o->handItem);
        }
        o->weaponKind = Char_GetHeldWeaponKind(o);
    }
}
