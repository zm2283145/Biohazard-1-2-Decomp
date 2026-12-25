// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > player > push and scripted > turn_linked_push_f1.c */
/* GAME.BIN: turns two characters pushing an object together around their shared pivot and places both on the new heading. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "vu0.h"

extern f32 D_00239DE4;
extern f32 D_00239DE8;
extern f32 D_00239DEC;
extern f32 D_00239DF0;
extern f32 D_00239DF4;
extern f32 D_00239DF8;

DrawObjFull *Char_GetLinked(DrawObjFull *o);
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);

static inline void Vec3_Add(Vec3 *out, Vec3 *a, Vec3 *b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

/* Turns a character and its linked partner around their shared push pivot for paired push states 0x98-0xA0.
   File 1 only. */
void Char_TurnLinkedPush(DrawObjFull *o) {
    f32 base[4];
    f32 v[4];
    Mat44 m;
    DrawObjFull *partner;
    u16 mul;

    partner = Char_GetLinked(o);
    mul = gOptions.halfRate ? 2 : 1;
    flmatInit((f32 *)&m);
    func_00340310(0, o->unk92, 0, &m);
    v[0] = D_00239DE4;
    v[1] = 0.0f;
    v[2] = D_00239DE8;
    flvecApplyMat33_2(v, &m);
    Vec3_Add((Vec3 *)base, (Vec3 *)o->pos, (Vec3 *)v);
    if (o->status & 0x2000) {
        switch (o->act[1]) {
        case 0x99:
            o->unk92 -= (s16)(mul * 0xCC);
            break;
        case 0x9A:
            o->unk92 += (s16)(mul * 0xCC);
            break;
        case 0x9C:
            o->unk92 -= (s16)(mul * 0x180);
            break;
        case 0x9D:
            o->unk92 += (s16)(mul * 0x180);
            break;
        case 0x9F:
            o->unk92 -= (s16)(mul * 0x120);
            break;
        case 0xA0:
            o->unk92 += (s16)(mul * 0x120);
            break;
        case 0x98:
        case 0x9B:
        case 0x9E:
            break;
        }
    } else {
        switch (o->act[1]) {
        case 0x99:
            o->unk92 -= (s16)(mul * 0xCC);
            break;
        case 0x9A:
            o->unk92 += (s16)(mul * 0xCC);
            break;
        case 0x9C:
            o->unk92 -= (s16)(mul * 0x80);
            break;
        case 0x9D:
            o->unk92 += (s16)(mul * 0x80);
            break;
        case 0x9F:
            o->unk92 -= (s16)(mul * 0x60);
            break;
        case 0xA0:
            o->unk92 += (s16)(mul * 0x60);
            break;
        case 0x98:
        case 0x9B:
        case 0x9E:
            break;
        }
    }
    partner->unk92 = o->unk92;
    flmatInit((f32 *)&m);
    func_00340310(0, o->unk92, 0, &m);
    v[0] = D_00239DEC;
    v[1] = 0.0f;
    v[2] = D_00239DF0;
    flvecApplyMat33_2(v, &m);
    Vec3_Add((Vec3 *)partner->pos, (Vec3 *)base, (Vec3 *)v);
    flmatInit((f32 *)&m);
    func_00340310(0, o->unk92, 0, &m);
    v[0] = D_00239DF4;
    v[1] = 0.0f;
    v[2] = D_00239DF8;
    flvecApplyMat33_2(v, &m);
    Vec3_Add((Vec3 *)o->pos, (Vec3 *)base, (Vec3 *)v);
}
