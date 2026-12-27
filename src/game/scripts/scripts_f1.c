/* FILE 1 ONLY | game > scripts > scripts_f1.c */
/* Scripts. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "script.h"
#include "job.h"

/* A label the code reads by its absolute address. */
extern u8 D_0048BF7D[];

typedef struct ResNode {
    u8 pad0[0x28];
    struct ResNode *next;
    u8 pad2C[4];
    u8 kind;
    u8 pad31[0xF];
    s32 recIdx;
    s16 mode;
    u16 a;
    u16 b;
    u16 c;
} ResNode;

typedef struct {
    u8 pad0[3];
    s8 live;
    u16 key;
    u16 id;
    u8 pad8[0x34];
} ResRecord;
extern ResNode *gZoneList;
extern ResRecord gRoomItems[];

extern DrawObjFull gPlayers[];
extern s8 D_0023BE14;
void select_actor_attached_resource_candidate(DrawObjFull *o, u8 v);

void FlagBank_Set(s32 id);
void Map_ShowLevel(s32 n);
void func_005479C0(s32 n);
void func_00547A10(s32 n);
void enable_room_grid_object_by_id_and_rebuild_collision_candidate(s32 id);
void disable_grid_object(s32 id);
void clear_indexed_upper_scene_render_mask_bit_candidate(s32 n);
void set_indexed_upper_scene_render_mask_bit_candidate(s32 n);
void invalidate_local_registry_ownership(void);

extern u8 D_0048AE10[];

/* A 12-byte record that starts with 16 flags. */
typedef struct {
    u16 bits;
    u8 pad2[10];
} BitRec;

extern BitRec D_0048AFB4[];

/* One of the room's extra object slots (gRoomObjects[32], 0x3C bytes each). */
typedef struct {
    s8 active;
    u8 unk1;
    u8 id;
    u8 unk3[0x21];
    s32 flags;
    u8 unk28[0x14];
} ExtraSlot;

extern ExtraSlot gRoomObjects[32];
extern u8 D_0048C019[];

extern u16 D_00470928[];

extern EnemySet gEnemySets[0x100];
extern Thing gEnemyPool[0x32];

void *ItemPlace_SetNoGlint(s32 place, s32 on);
extern u16 gOptionsRoom[];
void Char_SaveStart(DrawObjFull *o);
void Char_StartReaction(DrawObjFull *o);
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *o, u16 a);
void set_single_actor_action_and_clear_substates(DrawObjFull *o, u16 a);

void refresh_single_actor_active_room_transition_candidate(DrawObjFull *p, s32 a);
void copy_single_room_node_xyz(f32 *out, s32 room, s32 place);
s32 func_00829690(s32 room, s32 place);
s32 func_00829830(DrawObjFull *o, s32 a);
extern void (*D_0023B3A0[2])(Thing *t);
extern Thing *D_0023C028;
extern void (*D_00709240[])(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);
void func_006D3980(void);
void func_006D3B60(Thing *t);
extern s16 D_0023C034;
extern u8 D_0023C02C;
extern s16 D_0023B3D0[4];
extern u8 gFrameStep;
s32 func_006D4380(Thing *t);
void func_006D3F80(Thing *t);

void func_006D11C0();

void (*D_00709240[4])(Enemy *t) = {
    (void (*)(Enemy *t))func_006D11C0,
    (void (*)(Enemy *t))func_006D11C0,
    (void (*)(Enemy *t))func_006D11C0,
    NULL,
};

u8 D_007092B0[16][4] = {
    {1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0},
    {1, 0, 0, 0}, {1, 0, 0, 0}, {2, 0, 0, 0}, {2, 0, 0, 0}, {2, 3, 0, 0}, {5, 0, 0, 0}, {5, 0, 0, 0}, {5, 1, 0, 0},
};

u8 D_007092F0[2][2][16][4] = {
    {
        {
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {2, 3, 0, 0},
        },
        {
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {2, 3, 0, 0},
            {2, 3, 0, 0},
            {5, 0, 0, 1},
            {5, 1, 0, 1},
        },
    },
    {
        {
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 1, 0, 1},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
        },
        {
            {6, 0, 0, 1},
            {6, 0, 0, 1},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {6, 1, 0, 0},
            {2, 3, 0, 0},
            {2, 3, 0, 0},
            {2, 3, 0, 0},
        },
    },
};

