// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > items > item_step_weapon_parts_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* The moving parts of a weapon in File 2. */

#include "common.h"
#include "item_step_weapon_parts_f2.h"

/* Moves the parts of a weapon that lies in the room or is held, by its six channels of keys.
   File 2 only. */
void Item_StepWeaponParts(ItemObj *o) {
    s32 n;
    f32 pos[3];
    Mat44 m;
    f32 v[6];
    s32 q;
    s32 b;
    s32 *ch;
    s8 *d;
    s32 bit;
    u16 w;

    ItemActor_UpdateHeldOrRoom(o);
    if (!(o->flags & 0x20000)) {
        return;
    }
    w = gRoomItems[o->index].owner;
    if (w != 0 && (w & 0xFFFF) < 5) {
        DrawObjFull *p = &gPlayers[(w & 0xFFFF) - 1];

        if (p->status & 0x400) {
            for (b = 0; b < D_39B740.count[o->model]; b++) {
                o->partOn[b] = 1;
                o->parts[b] = D_39B740.world[o->model][b];
            }
        }
    } else {
        o->anim = 0;
    }
    switch (o->anim) {
    case 0:
        o->frame = 0;
        o->done[0] = 0;
        o->done[1] = 0;
        o->done[2] = 0;
        o->done[3] = 0;
        o->done[4] = 0;
        o->done[5] = 0;
        o->unk3E[0] = 0;
        w = gRoomItems[o->index].owner;
        if (w != 0) {
            return;
        }
        if ((w & 0xFFFF) < 5) {
            return;
        }
        for (b = 0; b < D_39B740.count[o->model]; b++) {
            o->partOn[b] = 1;
            o->parts[b] = D_39B740.world[o->model][b];
        }
        return;
    case 1:
        for (q = 0; q < 6; q++) {
            d = &o->done[q];
            if (*d == 0x3F) {
                continue;
            }
            if (o->animTbl[q] == 0) {
                *d = 0x3F;
                continue;
            }
            ch = (s32 *)(o->animData + o->animTbl[q]);
            for (b = 0; b < 6; b++) {
                v[b] = 0.0f;
                bit = 1 << b;
                if (*d & bit) {
                    continue;
                }
                if (ch[b * 2] == 0) {
                    *d |= (s8)bit;
                    continue;
                }
                n = 0;
                v[b] = interpolate_key_pairs_and_mark_end((KeyPair *)(o->animData
                        + ch[b * 2]), o->frame, ch[b * 2 + 1], &n);
                if (n != 0) {
                    *d |= (s8)bit;
                }
            }
            flmatSetXYZ33((f32 *)&o->parts[q], v[3], v[4], v[5]);
            m = D_39B740.world[o->model][q];
            flmatGetTrans(pos, (f32 *)&m);
            flmatSetTrans((f32 *)&o->parts[q], v[0], v[1], v[2]);
        }
        o->frame += 2;
        n = 0;
        for (b = 0; b < 6; b++) {
            if (o->done[b] == 0x3F) {
                n++;
            }
        }
        if (n == 6) {
            o->anim = 0;
        }
        break;
    }
}
