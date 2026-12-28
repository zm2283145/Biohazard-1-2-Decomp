/* BOTH GAMES | game > game flow > flags and messages > door_flags.c */
/* The flag words of rooms and doors, what ends a character's interaction with a door, and how much a lock-pick wears
   a lock down (Lockpick_RollProgress).
   gRoomState[room][col] is one 16-bit word per room and column, with one bit per door or switch number (0 to 15) of
   the room. What the columns hold, as the code reads them:
     0 open (probably)                      3 in use: set at both ends of a door while someone goes through
     1 seen or used (not read here)         4 a switch is on (Switch_ShowState)
     2 locked (Door_SetLockedTold)          5 not known; a set bit stops a lock-pick from wearing the lock down
   FlagWord_Set and FlagWord_Clear change one bit; the ...Told versions also send it to the other players
   (Net_SendFlagWord).
   When a character finishes at a door, Door_EndInteraction clears the in-use bits of the door and the one it leads to
   and queues reaction 0x12 (Actor_QueueReaction), which Char_StartReaction (player.c) later runs. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "savedtarget.h"
#include "gamedecl.h"
#include "item_ids.h"

extern u8 D_004747C0[][0x60];   /* per door: its record (byte 1 is set when it is a door the player stands at) */
extern u8 D_004747CB[];         /* per switch (0x60 apart): a flag the switch animation clears */
extern u8 D_00472F10[];         /* per door model: its kind (0 or 1) */
extern u16 gOptionsRoom[];
extern u16 gRoomItemId[][30];   /* per room item: its item id first */
extern u8 gGameDifficulty[];
extern s16 *D_006E3850[];       /* per difficulty: the lock-pick limits */
u16 random_number(s32 n);
void Net_SendFlagWord(s32 row, s32 bit, s32 on, s32 col);
void *create_callback_task(void *owner, void *fn);
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void *Zone_FindDoor(u8 id);
void Overlay_EmptyStub(void);
void start_switch_anim_1d(s32 a);
void start_switch_anim_c(s32 a);

/* The task Door_SetLockedAndBindPose creates. */
typedef struct {
    u8 unk0[5];
    u8 kind;            /* 0x05: the door model's kind */
    u8 slot;            /* 0x06 */
    u8 unk7[0x28 - 7];
    s32 unk28;
    u8 unk2C[4];
    u8 pose[4];         /* 0x30 */
} DoorPoseTask;

u32 D_006E3750[16] = {
    0x0004000AU, 0x00080006U, 0x00040012U, 0x00040004U, 0x000A0008U, 0x00060004U, 0x00120004U, 0x00040004U,
    0x00080006U, 0x0004000AU, 0x00040004U, 0x00040012U, 0x00060004U, 0x000A0008U, 0x00040004U, 0x00120004U,
};

u32 D_006E3790[16] = {
    0x00030011U, 0x00030003U, 0x00040008U, 0x00060005U, 0x00110003U, 0x00030003U, 0x00080006U, 0x00050004U,
    0x00030003U, 0x00030011U, 0x00060005U, 0x00040008U, 0x00030003U, 0x00110003U, 0x00050004U, 0x00080006U,
};

u32 D_006E37D0[16] = {
    0x00020002U, 0x00040008U, 0x00100002U, 0x00060005U, 0x00020002U, 0x00080006U, 0x00020010U, 0x00050004U,
    0x00100002U, 0x00050005U, 0x00020002U, 0x00040008U, 0x00020010U, 0x00060004U, 0x00020002U, 0x00080006U,
};

u32 D_006E3810[16] = {
    0x00010004U, 0x00050006U, 0x00070000U, 0x0001000FU, 0x00000007U, 0x00040005U, 0x00060001U, 0x000F0001U,
    0x000F0006U, 0x00070004U, 0x00050001U, 0x00000001U, 0x00010005U, 0x00060007U, 0x0004000FU, 0x00010000U,
};

s16 *D_006E3850[4] = {
    (s16 *)D_006E3750,
    (s16 *)D_006E3790,
    (s16 *)D_006E37D0,
    (s16 *)D_006E3810,
};

