// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > items > items_2.c */
/* The per-frame passes over the object lists. */

#include "common.h"
#include "ver.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "thing.h"
#include "item.h"
#include "model.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"

extern DrawObjFull gPlayers[];

/* An animated item thing: each of its bones gets six keyframed channels (position, then
   rotation) until all are done; a carried one shows its holder's pose when it aims. */
extern RoomObjModel D_0039A3D0;
extern u8 D_00713FC0[][0x800];  /* each player's weapon data */
extern char D_0070BEE0[];       /* the weapon data file's name (%d) */
void *memset(void *p, s32 c, u32 n);
void ItemObj_Update(ItemObj *o);
f32 evaluate_float_time_pairs_linear_and_mark_end_candidate(u8 *data, s16 frame, s32 n, s32 *end);
void tick_owned_weapon_instance_six_parts_six_wmd_channels_and_matrices_candidate(ItemObj *o);

char D_0070BEE0[40] = "data/rom/motion/weapon/wp%02d.wmd";

#ifdef VERSION_F1
/* File 1 only. */
void tick_owned_weapon_instance_six_parts_six_wmd_channels_and_matrices_candidate(ItemObj *o) {
    DrawObjFull *pl;
    s32 off;
    s32 c;
    s32 b;
    s32 *ch;
    s8 *d;
    s32 bit;
    u16 w;
    s32 n;
    f32 pos[3];
    Mat44 m;
    f32 v[2][3];

    ItemObj_Update(o);
    if (!(o->flags & 0x20000)) {
        return;
    }
    w = gRoomItems[o->index].owner;
    if (w != 0 && (u16)w < 5) {
        pl = &gPlayers[(u16)w - 1];
        if (pl->status & 0x200) {
            for (c = 0; c < D_0039A3D0.count[o->model]; c++) {
                o->partOn[c] = 1;
                o->parts[c] = D_0039A3D0.world[o->model][c];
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
        for (c = 0; c < D_0039A3D0.count[o->model]; c++) {
            o->partOn[c] = 1;
            o->parts[c] = D_0039A3D0.world[o->model][c];
        }
        return;
    case 1:
        for (b = 0; b < 6; b++) {
            d = &o->done[b];
            if (*d == 0x3F) {
                continue;
            }
            off = o->animTbl[b];
            if (off == 0) {
                *d = 0x3F;
                continue;
            }
            ch = (s32 *)(o->animData + off);
            for (c = 0; c < 6; c++) {
                v[0][c] = 0.0f;
                bit = 1 << c;
                if (*d & bit) {
                    continue;
                }
                if (ch[c * 2] == 0) {
                    *d |= (s8)bit;
                    continue;
                }
                n = 0;
                v[0][c] = evaluate_float_time_pairs_linear_and_mark_end_candidate(o->animData + ch[c * 2], o->frame, ch[c * 2 + 1], &n);
                if (n != 0) {
                    *d |= (s8)bit;
                }
            }
            flmatSetXYZ33((f32 *)&o->parts[b], v[1][0], v[1][1], v[1][2]);
            m = D_0039A3D0.world[o->model][b];
            flmatGetTrans(pos, (f32 *)&m);
            flmatSetTrans((f32 *)&o->parts[b], v[0][0], v[0][1], v[0][2]);
        }
        o->frame += 2;
        n = 0;
        for (c = 0; c < 6; c++) {
            if (o->done[c] == 0x3F) {
                n++;
            }
        }
        if (n == 6) {
            o->anim = 0;
        }
        break;
    }
}
#endif

/* Loads weapon w's data for player kind (when it holds something).
   Both games. */
void func_00682750(s32 kind, s32 w) {
    char name[0x100];
    u8 *buf = D_00713FC0[kind];

    memset(buf, 0, 0x800);
    if (gPlayers[kind].handItem != 0) {
        sprintf(name, D_0070BEE0, w);
        gfx_decode_image_dispatch(name, buf, 1, 0);
    }
}
