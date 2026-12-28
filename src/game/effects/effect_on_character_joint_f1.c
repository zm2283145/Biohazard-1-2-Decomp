/* FILE 1 ONLY | game > effects > effect_on_character_joint_f1.c */
/* Effects: the one that follows a joint of a character while it is inside certain sound areas. */

#include "common.h"
#include "effect.h"
#include "object.h"
#include "vu0.h"
#include "effect_pool.h"

extern u16 gOptionsRoom[];        /* the room */
extern u32 D_0048BFA0[];        /* a flag per room */
extern f32 D_006D5720[];        /* per character: two heights */
u16 func_005445D0(f32 *p);
void Effect_UpdateStandard(Obj250L *e);

f32 D_006D5720[24] = {
    16.0f, 3.0f, 16.1f, 5.8f, 15.7f, 2.0f, 16.1f, 4.2f, 17.3f, 3.6f,  14.6f, 1.1f,
    15.4f, 1.9f, 14.0f, 1.2f, 0.0f,  5.0f, 0.0f,  5.0f, 0.0f,  10.0f, 15.0f, 50.0f,
};

/* Runs effect e while the current room's flag is set and its character stands in a sound area of one of two kinds:
   puts it on one of three joints, lifted by a height for that character, and then updates it as the standard
   sampled effect.
   File 1 only. */
void Effect_UpdateOnCharacterJoint(Obj250L *e) {
    f32 t[4];
    u32 *p;
    u32 word;
    s32 bit;
    DrawObjFull *c;

    c = e->target;
    word = (u32)gOptionsRoom[0] >> 5;
    bit = gOptionsRoom[0] % 32;

    p = &D_0048BFA0[word];
    if (!(*p & (1 << bit))) {
        return;
    }
    if ((u32)((func_005445D0(c->pos) >> 8) - 0x43) >= 2) {
        return;
    }
    switch (e->unk5) {
    case 0:
        bit = 0x15;
        word = c->character * 2;
        break;
    case 1:
        bit = 0xD;
        word = c->character * 2 + 1;
        break;
    case 2:
        bit = 0x11;
        word = c->character * 2 + 1;
        break;
    }
    /* match: the byte address of c->model->joint[bit]; indexing the array swaps two registers. */
    flmatGetTrans(&t[0], *(f32 **)((u8 *)c->model + (bit << 2) + 0x820));
    t[1] += D_006D5720[word];
    e->ofs[0] = t[0];
    e->ofs[1] = t[1];
    e->ofs[2] = t[2];
    Effect_UpdateStandard(e);
}
