/* FILE 2 ONLY | game > partner ai > talking_f2.c */
/* SINGLE.BIN, File 2's computer-controlled partner: the ad-libs it calls. A partner never speaks itself: it leaves an
   ad-lib number and a delay in its character, and the talk code (Talk_Update in game/talk/speech) says it. File 2
   queues up to two ad-libs, where File 1 queues one (see talking_f1.c). Where to start: Partner_RollObeyAdLib answers
   the player's ad-lib, and Partner_QueueAdLibEntry (called by Partner_QueueAdLib, which is not finished yet) leaves
   the partner's own ad-lib. The danger flags they read are set in danger_f2.c, and the capsule shooter and item
   functions of the partner are in partner_items_f2.c. */
#include "partner_ai_file2.h"
#include "partner_ai_talking.h"

/* Rolls whether the partner does as the player's ad-lib of this kind asks (0 to 2, or OBEY_ONCE_PER_ROOM to try once in
   each room). The chance (in 100) is by the player's character, the kind and the partner's own danger level (0 to 2),
   raised by 30% when the lead player is in danger and lowered by 30% when the partner is. The once-a-room kind fails at
   once when the partner has already failed in this room, ignores danger, and marks the room when it fails.
   File 2 only. */
/* match: the results go through `hit`, and the zero-chance branch assigns it, as below; with direct returns the
   compiler builds different branches. The chance is read by summing the offsets in this order (the table is 8 by 4 by
   3). */
s32 Partner_RollObeyAdLib(DrawObjFull *o, DrawObjFull *other, s32 kind) {
    f32 chance = ((s8 *)gObeyPercent)[other->character * 12 + kind * 3 + o->inDanger];
    s32 percent;
    s32 hit;
    u16 roll;

    if (kind == OBEY_ONCE_PER_ROOM) {
        hit = 0;
        if (o->room == o->unk107C) {
            hit = 1;
        }
        if (hit) {
            return 0;
        }
    } else {
        if (o->f2_unk1094[0] != 0) {
            chance *= D_0024925C;
        }
        if (o->f2_unk1094[1] != 0) {
            chance *= D_00249238;
        }
    }
    percent = (s32)chance;
    hit = 0;
    if (percent >= 100) {
        hit = 1;
    } else if (chance <= 0.0f) {
        hit = 0;
    } else if ((roll = random_number(1)) != 0 && roll % 100 <= percent) {
        hit = 1;
    }
    if (hit) {
        return 1;
    }
    if (kind == OBEY_ONCE_PER_ROOM) {
        o->unk107C = o->room;
    }
    return 0;
}

/* Queues the partner's ad-lib for a situation: the number is the table's row, and SITUATION_CALL_FLAG set means ad-lib
   9 in place of the table's. It calls any only by the chance (in 100) for its character and danger level. The table
   gives up to three ad-libs per level: the first is the default, and a roll of 30% moves to the next, and again to
   the one after. The ad-lib then waits the entry's delay. With the entry's lead-in (see AdLibEntry) the partner calls
   ad-lib 7 first and the chosen one 62 frames later (31 at 30 frames a second).
   @bug: when the third roll succeeds and the list has no third ad-lib, the first ad-lib is called again instead of
   keeping the second.
   File 2 only. */
/* match: the chance is read by summing the offsets in this order, and the first ad-lib is read inside the condition. */
void Partner_QueueAdLibEntry(DrawObjFull *obj, s32 id) {
    /* The character's own members for these bytes (unk1099, unk109A, unk109C) are wider than what File 2 stores here
       (one byte at 0x10BE, two-byte numbers at 0x10C0 and 0x10C2), so the overlay RemarkOrder is used until the
       character's layout is settled. In it 0x10BD is the ad-lib to call first, 0x10BE the one after it (0 for none),
       0x10C0 the frames before the first and 0x10C2 the frames between them. */
    RemarkOrder *o = (RemarkOrder *)obj;
    s32 leadIn;
    AdLibEntry *entry = &gAdLibEntries[id & SITUATION_MASK];
    u8 adLib = 0;
    s32 next;

    if (random_number(1) % 100 < *(entry->percent[0] + obj->character + obj->inDanger * 8)) {
        switch (entry->leadIn) {
        default:
            leadIn = 0;
            break;
        case 1:
            leadIn = random_number(1) & 1;
            break;
        case 2:
            leadIn = 1;
            break;
        }
        if (id & SITUATION_CALL_FLAG) {
            adLib = 9;
        } else if ((next = entry->adLib[obj->inDanger][0]) != 0) {
            adLib = next;
            if (random_number(1) % 100 >= ADLIB_SWAP_ROLL) {
                if ((next = entry->adLib[obj->inDanger][1]) != 0) {
                    adLib = next;
                    if (random_number(1) % 100 >= ADLIB_SWAP_ROLL) {
                        next = entry->adLib[obj->inDanger][2];
                        if (next == 0) {
                            adLib = entry->adLib[obj->inDanger][0];
                        } else {
                            adLib = next;
                        }
                    }
                }
            }
        }
        if (adLib != 0) {
            if (leadIn != 0) {
                o->unk10BD = 7;
                o->unk10C0 = entry->delay;
                o->unk10BE = adLib;
                o->unk10C2 = gOptions.halfRate != 0 ? 31 : 62;
            } else {
                o->unk10BD = adLib;
                o->unk10C0 = entry->delay;
                o->unk10BE = 0;
                o->unk10C2 = 0;
            }
        }
    }
}





