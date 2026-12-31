// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > scripts > scripts_14_f2.c */
/* Scripts. */

#include "common.h"
#include "script_args.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "ver.h"

void Item_TakeFromHolder(s16 a);

/* The ids of the zones that script_op_random_filtered_type_five armed (inside D_0048AC10). */
typedef struct {
    u8 unk0[0x12F6];
    u16 ids[8]; /* 0x12F6 */
} SceneArmed;

/* The arguments of the item script ops: each value sits in the low half of a four byte slot. */
typedef struct {
    s16 player; /* 0x00: the player's slot */
    u8 pad2[2];
    s16 item;   /* 0x04 */
    u8 pad6[2];
    s16 param;  /* 0x08: handed to the item slot as it is made */
    u8 padA[2];
    s16 count;  /* 0x0C */
} GiveItemArgs;
void kill_player_actor(s32 a);
extern u32 D_0048AC10[];
extern u16 gOptionsRoom[];
extern s8 D_0023BE14;
void Char_SaveStart(DrawObjFull *o);
void Char_StartReaction(DrawObjFull *o);
void reset_collision_proxy_type_five_contact_status_fields_candidate(Zone *z);
s32 is_locally_controlled_actor(DrawObjFull *o);
void create_flag_gated_periodic_effect_task_at_source_payload_xyz_candidate(Zone *z);
ItemSlot *ItemSlot_NewOwned(u16 who, u16 id, s16 count);
void func_7D7050(f32 *out, s32 room, s32 place);
s32 func_7D9630(s32 room, s32 place);
s32 query_or_execute_single_cross_room_action_candidate(DrawObjFull *o, s32 a);
void refresh_single_actor_active_room_transition_candidate(DrawObjFull *p, s32 a);
void func_7EA9E0(DrawObjFull *o, u16 a);
void func_7DA650(DrawObjFull *o, u16 a);
void func_7E9040(DrawObjFull *obj, u8 item, s16 count);

extern DrawObjFull gPlayers[];

typedef struct {
    s8 active;
    u8 unk1;
    u8 id;
    u8 unk3[0x1D];
    s32 flags;
    u8 unk24[0x1C];
} RoomExtraSlot;

extern RoomExtraSlot gRoomObjects[16];

u32 D_007251E0[8] = {
    0x00000000u, 0x00000063u, 0x00000000u, 0x00000002u, 0x000000FFu, 0x00000000u, 0x00000000u, 0x00000000u,
};

/* Script command: moves the script's counter to its next entry and loads its program position.
   File 2 only. */
s32 f2_func_0066C3E0(u32 *args) {
    gScript.entry[(u8)gScript.cur]++;
    gScript.pc[(u8)gScript.cur] = gScript.base[(u8)gScript.cur][gScript.entry[(u8)gScript.cur]];
    return 1;
}

/* Script command: takes an item from its holder.
   File 2 only. */
s32 f2_func_0066CC60(u32 *args) {
    Item_TakeFromHolder(*(s16 *)args);
    return 0;
}

/* Op 0x62 (File 2): a message (args[0..4]); a stock one when our character is in no state to (status 0x30). File 2
   renumbered the status bits, queues the message in one more case (status 0x140 with 0x30) and ends with
   kill_player_actor.
   File 2 only. */
s32 Scr_MessageF2(u32 *args) {
    EventMsg m;

    if (gPlayers[gGame.playerNo].status & 0x30) {
        if (gGame.unk28 == 0) {
            args = D_007251E0;
            gGame.unkA7 = 1;
        } else {
            return 0;
        }
    }
    gGame.unk28 = 1;
    if (gPlayers[gGame.playerNo].status & 0x140) {
        if (gPlayers[gGame.playerNo].status & 0x30) {
            m.v[0] = args[0];
            m.v[1] = args[1];
            m.v[2] = args[2];
            m.v[3] = args[3];
            m.v[4] = args[4];
            m.v[7] = 0;
            m.v[6] = 0;
            m.v[5] = 0;
            Msg_Queue(&m);
        } else {
            gGame.unkA7 = 1;
        }
    } else {
        m.v[0] = args[0];
        m.v[1] = args[1];
        m.v[2] = args[2];
        m.v[3] = args[3];
        m.v[4] = args[4];
        m.v[7] = 0;
        m.v[6] = 0;
        m.v[5] = 0;
        Msg_Queue(&m);
    }
    if (gGame.unkA7 != 0) {
        kill_player_actor(0);
    }
    D_0048BF50[0] = 0;
    return 0;
}

