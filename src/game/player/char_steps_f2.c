// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's steps of a character: turning its motion to the stick, starting its motions 0x2002 to 0x2051, aiming with
   the upper body, what it starts the game with, and what stands under it. */

#include "common.h"
#include "enums/scenario.h"
#include "char_steps_f2.h"

MotRef D_0071DF00[2] = {
    { { 16, 0, 245, 245 } },
    { { 0, 0, 0, 0 } },
};

MotRef D_0071E000[2] = {
    { { 16, 0, 843, 843 } },
    { { 16, 0, 602, 602 } },
};

StartingItem D_00730410[160] = {
    { 210, 7 },
    { 200, 15 },
    { 419, 1 },
    { 15, 3 },
    { 450, 1 },
    { 30, 8 },
    { 420, 1 },
    { 418, 1 },
    { 311, 1 },
    { 300, 1 },
    { 314, 1 },
    { 250, 30 },
    { 309, 1 },
    { 250, 20 },
    { 0xFFFF, 0 },
    { 309, 1 },
    { 0xFFFF, 0 },
    { 103, 40 },
    { 302, 1 },
    { 310, 1 },
    { 311, 1 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 316, 1 },
    { 311, 1 },
    { 306, 1 },
    { 103, 40 },
    { 0xFFFF, 0 },
    { 301, 1 },
    { 103, 40 },
    { 0xFFFF, 0 },
    { 305, 1 },
    { 306, 1 },
    { 103, 40 },
    { 309, 1 },
    { 308, 1 },
    { 250, 10 },
    { 0xFFFF, 0 },
    { 304, 1 },
    { 103, 40 },
    { 0xFFFF, 0 },
    { 310, 1 },
    { 0xFFFF, 0 },
    { 303, 1 },
    { 0xFFFF, 0 },
    { 316, 1 },
    { 316, 3 },
    { 301, 1 },
    { 305, 1 },
    { 308, 1 },
    { 309, 1 },
    { 305, 1 },
    { 0xFFFF, 0 },
    { 311, 1 },
    { 310, 1 },
    { 103, 40 },
    { 304, 1 },
    { 300, 1 },
    { 0xFFFF, 0 },
    { 314, 1 },
    { 311, 1 },
    { 308, 1 },
    { 310, 3 },
    { 250, 15 },
    { 0xFFFF, 0 },
    { 310, 1 },
    { 303, 1 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 103, 40 },
    { 309, 1 },
    { 306, 1 },
    { 305, 1 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 310, 3 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 103, 40 },
    { 311, 1 },
    { 103, 40 },
    { 304, 1 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 301, 1 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 316, 3 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 250, 30 },
    { 300, 1 },
    { 250, 15 },
    { 302, 1 },
    { 103, 40 },
    { 250, 20 },
    { 306, 1 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 309, 1 },
    { 250, 15 },
    { 0xFFFF, 0 },
    { 103, 40 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 310, 3 },
    { 305, 1 },
    { 103, 40 },
    { 310, 1 },
    { 250, 10 },
    { 103, 40 },
    { 306, 1 },
    { 305, 1 },
    { 303, 1 },
    { 309, 1 },
    { 302, 1 },
    { 309, 1 },
    { 0xFFFF, 0 },
    { 314, 1 },
    { 0xFFFF, 0 },
    { 311, 1 },
    { 0xFFFF, 0 },
    { 308, 1 },
    { 0xFFFF, 0 },
    { 310, 1 },
    { 0xFFFF, 0 },
    { 316, 3 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 0xFFFF, 0 },
    { 302, 1 },
    { 0, 0 },
};

/* Turns the way a motion moves a character to where the stick points: the longer of its x and z, and no less than 1.5
   times its walking scale. A stick held since the camera changed keeps the old direction until it turns 20 degrees.
   File 2 only. */
void Char_TurnRootMoveToStick(Character *o) {
    s16 heading = o->stickHeading;
    f32 x;
    f32 z;
    s16 turn;
    f32 least;

    x = flAbs(o->rootMove[0]);
    z = flAbs(o->rootMove[2]);
    o->rootMove[1] = 0.0f;
    o->rootMove[0] = 0.0f;
    o->rootMove[2] = x >= z ? x : z;
    least = 1.5f * o->walkScale;
    if (o->rootMove[2] < least) {
        o->rootMove[2] = least;
    }
    if (o->keepDirection != 0) {
        turn = (o->ctrl.rangle & 0xFFF0) - (o->cutStick & 0xFFF0);
        if ((u16)turn >= 0xE39) {
            o->keepDirection = 0;
            turn = 0;
        }
        heading += turn;
    }
    flvecRotY(o->rootMove, 6.2831855f * (f32)(s32)(u16)(heading - o->rot[1]) / 65536.0f);
}

