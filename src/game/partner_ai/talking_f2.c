/* FILE 2 ONLY | game > partner ai > talking_f2.c */
/* SINGLE.BIN, File 2 only, the computer-controlled partner: what it says to the lead player and about what happens,
   by chance, its character and the danger. */
#include "partner_ai_file2.h"

extern u8 D_003967F4[][0x3C];   /* ItemSlot 0x24 on */
extern f32 D_002492A4;

/* What makes a partner speak, by its own and the lead's characters (D_007F1370) and by itself
   (D_007F1320): by unk1078, by unk107A, and by the lead's or its own bad status. */
typedef struct {
    u8 by1078[4];
    u8 by107A[4];
    u8 hurt;
} RemarkRule;

RemarkRule D_007F1370[8][8] = {
    {
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
    },
    {
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 1, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 1, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 0 },
    },
    {
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 1 },
    },
    {
        { { 0, 0, 0, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 1, 1, 1 }, { 0, 1, 1, 1 }, 1 },
    },
    {
        { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 1 }, 0 },
    },
    {
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
    },
    {
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 0 },
    },
    {
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 1, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 1, 1, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
    },
};
RemarkRule D_007F1320[8] = {
    { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
    { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
    { { 0, 1, 1, 1 }, { 0, 1, 1, 1 }, 1 },
    { { 0, 0, 1, 1 }, { 0, 0, 1, 1 }, 1 },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
    { { 0, 0, 1, 1 }, { 0, 0, 1, 1 }, 0 },
    { { 0, 1, 1, 1 }, { 0, 0, 0, 0 }, 1 },
    { { 0, 0, 1, 1 }, { 0, 0, 0, 1 }, 1 },
};
extern f32 D_00249154;
u8 Player_GetHealthLevel(s32 i);
u8 Player_GetVirusLevel(s32 i);
s16 Char_GetItemRoom(DrawObjFull *o);
s32 count_category_special_bank_capacity_for_active_resource_content_candidate(DrawObjFull *o, u8 kind);
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 item);
void func_005860C0(u8 item);
void func_005C63C0(DrawObjFull *o, s32 kind);
void func_005C6420(DrawObjFull *o, s32 kind);
void func_00566860(s16 id);
s8 D_007F15E0[96] = {
    20, 90, 100, 100, 100, 100, 10, 70, 80, 5, 70, 80, 10, 45, 70, 100,
    100, 100, 5, 90, 95, 5, 80, 85, 5, 25, 90, 100, 100, 100, 5, 40,
    90, 10, 70, 95, 5, 50, 70, 100, 100, 100, 5, 80, 95, 5, 80, 90,
    5, 40, 70, 100, 100, 100, 10, 40, 90, 5, 75, 80, 20, 70, 90, 100,
    100, 100, 5, 45, 75, 5, 75, 80, 5, 80, 100, 100, 100, 100, 10, 90,
    100, 50, 90, 100, 10, 80, 95, 100, 100, 100, 5, 70, 80, 5, 80, 90,
};
extern f32 D_0024925C;     /* two of .lit4's constants */
extern f32 D_00249238;

/* A partner's remark table entry (D_007F1640, 0x23 bytes): by danger level three remarks and the chance of one
   for each character. */
typedef struct {
    s8 kind;                /* 0x00: 1: half the time with a gesture, 2: always */
    s8 unk1;                /* 0x01 */
    u8 say[3][3];           /* 0x02: per danger level (0 ends) */
    s8 chance[3][8];        /* 0x0B: percent, per level and character */
} Remark2;

Remark2 D_007F1640[20] = {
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
extern u8 D_003137AC[];         /* (File 2's options, +0xC) 1: 30 frames a second */

/* How a partner reacts to the lead's item (0xFF: not): 0xF at low health, 0x10-0x11 by status, 0x12
   by unkBAC against the lead's D_00728500. */
u8 get_partner_reaction_to_item(DrawObjFull *o, s32 item) {
    f32 hp;
    u8 r = 0xFF;

    if (*(s16 *)D_003967F4[(u8)item] <= 0) {
        return r;
    }
    switch (*(u16 *)D_003967D6[(u8)item]) {
    case 0xF:
        hp = (f32)D_00476DD0[0].unk544 / (f32)D_00476DD0[0].unk546;
        if (hp <= D_002492A4) {
            r = 8;
        }
        break;
    case 0x10:
        if (D_00476DD0[0].unkBA0 & 2) {
            r = 7;
        }
        break;
    case 0x11:
        if (D_00476DD0[0].unkBA0 & 1) {
            r = 9;
        }
        break;
    case 0x12:
        if (!((f32)(u32)D_00476DD0[0].unkBAC / (f32)(u32)D_00728500[D_00476DD0[0].unkB98] <= D_00249154)) {
            r = 0xA;
        }
        break;
    }
    return r;
}

/* The partner says kind's line (unkB98 6 has a second set): with none left, first reloads the
   item that gives it; sound, when set, plays after. */
s32 say_partner_line(DrawObjFull *o, s32 kind, s16 sound) {
    s8 how = 0;
    s16 a;
    s16 b;
    s8 from;
    u8 item;
    s32 i;

    a = Char_GetItemRoom(o);
    b = o->unkB98 == 6 ? (s16)count_category_special_bank_capacity_for_active_resource_content_candidate(o, (u8)kind) : 0;
    if ((u8)kind == 0) {
        return 0;
    }
    if (a + b <= 0) {
        from = 0;
        item = 0;
        for (i = 0; i < 4; i++) {
            if (o->unkC84[i] != 0 && ItemSlot_GetInfo(o->unkC84[i])->unk15 <= 0 && get_single_inventory_priority_byte(o, o->unkC84[i]) > 0) {
                item = o->unkC84[i];
                from = 1;
            }
        }
        if (o->unkB98 == 6) {
            for (i = 0; i < 4; i++) {
                if (o->unkC88[i + 1] != 0 && ItemSlot_GetInfo(o->unkC88[i + 1])->unk15 <= 0 &&
                    get_single_inventory_priority_byte(o, o->unkC88[i + 1]) > 0) {
                    item = o->unkC88[i + 1];
                    from = 2;
                }
            }
        }
        if (from != 0 && remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, item) == 0) {
            func_005860C0(item);
            how = from;
        }
    } else if (a > 0) {
        how = 1;
    } else if (b > 0) {
        how = 2;
    }
    switch (how) {
    case 1:
        func_005C63C0(o, kind);
        break;
    case 2:
        func_005C6420(o, kind);
        break;
    default:
        return 0;
    }
    if (sound > 0) {
        func_00566860(sound);
    }
    return 1;
}

/* What the first player is told about item (its D_003967F4 count 0 or less) by status and health. */
u8 get_partner_advice_for_item(DrawObjFull *o, u8 item) {
    f32 hp;
    s32 status;
    u8 r = 0;

    if (*(s16 *)D_003967F4[item] > 0) {
        return 0;
    }
    hp = (f32)D_00476DD0[0].unk544 / (f32)D_00476DD0[0].unk546;
    status = D_00476DD0[0].unkBA0;
    if (status & 2) {
        r = Char_FindItemSlot(o, 0x137);
    } else if (hp <= D_002492A4) {
        r = Char_FindItemSlot(o, 0x136);
    } else if (status & 1) {
        r = Char_FindItemSlot(o, 0x13A);
    }
    return r;
}

/* Once a frame, every player: remembers its states and sets what it has to say (f2_unk1094). */
void update_player_remarks(void) {
    s32 i;
    DrawObjFull *p;
    DrawObjFull *lead = D_00476DD0;
    RemarkRule *r;

    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        p->unk1082 = 0;
        p->f2_unk1094[1] = 0;
        p->f2_unk1094[0] = 0;
        if (p->unk1076 != p->unk1075) {
            p->unk1082 = 1;
        }
        p->unk1076 = p->unk1075;
        p->unk106F = p->unk54F;
        p->unk1079 = p->unk1078;
        p->unk107B = p->unk107A;
        p->unk1078 = Player_GetHealthLevel(i);
        p->unk107A = Player_GetVirusLevel(i);
        /* match: the index in this order. */
        r = (RemarkRule *)((u8 *)D_007F1370 + (lead->unkB98 * 9 + p->unkB98 * 72));
        if (r->by1078[lead->unk1078] != 0) {
            p->f2_unk1094[0] = 1;
        }
        if (r->by107A[lead->unk107A] != 0) {
            p->f2_unk1094[0] = 1;
        }
        if (((lead->unkBA0 & 1) || (lead->unkBA0 & 2)) && r->hurt != 0) {
            p->f2_unk1094[0] = 1;
        }
        r = &D_007F1320[p->unkB98];
        if (r->by1078[p->unk1078] != 0) {
            p->f2_unk1094[1] = 1;
        }
        if (r->by107A[p->unk107A] != 0) {
            p->f2_unk1094[1] = 1;
        }
        if (((p->unkBA0 & 1) || (p->unkBA0 & 2)) && r->hurt != 0) {
            p->f2_unk1094[1] = 1;
        }
    }
}

