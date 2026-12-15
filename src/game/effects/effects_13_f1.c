/* FILE 1 ONLY | game > effects > effects_13_f1.c */
/* Effects: the one that follows a joint of a character while it is inside certain sound areas. */

#include "common.h"
#include "effect.h"
#include "object.h"
#include "vu0.h"

extern u16 D_003065AC[];        /* the room */
extern u32 D_0048BFA0[];        /* a flag per room */
extern f32 D_006D5720[];        /* per character: two heights */
u16 func_005445D0(f32 *p);
void update_sampled_effect(Obj250L *e);

/* Runs effect e while the flag of the current room in D_0048BFA0 is set and its character stands in a sound area whose
   id's high byte is 0x43 or 0x44: puts it on one of three joints (unk5 says which), lifted by a height for that
   character, and goes on as update_sampled_effect. */
void update_region_admitted_effect_from_character_joint_with_table_height_offset(Obj250L *e) {
    f32 t[4];
    u32 *p;
    u32 word;
    s32 bit;
    DrawObjFull *c;

    c = e->target;
    word = (u32)D_003065AC[0] >> 5;
    bit = D_003065AC[0] % 32;

    p = &D_0048BFA0[word];
    if (!(*p & (1 << bit))) {
        return;
    }
    if ((u32)((func_005445D0(c->unk38) >> 8) - 0x43) >= 2) {
        return;
    }
    switch (e->unk5) {
    case 0:
        bit = 0x15;
        word = c->unkB98 * 2;
        break;
    case 1:
        bit = 0xD;
        word = c->unkB98 * 2 + 1;
        break;
    case 2:
        bit = 0x11;
        word = c->unkB98 * 2 + 1;
        break;
    }
    /* match: the byte address of c->model->joint[bit]; indexing the array swaps two registers. */
    flmatGetTrans(&t[0], *(f32 **)((u8 *)c->model + (bit << 2) + 0x820));
    t[1] += D_006D5720[word];
    e->ofs[0] = t[0];
    e->ofs[1] = t[1];
    e->ofs[2] = t[2];
    update_sampled_effect(e);
}