/* Script condition: skips the following block unless bit args[1] of room args[0]'s open word is set (clear when args[2]
   is 0); returns 2 when it skips.
   File 2 only. */
s32 func_0066FFF0(u32 *args) {
    s32 row = SCR_NEXT(args, 0);
    s32 bit = SCR_NEXT(args, 1);
    s32 v = SCR_NEXT(args, 2);
    u16 *w;

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        w = &gRoomState[row][0];
        if (!(*w & (1 << bit))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        w = &gRoomState[row][0];
        if (*w & (1 << bit)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script command: sets flag 0x10 on the active room object with the given id; returns 0.
   File 2 only. */
s32 func_00670380(u8 *args) {
    u8 id = args[0];
    s16 i;
    RoomExtraSlot *s;

    if (id < 0 || id >= 0x10) {
        return 0;
    }
    for (i = 0, s = gRoomObjects; i < 16; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags |= 0x10;
            break;
        }
    }
    return 0;
}

/* Script command: sets flag 0x20 on the active room object with the given id; returns 0.
   File 2 only. */
s32 func_006704A0(u8 *args) {
    u8 id = args[0];
    s16 i;
    RoomExtraSlot *s;

    if (id < 0 || id >= 0x10) {
        return 0;
    }
    for (i = 0, s = gRoomObjects; i < 16; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags |= 0x20;
            break;
        }
    }
    return 0;
}

/* Script command: sets flag 0x40 on the active room object with the given id; returns 0.
   File 2 only. */
s32 func_00670530(u8 *args) {
    u8 id = args[0];
    s16 i;
    RoomExtraSlot *s;

    if (id < 0 || id >= 0x10) {
        return 0;
    }
    for (i = 0, s = gRoomObjects; i < 16; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags |= 0x40;
            break;
        }
    }
    return 0;
}

/* script_op_random_filtered_type_five: room script command, random filtered type five.
   Script op: when the local player is the one in charge, arms the kind 5 zone args[0] with the position that
   args[1..4] holds for the current difficulty (File 1 picks one of four by a random column of a difficulty table).
   File 2 only. */
s32 script_op_random_filtered_type_five(u32 *args) {
    Zone *z;
    s32 id = args[0];
    s32 c[4];
    s32 *e;
    s32 i;
    u32 k;

    c[0] = args[1];
    c[1] = args[2];
    c[2] = args[3];
    c[3] = args[4];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    if (is_locally_controlled_actor(&gPlayers[gGame.playerNo]) == 0) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id != id) {
                z = z->next;
            } else {
                e = &c[gGameDifficulty[0]];
                if (*e == -1) {
                    return 0;
                }
                for (i = 0; i < D_0048AEA9[0]; i++) {
                    if (((SceneArmed *)D_0048AC10)->ids[i] == *(u16 *)e) {
                        return 0;
                    }
                }
                k = (*e & 0xFFFF0000) >> 16;
                if (k != 8 && k != gPlayers[gGame.playerNo].character) {
                    return 0;
                }
                if (z->on == 0) {
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
                    { extern u8 D_002F88D0[]; if (D_002F88D0[4] != 0) {
                        create_flag_gated_periodic_effect_task_at_source_payload_xyz_candidate(z);
                    } }
#else
                    if (*(u8 *)0x308096 != 0) {
                        create_flag_gated_periodic_effect_task_at_source_payload_xyz_candidate(z);
                    }
#endif
                }
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                z->on = 1;
                z->unk32--;
                z->unk52 = *(u16 *)e | 0x4000;
                return 0;
            }
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* script_op_warp_partner_to_room: room script command, warp partner to room.
   Script op 0x1A2: moves a player character to a room and place, restarts its state and binds the route to it (or
   refreshes its room transition).
   File 2 only. */