s8 gObeyPercent[8][4][3] = {
    20, 90, 100, 100, 100, 100, 10, 70, 80, 5, 70, 80, 10, 45, 70, 100,
    100, 100, 5, 90, 95, 5, 80, 85, 5, 25, 90, 100, 100, 100, 5, 40,
    90, 10, 70, 95, 5, 50, 70, 100, 100, 100, 5, 80, 95, 5, 80, 90,
    5, 40, 70, 100, 100, 100, 10, 40, 90, 5, 75, 80, 20, 70, 90, 100,
    100, 100, 5, 45, 75, 5, 75, 80, 5, 80, 100, 100, 100, 100, 10, 90,
    100, 50, 90, 100, 10, 80, 95, 100, 100, 100, 5, 70, 80, 5, 80, 90,
};

AdLibEntry gAdLibEntries[20] = {
    { 1, 15, { { 4, 11, 1 }, { 11, 1, 0 }, { 11, 2, 1 } },
      { { 70, 60, 95, 70, 20, 95, 75, 80 }, { 60, 80, 90, 60, 45, 90, 60, 70 }, { 90, 90, 95, 90, 75, 90, 80, 86 } } },
    { 1, 15, { { 4, 1, 11 }, { 11, 1, 0 }, { 11, 2, 0 } },
      { { 70, 60, 95, 70, 20, 95, 75, 80 }, { 60, 80, 90, 60, 45, 90, 60, 70 }, { 90, 90, 95, 90, 75, 90, 80, 86 } } },
    { 1, 20, { { 11, 0, 0 }, { 11, 0, 0 }, { 6, 2, 11 } },
      { { 70, 80, 70, 70, 20, 60, 50, 50 }, { 100, 95, 80, 95, 60, 90, 100, 80 }, { 100, 100, 90, 95, 90, 100, 90,
          100 } } },
    { 0, 40, { { 6, 0, 0 }, { 11, 0, 0 }, { 6, 11, 3 } },
      { { 30, 30, 60, 40, 20, 10, 10, 30 }, { 40, 50, 70, 40, 20, 30, 30, 40 }, { 50, 50, 80, 40, 50, 40, 40, 40 } } },
    { 2, 20, { { 4, 1, 11 }, { 11, 1, 0 }, { 11, 2, 0 } },
      { { 60, 50, 90, 70, 30, 90, 60, 50 }, { 50, 40, 90, 70, 20, 80, 30, 60 }, { 80, 80, 80, 80, 50, 70, 70, 80 } } },
    { 0, 15, { { 10, 0, 0 }, { 10, 0, 0 }, { 6, 5, 10 } },
      { { 90, 80, 80, 70, 30, 90, 70, 70 }, { 90, 80, 80, 85, 70, 80, 90, 80 }, { 95, 95, 100, 95, 95, 95, 95, 95 } } },
    { 0, 15, { { 10, 0, 0 }, { 10, 0, 0 }, { 6, 5, 10 } },
      { { 90, 80, 80, 70, 30, 90, 70, 70 }, { 90, 80, 80, 85, 70, 80, 90, 80 }, { 95, 95, 100, 95, 95, 95, 95, 95 } } },
    { 0, 15, { { 5, 10, 0 }, { 10, 0, 0 }, { 6, 10, 0 } },
      { { 95, 90, 40, 80, 50, 60, 50, 70 }, { 95, 80, 80, 80, 80, 80, 80, 90 }, { 95, 95, 100, 95, 95, 95, 95, 95 } } },
    { 0, 15, { { 10, 0, 0 }, { 10, 0, 0 }, { 10, 0, 0 } },
      { { 60, 50, 90, 50, 30, 95, 40, 60 }, { 90, 90, 90, 90, 80, 90, 80, 80 }, { 100, 100, 100, 100, 100, 100,
          100, 100 } } },
    { 0, 32, { { 11, 0, 0 }, { 11, 0, 0 }, { 11, 0, 0 } },
      { { 15, 10, 30, 10, 5, 25, 10, 20 }, { 25, 20, 40, 25, 5, 35, 10, 20 }, { 25, 20, 45, 25, 5, 35, 15, 25 } } },
    { 0, 15, { { 11, 0, 0 }, { 11, 0, 0 }, { 11, 0, 0 } },
      { { 45, 40, 60, 40, 25, 40, 20, 50 }, { 70, 60, 90, 60, 55, 75, 60, 60 }, { 95, 95, 100, 95, 95, 95, 95, 95 } } },
    { 2, 25, { { 3, 0, 0 }, { 3, 0, 0 }, { 3, 0, 0 } },
      { { 70, 75, 70, 85, 70, 70, 70, 90 }, { 100, 100, 100, 100, 100, 100, 100, 100 }, { 100, 100, 100, 100, 100,
          100, 100, 100 } } },
    { 0, 10, { { 11, 0, 0 }, { 11, 0, 0 }, { 11, 0, 0 } },
      { { 70, 70, 70, 70, 70, 70, 70, 70 }, { 90, 90, 90, 90, 90, 90, 90, 90 }, { 100, 100, 100, 100, 100, 100,
          100, 100 } } },
    { 2, 25, { { 11, 0, 0 }, { 11, 0, 0 }, { 11, 0, 0 } },
      { { 60, 50, 70, 70, 20, 70, 50, 70 }, { 90, 85, 90, 85, 40, 75, 80, 100 }, { 95, 95, 100, 95, 95, 95, 95,
          100 } } },
    { 2, 25, { { 11, 4, 0 }, { 11, 4, 0 }, { 11, 4, 0 } },
      { { 100, 100, 100, 100, 100, 100, 100, 100 }, { 100, 100, 100, 100, 100, 100, 100, 100 }, { 100, 100, 100,
          100, 100, 100, 100, 100 } } },
    { 1, 15, { { 10, 0, 0 }, { 10, 0, 0 }, { 6, 10, 0 } },
      { { 60, 50, 90, 70, 80, 90, 60, 50 }, { 90, 90, 90, 80, 70, 90, 80, 90 }, { 100, 100, 100, 100, 100, 100,
          100, 100 } } },
    { 0, 15, { { 11, 0, 0 }, { 11, 0, 0 }, { 11, 0, 0 } },
      { { 70, 60, 70, 60, 10, 50, 50, 60 }, { 90, 80, 90, 60, 40, 70, 60, 80 }, { 90, 90, 95, 80, 60, 80, 75, 85 } } },
    { 0, 22, { { 11, 0, 0 }, { 11, 0, 0 }, { 11, 0, 0 } },
      { { 60, 50, 50, 40, 10, 70, 20, 25 }, { 90, 80, 80, 50, 60, 40, 20, 50 }, { 100, 90, 90, 70, 90, 80, 40, 70 } } },
    { 0, 15, { { 9, 0, 0 }, { 9, 0, 0 }, { 9, 0, 0 } },
      { { 70, 50, 30, 50, 10, 30, 30, 70 }, { 70, 60, 75, 60, 30, 50, 35, 80 }, { 90, 70, 80, 70, 65, 60, 60, 90 } } },
    { 1, 15, { { 3, 0, 0 }, { 3, 0, 0 }, { 3, 6, 0 } },
      { { 70, 60, 70, 60, 10, 30, 50, 70 }, { 80, 90, 90, 90, 40, 60, 60, 80 }, { 100, 100, 100, 100, 95, 100,
          100, 100 } } },
};