/* Clears bit `bit` of column `col` of the room's flag words.
   Both games. */
void FlagWord_Clear(s32 row, s32 bit, s32 col) {
    gRoomState[row][(u8)col] &= ~(1 << bit);
}

/* Sets bit `bit` of column `col` of the room's flag words.
   Both games. */
void FlagWord_Set(s32 row, s32 bit, s32 col) {
    gRoomState[row][(u8)col] |= 1 << bit;
}

/* Sets (on) or clears door `bit`'s lock bit (column 2) in room `row` and tells the other players.
   Both games. */
void Door_SetLockedTold(u8 row, u8 bit, s32 on) {
    if (on != 0) {
        gRoomState[row][2] |= 1 << bit;
        Net_SendFlagWord(row, bit, 1, 2);
    } else {
        gRoomState[row][2] &= ~(1 << bit);
        Net_SendFlagWord(row, bit, 0, 2);
    }
}

/* Sets bit `bit` of column `col` and tells the other players.
   Both games. */
void FlagWord_SetTold(s32 row, s32 bit, s32 col) {
    FlagWord_Set(row, bit, col);
    Net_SendFlagWord(row, bit, 1, col);
}

/* Clears bit `bit` of column `col` and tells the other players.
   Both games. */
void FlagWord_ClearTold(s32 row, s32 bit, s32 col) {
    FlagWord_Clear(row, bit, col);
    Net_SendFlagWord(row, bit, 0, col);
}

/* Clears the in-use bit (column 3) of door `bit` in room `row` and tells the other players.
   Both games. */
void Door_ClearInUseTold(u8 row, u8 bit) {
    FlagWord_ClearTold(row, bit, 3);
}

/* For character o leaving the door it stood at (o->doorId): when it is our player, clears the in-use bit of that door
   in the current room and, when the door's zone has kind 0, of the door the zone leads to (zone members unk44 and
   unk48: the room and the door number there); also clears our player's D_00476DC5.
   Both games. */
void func_00540750(u8 *o) {
    u8 *z;

    if (o[3] == gGame.playerNo) {
        Door_ClearInUseTold(gOptions.room, o[0xAD0]);
    }
    D_00476DC5[gGame.playerNo] = 0;
    z = Zone_FindDoor(o[0xAD0]);
    if (z != NULL && z[0x30] == 0 && o[3] == gGame.playerNo) {
        Door_ClearInUseTold(z[0x44], z[0x48]);
    }
}

/* Queues reaction `code` for the actor: Char_StartReaction (player.c) runs the reaction table's function for it.
   Both games. */
void Actor_QueueReaction(DrawObjFull *o, u8 code) {
    o->reactionPending = 1;
    o->reaction = code;
}

/* Ends a character's interaction at a door when the door has a record: clears the in-use bits of the door and of the
   one it leads to (as func_00540750 does), then queues reaction 0x12.
   Both games. */
void Door_EndInteraction(DrawObjFull *o) {
    u8 *d;

    if (D_004747C0[(u8)o->doorId][1] != 0) {
        if (o->kind == gGame.playerNo) {
            Door_ClearInUseTold(gOptionsRoom[0], o->doorId);
        }
        D_00476DC5[gGame.playerNo] = 0;
        d = Zone_FindDoor(o->doorId);
        if (d != NULL) {
            if (d[0x30] == 0 && o->kind == gGame.playerNo) {
                Door_ClearInUseTold(d[0x44], d[0x48]);
            }
        }
        Actor_QueueReaction(o, 0x12);
    }
}

/* Calls Door_EndInteraction and nothing else (the original has this one-line function between two others).
   Both games. */
void Door_EndInteractionAdapter(void *o) {
    Door_EndInteraction(o);
}

/* Queues reaction 0x12 when the actor's door has a record, otherwise 0x27 when the door is not open; does nothing when
   the actor's door action is 0x2A, 0x2B or 0x2C.
   Both games. */