s16 D_007094F0[8] = {
    120, 180, 240, 240, 300, 480, 0, 0,
};

/* script_op_set_matching_resource_triplet: room script command, set matching resource triplet.
   Script command: finds the live kind 0x80 node with the given key and sets its mode to 1 with three values;
   returns 0.
   File 1 only. */
s32 script_op_set_matching_resource_triplet(u16 *args) {
    ResRecord *rec;
    u16 a;
    u16 b;
    u16 c;
    ResNode *n;
    u16 key;

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    a = args[2];
    b = args[4];
    c = args[6];
    key = args[0];
    n = gZoneList;
    while (n != NULL) {
        rec = &gRoomItems[n->recIdx];
        if (n->kind == 0x80 && rec->key == key && rec->live != 0) {
            n->mode = 1;
            n->a = a;
            n->b = b;
            n->c = c;
            break;
        }
        n = n->next;
    }
    return 0;
}

/* script_op_set_matching_resource_two: room script command, set matching resource two.
   Script command: finds the live kind 0x80 node with the given key and sets its mode to 2 with three values;
   returns 0.
   File 1 only. */
s32 script_op_set_matching_resource_two(u16 *args) {
    ResRecord *rec;
    u16 a;
    u16 b;
    u16 c;
    ResNode *n;
    u16 key;

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    a = args[2];
    b = args[4];
    c = args[6];
    key = args[0];
    n = gZoneList;
    while (n != NULL) {
        rec = &gRoomItems[n->recIdx];
        if (n->kind == 0x80 && rec->key == key && rec->live != 0) {
            n->mode = 2;
            n->a = a;
            n->b = b;
            n->c = c;
            break;
        }
        n = n->next;
    }
    return 0;
}

/* script_op_flag_value_adapter: room script command, flag value adapter.
   Script command: sets a flag in the bounded byte bank.
   File 1 only. */
s32 script_op_flag_value_adapter(u32 *args) {
    FlagBank_Set(args[0]);
    return 0;
}

/* script_op_condition_byte_flag_bank: room script command, condition byte flag bank.
   Script condition: skips the following block unless a bit of the byte flag bank is set (or clear, if negated);
   returns 2 when it skips.
   File 1 only. */
