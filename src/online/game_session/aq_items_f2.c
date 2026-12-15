/* FILE 2 ONLY | online > game session > aq_items_f2.c */
/* NETAQ.BIN (File 2 only): the item rows and the shop slots that File 2's AQ session keeps per item code. A code's
   low 12 bits name a coded item; when they are zero the slot is found by player instead. */
#include "common.h"

void *memcpy(void *, const void *, int);

/* lbShop's entry as File 2's item code reads it. */
typedef struct {
    s8 used;      /* 0x0 */
    s8 id;        /* 0x1 */
    s8 unk2;      /* 0x2 */
    s8 unk3;      /* 0x3 */
    s8 coded;     /* 0x4 */
    s8 code;      /* 0x5 */
    u8 unk6[2];   /* 0x6 */
    u8 name[8];   /* 0x8 */
    u8 second[0x14]; /* 0x10 */
} AqCodedSlot; /* 0x24 */

extern AqCodedSlot lbShop[];
extern s8 D_00825CF5[];
extern u8 D_00825410[][4];
extern u8 D_00825810[][4];
extern u16 D_003065AC[];
extern u8 D_0048BF7D[];
extern s8 D_0048BF60[];
extern u8 D_00476FB2[][0x1100];
extern s32 D_0024B528;

void enqueue_outgoing_net_message(int chan, u8 *msg, int mode, u8 seq);

/* With on clear, sends message 4 (8 bytes) with player a's value D_00476FB2 when it is under 0x80 and a is this
   console. With on set (and D_00825CF5), puts player a in row's first free place of the table D_00825410 and takes
   a out of every other row, closing the gap. */
void func_007D3170(int a, int row, int on) {
    u8 m[16];
    s32 i;
    s32 k;
    u8 *p;
    u8 *q;
    u8 *s;
    u8 id;

    if (a < 4) {
        if (on == 0) {
            u16 v = *(u16 *)D_00476FB2[a];

            if (v < 0x80 && a == D_0048BF7D[0]) {
                m[0] = 4;
                m[1] = 8;
                m[2] = D_0048BF7D[0];
                m[3] = 4;
                m[4] = 0;
                m[5] = D_0048BF7D[0];
                m[6] = v;
                m[7] = 0;
                enqueue_outgoing_net_message(7, m, 0, 4);
            }
        } else if (D_00825CF5[0] != 0) {
            /* match: i is cleared before id and p are set; any other order moves registers */
            for (i = 0, id = a, p = D_00825410[row], q = p; i < 4; i++, q++) {
                if (*q == id) {
                    return;
                }
            }
            for (i = 0; i < 4; i++, p++) {
                if (*p == 0xFF) {
                    *p = a;
                    break;
                }
            }
            for (q = D_00825410[0], i = 0; i < 512; i++, q++) {
                if (i / 4 != row && *q == id) {
                    s = D_00825410[i / 4];
                    for (k = 0; k < 4; k++, s++) {
                        if (*s == id) {
                            break;
                        }
                    }
                    for (; k < 3; k++, s++) {
                        s[0] = s[1];
                    }
                    *s = 0xFF;
                }
            }
        }
    }
}

/* The first byte of the current id's (D_003065AC) entry in D_00825810, or 0 when there is none. */
s32 get_current_item_entry_byte(void) {
    u16 id = D_003065AC[0];
    u8 r;

    if (id >= 0x80) {
        return 0;
    }
    r = D_00825810[id][0];
    if (r == 0xFF) {
        return 0;
    }
    return r;
}

/* While D_0048BF60 is 2, D_0048BF60+0x28 is clear and the current id has no entry, sends this console's value once
   every 0x3C calls. */
void send_console_value_tick(void) {
    if (D_00825CF5[0] != 0 && D_0048BF60[0x28] == 0) {
        if (D_0048BF60[0] != 2) {
            return;
        }
        if (get_current_item_entry_byte() == 0) {
            if (D_0024B528 == 0) {
                func_007D3170(D_0048BF7D[0], D_003065AC[0], 0);
                D_0024B528 = 0x3C;
            } else {
                D_0024B528--;
            }
            return;
        }
    }
    if (D_0024B528 != 0) {
        D_0024B528 = 0;
    }
}

/* Whether the item code can be taken: an uncoded one unless a used slot holds it for the player in the top 4 bits,
   a coded one only when a used slot holds it. */
s32 can_take_item_code(u16 code) {
    s8 player = (code & 0xF000) >> 12;
    u16 item = code & 0xFFF;
    s32 i;

    if (item == 0) {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded == 0 && player == lbShop[i].id && lbShop[i].used != 0) {
                return 0;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded != 0 && (s8)item == lbShop[i].code && lbShop[i].used != 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* Copies the name and the 0x10 bytes after it from the used slot for code (by player id when code is 0); 1 when
   found. */
s32 copy_item_slot_name(s32 id, s32 code, void *name, void *second) {
    s32 i;

    if ((u16)code == 0) {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded == 0 && (s8)id == lbShop[i].id && lbShop[i].used != 0) {
                memcpy(name, lbShop[i].name, 8);
                memcpy(second, lbShop[i].second, 0x10);
                return 1;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded != 0 && (s8)code == lbShop[i].code && lbShop[i].used != 0) {
                memcpy(name, lbShop[i].name, 8);
                memcpy(second, lbShop[i].second, 0x10);
                return 1;
            }
        }
    }
    return 0;
}

/* Writes kind into byte 2 of every used slot for code (by player id when code is 0). */
void set_item_slot_kind(s32 kind, s32 code, s32 id) {
    s32 i;

    if ((u16)code == 0) {
        s32 want = (s8)id;
        s32 k = (s8)kind;

        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded == 0 && want == lbShop[i].id && lbShop[i].used != 0) {
                lbShop[i].unk2 = k;
            }
        }
    } else {
        s32 want = (s8)code;
        s32 k = (s8)kind;

        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded != 0 && want == lbShop[i].code && lbShop[i].used != 0) {
                lbShop[i].unk2 = k;
            }
        }
    }
}

/* Byte 2 of the used slot for code (by player id when code is 0), or 0. */
s32 get_item_slot_kind(s32 id, s32 code) {
    s32 i;

    if ((u16)code == 0) {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded == 0 && (s8)id == lbShop[i].id && lbShop[i].used != 0) {
                return lbShop[i].unk2;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (lbShop[i].coded != 0 && (s8)code == lbShop[i].code && lbShop[i].used != 0) {
                return lbShop[i].unk2;
            }
        }
    }
    return 0;
}
