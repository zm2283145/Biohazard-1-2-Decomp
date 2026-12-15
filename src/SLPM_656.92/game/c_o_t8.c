#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

extern s8 D_007530B0[][16];
extern u8 D_47C804[];
extern u8 D_47C805[];
extern u16 D_47C806[];
extern u32 D_47C8EC[];
void clear_gameplay_ui_owner_gate_and_close_candidate(void);
void MotEvent_Sound(s32 id, Thing *t, s32 a, s32 b);
s32 ItemSlot_ChangeItem(u8 slot, s32 id);
extern u8 D_00395720[][0x40];

/* Hides the actor and clears its counters on its first frame. */
void func_005D8BC0(Thing *t) {
    t->visible = 0;
    t->unkBA5 = 1;
    t->unk54A |= 0x17;
    FIELD(t, u32, 0xCB0) |= 0x301;
    t->unkC82 = 1;
    FIELD(t, u8, 0xBC4) = 0;
    if (t->act[2] == 0) {
        t->act[2]++;
        t->unk520 = -1;
        FIELD(t, u32, 0x4EC) = 0;
        FIELD(t, u32, 0x4E8) = 0;
        FIELD(t, u32, 0x4E4) = 0;
    }
}

/* Returns the index of the pair of values in a six-entry table, or -1 when it is not there. */
s8 func_005DA960(u8 a, u8 b) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (a == D_007530B0[i][0] && b == D_007530B0[i][1]) {
            return i;
        }
    }
    return -1;
}

/* Script command: sets a flag and a value in the local player's record and clears its halfword; returns 0. */
s32 func_00671710(s32 *p) {
    s32 v = p[0];
    u8 me = (*(u8 *)0x4912BD);

    D_47C804[me * 0x1100] = 1;
    D_47C805[me * 0x1100] = v;
    *(u16 *)((u8 *)D_47C806 + me * 0x1100) = 0xFFFF;
    return 0;
}

/* Script command: sets flag 0x400 on the selected actor and closes the gameplay interface. */
s32 func_00671D00(void) {
    *(u32 *)((u8 *)D_47C8EC + (*(u8 *)0x4912BD) * 0x1100) |= 0x400;
    (*(u8 *)0x491359) |= 3;
    clear_gameplay_ui_owner_gate_and_close_candidate();
    return 0;
}

/* For motion 2 (and its pair), plays a sound. */
void func_00577AE0(Thing *t) {
    switch (FIELD(t, u16, 0x212)) {
    case 1:
    case 0x33:
        break;
    case 2:
    case 0x34:
        MotEvent_Sound(0x3C, t, 2, 3);
        break;
    }
}

/* Changes an item slot into the given item (setting its count to 5 for item 0x72); returns 1 when the item is
   valid. */
s32 func_005877E0(ItemSlot *it, ItemSlot *unused, s32 id) {
    s16 v = id;
    s32 r = 0;

    if (v >= 0) {
        ItemSlot_ChangeItem(it->index, id);
        if (v == 0x72) {
            it->unk24 = 5;
        }
        r = 1;
    }
    return r;
}

/* Clears a bit in a room object's flag byte and clears its counter when the byte becomes zero. */
void func_0068B880(u8 idx, u8 bit) {
    u8 *e = D_00395720[idx & 0x1F];

    if ((s8)e[0] != 0) {
        e[0x28] &= (u8)~(1 << bit);
        if (e[0x28] == 0) {
            e[0x1C] = 0;
        }
    }
}
