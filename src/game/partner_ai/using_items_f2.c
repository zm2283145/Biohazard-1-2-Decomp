/* FILE 2 ONLY | game > partner ai > using_items_f2.c */
/* SINGLE.BIN, File 2 only, the computer-controlled partner: loading the items it carries. */
#include "partner_ai_file2.h"

extern s16 *D_00725530[];
s32 find_single_carried_item_id_by_type(DrawObjFull *o, u16 id);
void combine_inventory_pair(DrawObjFull *o, u8 item, u8 v);

typedef struct {
    u8 unk0[2];
    u8 unk2;                /* 0x2: its kind (ItemSlot_GetInfo) */
    s8 unk3;
    u16 unk4;
    u8 unk6[0x22];
    u16 unk28;
} ItemEnt;

/* Whether item entry e can be used here: not a kind with unk16 while unk28 is 0, nor entry 0x54 in
   stage 6.
   File 2 only. */
s32 can_partner_use_item_entry(void *o, ItemEnt *e) {
    if (e->unk28 == 0) {
        if (ItemSlot_GetInfo(e->unk2)->unk16 != 0) {
            return 0;
        }
    }
    if (gOptionsScenario[0] == 6) {
        if (e->unk28 == 0 && e->unk3 != 0 && e->unk4 == 0x54) {
            return 0;
        }
    }
    return 1;
}

/* For each of the four items on the partner (unkC84) other than the one in hand: loads the first of
   0x101-0x105 its kind (0x18-0x1B) allows.
   File 2 only. */
void load_partner_carried_items(DrawObjFull *o) {
    s32 i;
    u8 it;
    s16 kind;
    s32 j;
    s32 n;
    u8 r;

    for (i = 0; i < 4; i++) {
        it = o->items[i];
        if (it != 0 && it != o->handItem) {
            kind = gRoomItems[it].itemId;
            if (kind >= 0x17 && kind < 0x1C && kind != 0x17) {
                n = kind - 0x17;
                for (j = 0; j < 5; j++) {
                    r = find_single_carried_item_id_by_type(o, j + 0x101);
                    if (j < n) {
                        combine_inventory_pair(o, it, r);
                        break;
                    }
                }
            }
        }
    }
}

/* The item the partner should load: choose_partner_item_for_lead's (while talk state 2) or the one of its own
   (below 0x190) with the most get_single_inventory_priority_byte.
   File 2 only. */
u8 choose_partner_item_to_load(DrawObjFull *o) {
    u8 r = 0;
    s32 n;
    u8 it;
    u8 slots[8];
    u8 v;
    s32 i;
    s32 best = -1;
    u8 most = 0;
    s32 j;

    if (o->flags & 0x2000000) {
        return 0;
    }
    if (o->f2_unk10BA & 0x20) {
        return 0;
    }
    n = flatten_single_actor_carried_item_ids(o, slots, 8);
    for (i = 0; i < n; i++) {
        if (slots[i] == o->handItem) {
            slots[i] = 0;
        }
    }
    if (o->inDanger == 2) {
        r = choose_partner_item_for_lead(o, slots, n);
    }
    if (r == 0) {
        for (j = 0; j < n; j++) {
            it = slots[j];
            if (it != 0 && gRoomItems[it].itemId < 0x190) {
                v = get_single_inventory_priority_byte(o, it);
                if (v >= most) {
                    most = v;
                    best = j;
                }
            }
        }
        if (best >= 0) {
            r = slots[best];
        }
    }
    return r;
}

/* Of D_00725530's row, which of four columns is greatest for p's id (Char_FindItemSlot 0x19E on).
   File 2 only. */
s32 func_007EE0E0(DrawObjFull *o, u8 *p) {
    u32 i;
    s32 who;
    s16 *tbl = D_00725530[gGameDifficulty[0] & 3];
    s16 best;
    s32 n;

    if (p == NULL) {
        return 0;
    }
    n = FIELD(p, s16, 0x62);
    best = tbl[n];
    who = 0;
    for (i = 0; i < 4; i++) {
        if (best < tbl[i * 8 + n]) {
            best = tbl[i * 8 + n];
            who = i;
        }
    }
    return Char_FindItemSlot(o, who + 0x19E);
}