/* Whether the partner takes up kind k about other, by chance (D_007F15E0, scaled by its two flags); kind 3
   once per room. */
s32 roll_partner_request_kind(DrawObjFull *o, DrawObjFull *other, s32 k) {
    f32 chance = (D_007F15E0 + o->unk1077 + other->unkB98 * 12)[k * 3];
    s32 here;
    s32 n;
    u16 r;
    s32 ok;

    if (k == 3) {
        here = 0;
        if (o->unk1E2 == o->unk107C) {
            here = 1;
        }
        if (here) {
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
    n = (s32)chance;
    ok = 0;
    if (n >= 100) {
        ok = 1;
    } else if (chance <= 0.0f) {
        ok = 0;
    } else if ((r = random_number(1)) != 0 && r % 100 <= n) {
        ok = 1;
    }
    if (ok) {
        return 1;
    }
    if (k == 3) {
        o->unk107C = o->unk1E2;
    }
    return 0;
}

/* Has the partner make remark id (bit 0x80: remark 9 straight away), by chance for its character and danger
   level; with a gesture (7) when the entry's kind asks. */
void make_partner_remark(DrawObjFull *obj, s32 id) {
    RemarkOrder *o = (RemarkOrder *)obj;
    s32 gesture;
    Remark2 *r = &D_007F1640[id & 0x7F];
    u8 say = 0;
    s32 next;

    /* match: the chance read summed in this order; chance[unk1077][unkB98] adds the row first */
    if (random_number(1) % 100 < *(r->chance[0] + obj->unkB98 + obj->unk1077 * 8)) {
        switch (r->kind) {
        default:
            gesture = 0;
            break;
        case 1:
            gesture = random_number(1) & 1;
            break;
        case 2:
            gesture = 1;
            break;
        }
        if (id & 0x80) {
            say = 9;
        } else if ((next = r->say[obj->unk1077][0]) != 0) {
            say = next;
            if (random_number(1) % 100 >= 70) {
                if ((next = r->say[obj->unk1077][1]) != 0) {
                    say = next;
                    if (random_number(1) % 100 >= 70) {
                        next = r->say[obj->unk1077][2];
                        if (next == 0) {
                            say = r->say[obj->unk1077][0];
                        } else {
                            say = next;
                        }
                    }
                }
            }
        }
        if (say != 0) {
            if (gesture != 0) {
                o->unk10BD = 7;
                o->unk10C0 = r->unk1;
                o->unk10BE = say;
                o->unk10C2 = D_003137AC[0] != 0 ? 0x1F : 0x3E;
            } else {
                o->unk10BD = say;
                o->unk10C0 = r->unk1;
                o->unk10BE = 0;
                o->unk10C2 = 0;
            }
        }
    }
}