s32 script_op_condition_byte_flag_bank(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if ((D_0048AE10[n >> 3] & (1 << (n & 7))) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (D_0048AE10[n >> 3] & (1 << (n & 7))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script command: shows a map level.
   File 1 only. */
s32 script_op_flag_value_adapter_5709e0(u32 *args) {
    Map_ShowLevel(args[0]);
    return 0;
}

/* Script command: stores a byte at an index in the session byte table.
   File 1 only. */
s32 script_op_store_indexed_byte_4b9d20(u32 *args) {
    gRoomVariant[args[0]] = args[1];
    return 0;
}

/* Script command: forces the player into its terminal state.
   File 1 only. */
s32 script_op_actor_control_adapter_6671d0(u32 *args) {
    force_player_terminal_state(args[0]);
    return 0;
}

/* script_op_sound_with_optional_position: room script command, sound with optional position.
   Script command: plays a sound with no position, at a character's position or at a given position; returns 0.
   File 1 only. */
s32 script_op_sound_with_optional_position(s32 *args) {
    Vec3 p;
    s32 who;
    s32 sound = args[0];

    switch (args[1]) {
    case 0:
        request_bank2_sound_remapped(NULL, sound);
        break;
    case 1:
        who = args[2];
        if (who == 4) {
            who = *(u8 *)D_0048BF7D;
        }
        request_bank2_sound_remapped(gPlayers[who].pos, sound);
        break;
    case 2:
        p.x = args[2];
        p.y = args[3];
        p.z = args[4];
        request_bank2_sound_remapped(&p.x, sound);
        break;
    }
    return 0;
}

/* Script command: calls a scene routine with one parameter.
   File 1 only. */
s32 script_op_call_scene_parameter_577ab0(u32 *args) {
    func_005479C0(args[0]);
    return 0;
}

/* Script command: calls a second scene routine with one parameter.
   File 1 only. */
s32 script_op_call_scene_parameter_577b00(u32 *args) {
    func_00547A10(args[0]);
    return 0;
}

/* script_op_condition_strided_plus4: room script command, condition strided plus 4.
   Script condition: skips the following block unless a bit of a table entry is set (or clear, if negated); returns
   2 when it skips.
   File 1 only. */
s32 script_op_condition_strided_plus4(u32 *args) {
    s32 n = args[0];
    s32 bit = args[1];
    s32 v = args[2];
    s32 bits;

    gScript.ifDepth[(u8)gScript.cur]++;
    /* match: the flags are read into a local first, for the and's operand order. */
    if (v != 0) {
        bits = D_0048AFB4[n].bits;
        if ((bits & (1 << bit)) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        bits = D_0048AFB4[n].bits;
        if (bits & (1 << bit)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script command: enables a room grid object and rebuilds the room's collision.
   File 1 only. */
s32 script_op_signed_byte_adapter_6ae310(s8 *args) {
    enable_room_grid_object_by_id_and_rebuild_collision_candidate(args[0]);
    return 0;
}

/* Script command: disables a room grid object.
   File 1 only. */
s32 script_op_signed_byte_adapter_6ae390(s8 *args) {
    disable_grid_object(args[0]);
    return 0;
}

/* script_op_clear_resource_flag10: room script command, clear resource flag 10.
   Script command: clears flag 0x10 on the active room slot with the given id.
   File 1 only. */
s32 script_op_clear_resource_flag10(u32 *args) {
    s16 i;
    ExtraSlot *s;
    s32 id = (u8)args[0];

    if (id < 0 || id >= 0x20) {
        return 0;
    }
    for (i = 0, s = gRoomObjects; i < 32; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags &= ~0x10;
            break;
        }
    }
    return 0;
}

/* script_op_set_resource_flag20: room script command, set resource flag 20.
   Script command: sets flag 0x20 on the active room slot with the given id.
   File 1 only. */
s32 script_op_set_resource_flag20(u32 *args) {
    s16 i;
    ExtraSlot *s;
    s32 id = (u8)args[0];

    if (id < 0 || id >= 0x20) {
        return 0;
    }
    for (i = 0, s = gRoomObjects; i < 32; i++, s++) {
        if (s->active != 0 && s->id == id) {
            s->flags |= 0x20;
            break;
        }
    }
    return 0;
}

/* Script command: clears one bit of the upper scene render mask.
   File 1 only. */
s32 script_op_word_adapter_5dcb60(u32 *args) {
    clear_indexed_upper_scene_render_mask_bit_candidate(args[0]);
    return 0;
}

/* Script command: sets one bit of the upper scene render mask.
   File 1 only. */
s32 script_op_word_adapter_5dcb90(u32 *args) {
    set_indexed_upper_scene_render_mask_bit_candidate(args[0]);
    return 0;
}

/* Script command: stores its first argument in a global halfword; returns 0.
   File 1 only. */
s32 script_op_store_global_halfword_49f788(u32 *args) {
    D_00470928[0] = args[0];
    return 0;
}

/* Script command: stores a byte in one actor's field at 0x54D.
   File 1 only. */
s32 script_op_store_actor_byte54d(u32 *args) {
    u8 v = args[1];

    gPlayers[args[0]].form = v;
    return 0;
}

/* script_op_set_actor_target_transform: room script command, set actor target transform.
   Script command: stores a target position and facing in an actor (4 means the selected one).
   File 1 only. */
s32 script_op_set_actor_target_transform(u32 *args) {
    s32 id;
    DrawObjFull *o;

    id = args[0];
    if (id == 4) {
        id = gGamePlayerNo[0];
    }
    o = &gPlayers[id];
    o->standPos[0] = (f32)args[1];
    o->standPos[1] = (f32)args[2];
    o->standPos[2] = (f32)args[3];
    o->standHeading = (s16)args[4];
    return 0;
}

/* script_op_set_selected_actor_flag400: room script command, set selected actor flag 400.
   Script command: sets flag 0x400 on the selected actor and closes the gameplay interface.
   File 1 only. */
s32 script_op_set_selected_actor_flag400(u32 *args) {
    gPlayers[gGamePlayerNo[0]].flags |= 0x400;
    D_0048C019[0] |= 3;
    clear_gameplay_ui_owner_gate_and_close_candidate();
    return 0;
}

/* script_op_set_bounded_actor_flag80000: room script command, set bounded actor flag 80000.
   Script command: sets flag 0x80000 on one of the four player actors (4 means the selected one).
   File 1 only. */
s32 script_op_set_bounded_actor_flag80000(u32 *args) {
    u32 n = args[0];

    if (n == 4) {
        n = gGamePlayerNo[0];
    }
    if (n < 4) {
        gPlayers[n].flags |= 0x80000;
    }
    return 0;
}

/* script_op_condition_selected_actor: room script command, condition selected actor.
   Script condition: skips the false branch when the selected actor has flag 0x80 set.
   File 1 only. */
s32 script_op_condition_selected_actor(u32 *args) {
    s32 v = args[0];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v == 0) {
        if (gPlayers[gGamePlayerNo[0]].status & 0x80) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Scr_ArmType33Enemies: room script command, arm type 33 records in two pools.
   Arms the type 0x33 enemies with this owner id in the room records and on the actors already in play.
   File 1 only. */
s32 Scr_ArmType33Enemies(u32 *args) {
    u16 id;
    u32 value;
    u16 hp;
    f32 radius;
    u32 mode;
    Thing *t;
    u16 i;
    EnemySet *r;

    value = args[1];
    hp = args[2];
    radius = args[3];
    id = args[0];
    mode = args[4];
    if (id <= 0 || hp <= 0) {
        return 0;
    }

    r = gEnemySets;
    for (i = 0; i < 256; i++, r++) {
        if (r->hiddenStep == id && r->type == 0x33 && r->params[0] == 0) {
            r->hp = hp;
            r->params[0] = radius;
            r->params[1] = mode;
            r->params[2] = value;
        }
    }
    t = gEnemyPool;
    for (i = 0; i < 50; i++, t++) {
        if (t->active != 0 && t->unkC2B == id && t->kind == 0x33 && t->params[0] == 0) {
            t->hp = (s16)hp;
            t->params[0] = radius;
            t->params[1] = mode;
            t->params[2] = value;
            ((f32 *)t->hitShape)[3] = radius; /* first hit sphere */
            t->act[0] = 1;
        }
    }
    return 0;
}

/* script_op_set_armed_type33_toggle: room script command, set armed type 33 toggle.
   Script command: switches the armed type 0x33 enemies with the given id on or off, in the room's records and in the
   things placed from them.
   File 1 only. */
s32 script_op_set_armed_type33_toggle(u8 *args) {
    u8 id;
    Thing *t;
    s32 i;
    u8 on;
    EnemySet *r;

    id = args[0];
    on = args[4] & 1;
    r = gEnemySets;
    for (i = 0; i < 256; i++, r++) {
        if (r->hiddenStep == id && r->type == 0x33 && r->params[0] != 0) {
            if (on != 0) {
                r->params[3] = 1;
            } else {
                r->params[3] = 0;
            }
        }
    }
    t = gEnemyPool;
    for (i = 0; i < 50; i++, t++) {
        if (t->active != 0 && t->unkC2B == id && t->kind == 0x33 && t->params[0] != 0) {
            if (on != 0) {
                t->params[3] = 1;
            } else {
                t->params[3] = 0;
            }
        }
    }
    return 0;
}

/* script_op_resource_signed_byte_adapter: room script command, resource signed byte adapter.
   Script command: sets or clears the glint on an item place.
   File 1 only. */
s32 script_op_resource_signed_byte_adapter(s16 *args) {
    ItemPlace_SetNoGlint(args[0], FIELD(args, s8, 4));
    return 0;
}

/* script_op_secondary_noop_192: room script command, secondary noop 192.
   Returns 0.
   File 1 only. */
s32 script_op_secondary_noop_192(void) {
    return 0;
}

/* Script command: clears the local player's ownership in the registry.
   File 1 only. */
s32 script_op_call_681c70(u32 *args) {
    invalidate_local_registry_ownership();
    return 0;
}

/* script_op_warp_partner_to_room: room script command, warp partner to room.
   Script op 0x1A2: moves a player character to a room and place, restarts its state and binds the route to it (or
   refreshes its room transition).
   File 1 only. */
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
    copy_single_room_node_xyz(o->pos, room, place);
    set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
    set_single_actor_action_and_clear_substates(o, 0);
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
    move = func_00829690(room, place);
    if (move != -1) {
        o->moveWay = move;
        o->goalPlace = place;
        o->goalRoom = room;
        if (func_00829830(o, 1) == -1) {
            return 0;
        }
    }
    refresh_single_actor_active_room_transition_candidate(o, 1);
    return 0;
}

/* script_op_set_partner_action: room script command, set partner action.
   Script op 0x1A3: sets a player character's scripted action and heading, restarts its state and, for another room's
   character, plays the reaction when the action is 0x25.
   File 1 only. */
s32 script_op_set_partner_action(s32 *args) {
    DrawObjFull *o;
    s32 who = args[0];
    s32 reaction = args[1];
    s16 heading = *(s16 *)&args[2];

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
    set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
    set_single_actor_action_and_clear_substates(o, 0);
    return 0;
}

/* Picks the actor's target and, when found, runs func_006D3B60 on it; otherwise sets the stop bit and runs the handler
   for the actor's substate.
   File 1 only. */
void func_006D1150(Thing *t) {
    if (Thing_PickTarget(t, 0xFA) != 0) {
        func_006D3B60(t);
        return;
    }
    t->parts[33] |= 1;
    D_00709240[t->act[1]](t);
}

/* Copies the target's position into the actor's route and runs the handler for its substate; without a target runs
   func_006D3980 instead.
   File 1 only. */
void func_006D20F0(Thing *t) {
    if ((D_0023C028 = t->target) == NULL) {
        func_006D3980();
        return;
    }
    *(Vec3 *)t->unkC44 = *(Vec3 *)D_0023C028->pos;
    D_0023B3A0[t->act[1]](t);
}

/* Picks a new action for the 0x6D3A80 actor from the table row the dice choose, after the actor's own set-up, and
   arms its wait.
   File 1 only. */
void func_006D3A80(Thing *t) {
    s32 i;

    if (func_006D4380(t) == 0) {
        func_006D3F80(t);
        D_0023C02C = random_number(1) & 0xF;
        for (D_0023C034 = 0; (i = D_0023C034) < 4; D_0023C034++) {
            t->act[i] = D_007092B0[D_0023C02C][i];
        }
        t->act[2] = 0xFF;
        t->timer1 = D_0023B3D0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
    }
}

#pragma push
#pragma optimization_level 4 /* match: keeps t and far in the original saved registers */
extern u8 D_007092F0[][2][16][4];
extern s16 D_007094F0[8];
s32 func_006D2B30(Thing *t);
void or_primary_animation_track_flags_82(Thing *t);
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);

/* Picks the actor's next action from D_007092F0 by whether its target is past 300 units, sets its wait timer, and
   starts motion 4 when entering action 6, step 1 without unkD65.
   File 1 only. */
void func_006D3B60(Thing *t) {
    u8 far;
    f32 start;

    if (func_006D4380(t) == 0) {
        D_0023C02C = random_number(1) & 0xF;
        far = (t->targetDist <= 300.0f) ^ 1;
        for (D_0023C034 = 0; D_0023C034 < 3; D_0023C034++) {
            t->act[D_0023C034] = D_007092F0[t->unk_4][far][D_0023C02C][D_0023C034];
        }
        t->act[2] = 0xFF;
        t->act[3] = 0;
        if (t->act[0] == 2 && t->act[1] == 3 && t->unk_D50 != 0) {
            t->act[0] = 6;
            t->act[1] = 1;
        }
        t->timer0 = D_007094F0[random_number(1) & 7];
        t->timer0 /= gFrameStep;
        if (t->timer0 == 0) {
            t->unkD6B = 1;
        } else {
            t->unkD6B = 0;
        }
        if ((t->unkD65 = D_007092F0[t->unk_4][far][D_0023C02C][3]) != 0) {
            t->unkD48 = 180 / gFrameStep;
        } else {
            t->unkD48 = 0;
            if (t->act[0] == 6 && t->act[1] == 1) {
                start = (u32)func_006D2B30(t);
                if (start) {
                    or_primary_animation_track_flags_82(t);
                    func_006D36F0(t, 4, 0, start, 10.0f);
                } else {
                    t->act[1] = 0;
                }
            }
        }
        return;
    }
}
#pragma pop
