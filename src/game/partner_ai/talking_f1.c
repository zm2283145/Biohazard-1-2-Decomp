// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > partner ai > talking_f1.c */
/* SINGLE.BIN, File 1: the computer-controlled partner's ad-libs: when it calls out, and whether it does what the
   player's ad-lib asks. A partner never speaks itself. Partner_QueueAdLib leaves an ad-lib number and a delay in the
   partner; once the delay has run out, the talk code (Talk_Update in game/talk/speech) turns the number into the same
   ad-lib a player would call. Where to start: the partner's thinking step (choosing_a_goal.c) calls
   Partner_QueueAdLib with a situation, and Partner_RollObeyAdLib for each ad-lib the player calls.

   Situations 0 to 12: 5 to 8 answer the player's ad-libs 2, 4, 5 and 8, 9 is the call after 60 idle frames, and the
   others come from the steps in following_and_waiting.c, helping_the_player.c and picking_up_items.c (a number above 12
   queues nothing in File 1). In 5 to 8 the partner calls the table's ad-lib only when its strongest goal weight is the
   goal the table's third column names; otherwise it calls ad-lib 0xB when that goal is goal 3, and ad-lib 0xA for any
   other. The remaining situations call ad-lib 0xB instead of the table's, by the third column's chance. */
#include "partner_ai.h"
#include "partner_ai_talking.h"

/* match: built at optimization level 4 while the rest of the file is at level 3. */
#pragma push
#pragma optimization_level 4

s8 gAdLibDelay[16][3] = {
    { 10, 1, 50 },
    { 20, 1, 50 },
    { 10, 3, 50 },
    { 1, 11, 0 },
    { 1, 1, 20 },
    { 27, 9, 2 },
    { 27, 9, 0 },
    { 27, 9, 0 },
    { 27, 9, 4 },
    { 1, 11, 0 },
    { 27, 11, 0 },
    { 27, 3, 0 },
    { 5, 11, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

s8 *gAdLibChance[16] = {
    (s8 *)0x23b918, (s8 *)0x23b920, (s8 *)0x23b928, (s8 *)0x23b930, (s8 *)0x23b938, (s8 *)0x23b940, (s8 *)0x23b948,
    (s8 *)0x23b950, (s8 *)0x23b958, (s8 *)0x23b960, (s8 *)0x23b968, (s8 *)0x23b970, NULL, NULL, NULL, NULL,
};

/* Queues the ad-lib for a situation, by the chance (in 100) for the partner's character.
   File 1 only. */
void Partner_QueueAdLib(DrawObjFull *obj, u32 what) {
    s8 *chances;
    s32 i;
    u8 strongest;
    u8 most;

    switch (what) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 10:
    case 11:
        chances = gAdLibChance[what];
        if (random_number(1) % 100 > chances[obj->character]) {
            break;
        }
        obj->unk109A = gAdLibDelay[what][0];
        obj->unk1099 = gAdLibNumber[what][0];
        if (gAdLibExtra[what][0] != 0 && random_number(1) % 100 <= gAdLibExtra[what][0]) {
            obj->unk1099 = 0xB;
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        strongest = 0;
        most = 0;
        for (i = 0; i < GOAL_COUNT; i++) {
            if (most < obj->weights[i]) {
                most = obj->weights[i];
                strongest = i;
            }
        }
        if (strongest == gAdLibExtra[what][0]) {
            chances = gAdLibChance[what];
            if (random_number(1) % 100 > chances[obj->character]) {
                break;
            }
            obj->unk1099 = gAdLibNumber[what][0];
            obj->unk109A = gAdLibDelay[what][0];
        } else if (strongest == 3) {
            obj->unk1099 = 0xB;
            obj->unk109A = gAdLibDelay[what][0];
        } else {
            obj->unk1099 = 0xA;
            obj->unk109A = gAdLibDelay[what][0];
        }
        break;
    case 12:
        obj->unk109A = gAdLibDelay[what][0];
        obj->unk1099 = gAdLibNumber[what][0];
        break;
    }
}
#pragma pop

/* Rolls whether the partner does as the player's ad-lib asks, by its character's chance (in 100) or, with oncePerRoom
   set, by the once-a-room chance until a roll has failed in the room.
   File 1 only. */
/* match: the result goes through `hit` in the first branch, and the second sets `hit` in the order below; with
   direct returns the compiler builds different branches. */
s32 Partner_RollObeyAdLib(DrawObjFull *obj, DrawObjFull *player, s32 oncePerRoom) {
    f32 chance;
    s32 percent;
    s32 hit;
    u16 roll;

    if (!oncePerRoom) {
        /* The chance rises by 30% when the player is in danger and falls by 30% when the partner is. */
        chance = gObeyPercent[obj->character];
        if (player->inDanger) {
            chance *= D_00239E34;
        }
        if (obj->inDanger) {
            chance *= D_00239D80;
        }
        percent = chance;
        if (percent >= 100) {
            return 1;
        }
        if (chance <= 0.0f) {
            return 0;
        }
        roll = random_number(1);
        if (roll == 0) {
            return 0;
        }
        hit = !(roll % 100 > percent);
        return hit;
    }
    /* Once a room: no roll while the partner sees enemies or has already failed in this room. */
    hit = 0;
    if (obj->room == obj->unk107C) {
        hit = 1;
    } else if (obj->enemiesSeen) {
        hit = 1;
    }
    if (hit) {
        return 0;
    }
    chance = gObeyOncePerRoomPercent[obj->character];
    percent = chance;
    hit = 0;
    if (percent >= 100) {
        hit = 1;
    } else if (chance <= 0.0f) {
        hit = 0;
    } else {
        roll = random_number(1);
        if (roll != 0 && roll % 100 <= percent) {
            hit = 1;
        }
    }
    if (hit) {
        return 1;
    }
    obj->unk107C = obj->room;
    return 0;
}