s32 script_op_warp_partner_to_room(s32 *args) {
    DrawObjFull *o;
    s32 room;
    s32 place;
    s32 move;

    room = args[1];
    place = args[2];
    o = &gPlayers[args[0]];
    if (o->active == 0 || o->isNpc == 0) {
        return 0;
    }
    o->room = room;
    o->waitPlace = place;
    func_7D7050(o->pos, room, place);
    func_7EA9E0(o, 0);
    func_7DA650(o, 0);
    if (o->room != gOptionsRoom[0]) {
        o->visible = 0;
        o->flags &= 0xFFFF3FFF;
        o->fadeStep = 0;
        o->fadeTime = 0;
        o->fadeColor = -1;
    }
    o->motionKind = 0;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    move = func_7D9630(room, place);
    if (move != -1) {
        o->moveWay = move;
        o->goalPlace = place;
        o->goalRoom = room;
        if (query_or_execute_single_cross_room_action_candidate(o, 1) == -1) {
            return 0;
        }
    }
    refresh_single_actor_active_room_transition_candidate(o, 1);
    return 0;
}

/* script_op_set_partner_action: room script command, set partner action.
   Script op 0x1A3: sets a player character's scripted action and heading, restarts its state and, for another room's
   character, plays the reaction when the action is 0x25.
   File 2 only. */
s32 script_op_set_partner_action(s32 *args) {
    DrawObjFull *o;
    s32 who = SCR_NEXT(args, 0);
    s32 reaction = SCR_NEXT(args, 1);
    s16 heading = *(s16 *)&SCR_NEXT(args, 2);

    o = &gPlayers[who];

    if (o->active == 0 || o->isNpc == 0) {
        return 0;
    }
    o->reactionPending = 1;
    o->reaction = reaction;
    o->unk92 = heading;
    if (o->room != gOptionsRoom[0]) {
        o->visible = 0;
        o->flags &= 0xFFFF3FFF;
        o->fadeStep = 0;
        o->fadeTime = 0;
        o->fadeColor = -1;
    }
    o->motionKind = 0;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    if (who != 0) {
        if (gOptionsRoom[0] != o->room) {
            switch (reaction) {
            case 0x25:
                Char_StartReaction(o);
                break;
            }
        }
    }
    func_7EA9E0(o, 0);
    func_7DA650(o, 0);
    return 0;
}

/* script_op_give_slot_partner_item: room script command, give slot partner item.
   Script op: gives the item args->item to the computer-controlled partner in player slot args->player.
   File 2 only. */
s32 script_op_give_slot_partner_item(GiveItemArgs *args) {
    s16 who = args->player;
    s16 id = args->item;
    s16 param = args->param;
    s16 count = args->count;
    DrawObjFull *obj;
    ItemSlot *item;

    if (id < 0) {
        return 0;
    }
    if (who < 0 || who >= D_0023BE14) {
        return 0;
    }
    obj = &gPlayers[who];
    if (obj == NULL || obj->active == 0 || obj->isNpc == 0) {
        return 0;
    }
    item = ItemSlot_NewOwned(who, id, param);
    if (item == NULL) {
        return 0;
    }
    func_7E9040(obj, item->index, count);
    return 0;
}

/* script_op_give_partner_item: room script command, give partner item.
   Script op: gives the item args[2] (count args[6]) to the computer-controlled partner whose character is args[0].
   File 2 only. */
s32 script_op_give_partner_item(s16 *args) {
    s8 who = args[0];
    s16 arg = args[4];
    s16 count = args[6];
    DrawObjFull *obj = NULL;
    ItemSlot *item;
    s32 i;
    s16 id = args[2];

    if (id < 0) {
        return 0;
    }
    if (who < 0 || who > 7) {
        return 0;
    }
    for (i = 0; i < D_0023BE14; i++) {
        if (gPlayers[i].active != 0 && who == gPlayers[i].character) {
            obj = &gPlayers[i];
            break;
        }
    }
    if (obj == NULL || obj->active == 0 || obj->isNpc == 0) {
        return 0;
    }
    item = ItemSlot_NewOwned(i, id, arg);
    if (item == NULL) {
        return 0;
    }
    func_7E9040(obj, item->index, count);
    return 0;
}