void Actor_QueueDoorReaction(DrawObjFull *o) {
    if (o->doorAction != 0x2B && o->doorAction != 0x2C && o->doorAction != 0x2A) {
        if (D_004747C0[(u8)o->doorId][1] != 0) {
            Actor_QueueReaction(o, 0x12);
        } else {
            u16 t = gRoomState[gOptionsRoom[0]][0];

            if ((t & (1 << (u8)o->doorId)) == 0) {
                Actor_QueueReaction(o, 0x27);
            }
        }
    }
}

#ifndef VERSION_F2
/* Plays switch `chan` of the room as its flag says (bit `chan` of column 4): animation 0x1D when it is set, 0xC when
   it is clear. Only the current room's switches play. File 1 only.
   File 1 only. */
void Switch_ShowState(u8 room, s32 chan) {
    u16 w;

    if ((u8)chan < 0x10) {
        w = gRoomState[room][4];
        if (w & (1 << (u8)chan)) {
            if (room == gOptions.room) {
                D_004747CB[(u8)chan * 0x60] = 0;
                start_switch_anim_1d(chan);
            }
        } else if (room == gOptions.room) {
            D_004747CB[(u8)chan * 0x60] = 0;
            start_switch_anim_c(chan);
        }
    }
}
#endif

/* Locks (on) or unlocks door `bit` of room `room` (its bit in column 2 of the room's flag
   words, not told to the others). In the current room it also creates a task that binds the door's model slot (the
   zone's unk4C for a zone of kind 0, unk44 for kind 2) to a pose.
   Both games. */
/* match: `slot` is an s32 that the original leaves unset for door kinds other than 0 and 2; the clear mask is
   `(u16)~(1 << bit)`. */
void Door_SetLockedAndBindPose(u8 room, u8 bit, s32 on) {
    Zone *z;
    DoorPoseTask *t;
    s32 slot;

    if (on) {
        gRoomState[room][2] |= 1 << bit;
    } else {
        gRoomState[room][2] &= (u16)~(1 << bit);
    }
    if (room == gOptions.room) {
        z = Zone_FindDoor(bit);
        if (z != NULL) {
            switch (z->kind) {
            case 0:
                slot = (u8)z->unk4C;
                break;
            case 2:
                slot = (u8)z->unk44;
                break;
            }
            if ((t = create_callback_task(NULL, Overlay_EmptyStub)) != NULL) {
                bind_model_slot_to_external_pose_and_copy_current_pose(slot, t->pose);
                t->slot = slot;
                t->unk28 = 0;
                t->kind = D_00472F10[(u8)slot];
            }
        }
    }
}

#ifndef VERSION_F2
/* Returns the sound code for a door model slot (0: 0xB, 1: 0xD), plus 8 when the model's kind (D_00472F10) is 1. The
   lock-pick action passes it to request_bank1_sound_no_owner. File 1 only.
   File 1 only. */
s32 Door_ChooseSoundCode(u8 sel, u8 slot) {
    s32 r = 0;

    switch (slot) {
    case 0:
        r = 0xB;
        break;
    case 1:
        r = 0xD;
        break;
    }
    switch (D_00472F10[sel]) {
    case 0:
        break;
    case 1:
        r += 8;
        break;
    }
    return r;
}
#endif

/* How far one use of a lock-pick wears a lock down: a random number from 0 up to the limit that table D_006E3850 gives for
   the game's difficulty (the low 2 bits), the row `base` and the kind of lock-pick the room item is (ITEM_LOCKPICK_I to
   ITEM_LOCKPICK_P); 0 for any other item. Door and zone lock code subtracts it from the lock's strength.
   Both games. */
s32 Lockpick_RollProgress(s16 base, u8 index) {
    u16 id = gRoomItemId[index][0];
    s16 *table;
    s32 range;

    if (id < ITEM_LOCKPICK_I || id > ITEM_LOCKPICK_P) {
        return 0;
    }
    table = D_006E3850[gGameDifficulty[0] & 3];
    if ((u32)(id - ITEM_LOCKPICK_I) >= 4) {
        return 0;
    }
    range = table[base + (id - ITEM_LOCKPICK_I) * 8] + 1;
    return random_number(1) % range;
}