/* Queues the ad-lib for a situation. Situations 5 to 8 answer the player's ad-libs: the partner calls ad-lib 9 when
   its strongest goal weight is the situation's own goal, ad-lib 0xB when it is goal 3, and the table's otherwise.
   A number with SITUATION_CALL_FLAG set (0x81 to 0x8B) queues that ad-lib itself, 10 frames ahead.
   File 2 only. */
void Partner_QueueAdLib(DrawObjFull *obj, u32 what) {
    RemarkOrder *o = (RemarkOrder *)obj;

    switch (what) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        Partner_QueueAdLibEntry(obj, what);
        break;
    case 5:
    case 6:
    case 7:
    case 8: {
        s32 i;
        u8 strongest;
        u8 most;
        u8 goal;

        switch (what) {
        case 5:
        default:
            goal = 2;
            break;
        case 6:
            goal = 0;
            break;
        case 7:
            goal = 0;
            break;
        case 8:
            goal = 4;
            break;
        }
        strongest = 0;
        most = 0;
        for (i = 0; i < GOAL_COUNT; i++) {
            if (most < obj->weights[i]) {
                most = obj->weights[i];
                strongest = i;
            }
        }
        if (strongest == goal) {
            Partner_QueueAdLibEntry(obj, what | SITUATION_CALL_FLAG);
        } else if (strongest == 3) {
            o->unk10BD = 0xB;
            o->unk10C0 = (u8)gAdLibEntries[what].delay;
        } else {
            Partner_QueueAdLibEntry(obj, what);
        }
        break;
    }
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87:
    case 0x88:
    case 0x89:
    case 0x8A:
    case 0x8B:
        o->unk10BD = what & SITUATION_MASK;
        o->unk10C0 = 10;
        break;
    }
}
