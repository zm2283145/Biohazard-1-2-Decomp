// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > talking.c */
/* SINGLE.BIN, the computer-controlled partner: choosing a remark to make, by chance and by its strongest wish. */
#include "partner_ai.h"

extern s8 *D_00839200[];        /* per remark: the chance (in 100) per character */

typedef struct {
    s8 delay;           /* frames before it's said */
    s8 say;
    s8 chance;          /* the chance (in 100) to say 0xB instead (5-8: the strongest feeling wanted) */
} Remark;

extern Remark D_008391D0[];     /* per remark */
extern Remark D_008391D1[];     /* the same table by its say byte ... */
extern Remark D_008391D2[];     /* ... and its chance byte, which the original addresses through their own symbols (read as .delay) */
extern s8 D_0023B908[8];
extern s8 D_0023B910[8];
extern f32 D_00239E34;
extern f32 D_00239D80;

#pragma push
#pragma optimization_level 4
/* NOT USED BY FILE 2: its own is not finished yet. */
/* Queues a remark (what, 0-12) for the partner, by chance: 0x109A frames on, it says 0x1099. 5-8
   ask for its strongest feeling (0x10C8): otherwise 0xB (3, fear) or 0xA. */
void queue_single_actor_reaction_from_policy(DrawObjFull *obj, u32 what) {
    s8 *t;
    s8 *e;
    s32 i;
    u8 best;
    u8 max;

    switch (what) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 10:
    case 11:
        t = D_00839200[what];
        if ((random_number(1) & 0xFFFF) % 100 > t[obj->unkB98]) {
            break;
        }
        obj->unk109A = D_008391D0[what].delay;
        obj->unk1099 = D_008391D1[what].delay;
        e = &D_008391D2[what].delay;
        if (*e != 0 && (random_number(1) & 0xFFFF) % 100 <= *e) {
            obj->unk1099 = 0xB;
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        best = 0;
        max = 0;
        for (i = 0; i < 8; i++) {
            if (max < obj->unk10C8[i]) {
                max = obj->unk10C8[i];
                best = i;
            }
        }
        if (best == D_008391D2[what].delay) {
            t = D_00839200[what];
            if ((random_number(1) & 0xFFFF) % 100 > t[obj->unkB98]) {
                break;
            }
            obj->unk1099 = D_008391D1[what].delay;
            obj->unk109A = D_008391D0[what].delay;
        } else if (best == 3) {
            obj->unk1099 = 0xB;
            obj->unk109A = D_008391D0[what].delay;
        } else {
            obj->unk1099 = 0xA;
            obj->unk109A = D_008391D0[what].delay;
        }
        break;
    case 12:
        obj->unk109A = D_008391D0[what].delay;
        obj->unk1099 = D_008391D1[what].delay;
        break;
    }
}

#pragma pop

/* Rolls a percent chance: unless mine, the character's D_0023B908 (scaled down when either is in danger);
   else D_0023B910, once per room (unk107C), 1 when it succeeds. */
s32 func_00822EC0(DrawObjFull *obj, DrawObjFull *other, s32 mine) {
    f32 chance;
    s32 hit;
    s32 pct;
    s32 pct2;
    u16 r;

    if (!mine) {
        chance = D_0023B908[obj->unkB98];
        if (other->unk1077) {
            chance *= D_00239E34;
        }
        if (obj->unk1077) {
            chance *= D_00239D80;
        }
        pct = chance;
        if (pct >= 100) {
            return 1;
        }
        if (chance <= 0.0f) {
            return 0;
        }
        r = random_number(1);
        if (r == 0) {
            return 0;
        }
        hit = !(r % 100 > pct);
        return hit;
    }
    hit = 0;
    if (obj->unk1E2 == obj->unk107C) {
        hit = 1;
    } else if (obj->unk107E) {
        hit = 1;
    }
    if (hit) {
        return 0;
    }
    chance = D_0023B910[obj->unkB98];
    pct2 = chance;
    hit = 0;
    if (pct2 >= 100) {
        hit = 1;
    } else if (chance <= 0.0f) {
        /* match: without this assignment the original's branch over the roll is not made. */
        hit = 0;
    } else {
        r = random_number(1);
        if (r != 0 && r % 100 <= pct2) {
            hit = 1;
        }
    }
    if (hit) {
        return 1;
    }
    obj->unk107C = obj->unk1E2;
    return 0;
}