/* Starts the motion for the commands 0x2002 to 0x2051 when it is not running yet. Returns 0 for any other command.
   File 2 only. */
s32 Char_StartMotionGroup20(DrawObjFull *o, s16 motion, f32 start, f32 blend) {
    switch (motion) {
    case 0x2050:
    case 0x2002:
    case 0x2051:
        if (((ActorF2 *)o)->unk1F2 != D_0071DEFE[0]) {
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, start, 2.0f * blend, D_0071DEF8);
        }
        return 1;
    case 0x2003:
    case 0x2005:
    case 0x2010:
    case 0x2011:
    case 0x2012:
    case 0x2013:
    case 0x2014:
    case 0x2015:
        if (((ActorF2 *)o)->unk1F2 != D_0071DF06[0]) {
            Char_StartMotionRef(o, start, blend, D_0071DF00);
        }
        return 1;
    }
    return 0;
}

/* Goes on with a character's motion and mixes its aiming layers in by how far it aims up or down (0x2000 is all the
   way). Returns whether the motion ended.
   File 2 only. */
u8 Char_AdvanceWithAimTrack(TrackedCharF2 *o, f32 speed) {
    u32 i;
    u8 ended;
    f32 w;

    dispatch_actor_category_cleanup_candidate((DrawObjFull *)o, speed);
    for (i = 1; i < o->layers; i++) {
        o->keptMove = o->rootMove;
        o->track[i].unk18 = 2;
        o->track[i].unk10 = 0;
        o->track[i].weight = w = flAbs((f32)o->pitch / 8192.0f);
        if (w > 1.0f) {
            w = 1.0f;
        }
        o->track[i].weight = 1.0f - w;
    }
    advance_and_evaluate_actor_animation_channel_in_bank_candidate((DrawObjFull *)o, 1, speed, 1);
    ended = advance_and_evaluate_actor_animation_channel_in_bank_candidate((DrawObjFull *)o, 1, speed, 0);
    blend_actor_primary_and_secondary_channel_nodes_candidate((DrawObjFull *)o, 1, o->track[1].weight, 1.0f - o->track[1].weight);
    for (i = 1; i < o->layers; i++) {
        o->track[i].unk18 = 0;
    }
    return ended;
}

/* Motion kind 0x90: cannot be hit, cries out, stands still and plays its motion to the end; then Char_KnockDownF2 goes
   on.
   File 2 only. */
void Char_StepMotionKind144(ActorF2 *o) {
    o->moveFlags |= 0x1F;
    o->unkBB8 |= 0x2000;
    ((ActorAltF2 *)o)->unkBBC |= 0x40;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_random_actor_sound_variant(o);
    case 1:
        o->act[2]++;
        o->motionKind = 0x90;
        o->unkD14 = 1;
        Char_SaveStart(o);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
    case 2:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef((DrawObjFull *)o, 0.0f, 10.0f, D_0071E000);
        o->unk544 |= 1;
        ((ActorAltF2 *)o)->tilt = 1.0f;
        ((ActorAltF2 *)o)->tiltStep = 0.0f;
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
    default:
        Char_KnockDownF2(o, 0);
        break;
    }
}

/* Gives every character the item it starts with, by who it is; in scenario 0x14 item 0xF comes empty.
   File 2 only. */
void Players_GiveStartItems(void) {
    u16 item;
    s32 i;
    u16 row;
    u16 count;
    DrawObjFull *o;
    ItemSlot *slot;

    for (i = 0, o = gPlayers; i < D_0023BE14; i++, o++) {
        if (o->active != 0) {
            if (o->npcModel == 0) {
                row = o->character & 7;
            } else if (o->npcModel < 0x99) {
                row = o->npcModel + 7;
            }
            if (Char_GetItemRoom(o)) {
                item = D_00730410[row].item;
                count = D_00730410[row].count;
                if (item != 0xFFFF && count != 0) {
                    if (gOptions.scenario == SCENARIO_TRAINING_GROUND && item == 0xF) {
                        count = 0;
                    }
                    slot = ItemSlot_New(0, 0, item);
                    if (slot == NULL) {
                        break;
                    }
                    slot->flags = 1;
                    slot->inRoom = 0;
                    slot->count = count;
                    slot->owner = i + 1;
                    Char_AddItem(o, slot->index);
                }
            }
        }
    }
}

/* Finds the thing on the room's grid that a character at pos stands on: within 10 of its top. Gives its number and
   returns whether there is one.
   File 2 only. */
s32 Grid_FindOccupantUnder(s8 *out, f32 *pos) {
    s32 found = 0;
    s32 cell[2];
    s8 id;
    u8 slot;
    f32 top;

    if (pos == NULL) {
        return 0;
    }
    if (gRoomObjectsActive == 0) {
        return 0;
    }
    if (pos[1] - gRoomGrid.y < 50.0f) {
        return 0;
    }
    if (world_position_to_grid_cell(cell, pos)) {
        id = Grid_FindOccupant(cell[0], cell[1]);
        slot = id;
        top = gRoomGrid.y + func_0068B270(slot);
        if (pos[1] < top - 10.0f || !(pos[1] <= 10.0f + top)) {
            return 0;
        }
        *out = slot;
        if (id >= 0) {
            found = 1;
        }
    }
    return found;
}

/* Has an NPC stand by (way 3) until our player's flag 0x02000000 is set or the NPC is done, then hides it.
   File 2 only. */
void Npc_StandByThenHide(ActorF2 *o) {
    NpcRecordFlags *rec = &D_003614F0[o->unkFD1];

    switch (o->unkFEE) {
    case 0:
        if (!(o->unkBB8 & 0x08000000)) {
            if (o->unkFD3 != 3) {
                o->act[0] = 0;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                o->unkFD4 = 0;
            }
            o->unkFD3 = 3;
            o->visible = 1;
        }
        o->unkFEE++;
        o->unkFE8 = 1;
        o->unk1014 = o->rot[1];
        break;
    case 1:
        if (D_47C8E8[gGame.playerNo].flags & 0x02000000) {
            rec->flags &= 0xFE;
        } else if (o->unkFE8 == 0) {
            o->unkFEE++;
            o->visible = 0;
        }
        break;
    case 2:
        rec->flags &= 0xFE;
        break;
    case 3:
        break;
    }
}

/* Runs the handler of the NPC's phase: one set while its record says 0, another while it says 1.
   File 2 only. */
void Npc_RunPhaseHandler(ActorF2 *o) {
    NpcRecordFlags *rec = &D_003614F0[o->unkFD1];

    if (rec->state == 0) {
        switch (o->unk1168) {
        case 0:
            func_007133F0(o);
            break;
        case 1:
            func_007134E0(o);
            break;
        case 2:
            func_007135B0(o);
            break;
        case 3:
            Npc_EnterIdle(o);
            break;
        }
    }
    if (rec->state == 1) {
        switch (o->unk1168) {
        case 0:
            func_007131C0(o);
            break;
        case 1:
            func_00713260(o);
            break;
        case 2:
            Npc_Hide(o);
            break;
        }
    }
}

/* Script op: calls func_007E97D0 with the op's value for one player, for all (4), or for the player of a given
   character.
   File 2 only. */
s32 Script_CallForPlayers(s32 *w) {
    s32 who = w[1];
    s32 what = w[2];
    DrawObjFull *o;
    u32 i;

    if (w[0] == 0) {
        if (who == 4) {
            for (o = gPlayers, i = 0; i < D_0023BE14; i++, o++) {
                if (o->active != 0 && ((ActorF2 *)o)->unkBB4 != 0) {
                    func_007E97D0(o, what);
                }
            }
        } else {
            o = &gPlayers[who];
            if (o->active != 0 && ((ActorF2 *)o)->unkBB4 != 0) {
                func_007E97D0(o, what);
            }
        }
    } else {
        for (o = gPlayers, i = 0; i < D_0023BE14; i++, o++) {
            if (o->active != 0 && ((ActorF2 *)o)->unkBB4 != 0 && ((ActorF2 *)o)->set == who) {
                func_007E97D0(o, what);
            }
        }
    }
    return 0;
}
