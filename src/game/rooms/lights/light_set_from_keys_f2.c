// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > lights > light_set_from_keys_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2 moves a light by its keys. */

#include "common.h"
#include "light_set_from_keys_f2.h"

/* Sets a light for this frame: between two keys its place follows a bent way, and its colours, reach and strength

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x8]; s32 v[1]; } f_D_3617E8;
} gMsgWork;
#undef D_3617E8
#define D_3617E8 (gMsgWork.f_D_3617E8.v)
   change evenly.
   File 2 only. */
void Light_SetFromKeys(s8 n) {
    f32 t;
    f32 span;
    f32 g;
    f32 b;
    LightNow *d;
    MovedLight **row;
    MovedLightKey *k;

    k = D_0035FE60[n].k;
    if (k == NULL) {
        return;
    }
    row = &D_007122A0[n & 0x1F];
    if (*row == NULL) {
        return;
    }
    d = &(*row)->d;
    if (k[1].time == 0xFFFF) {
        d->pos = k->pos;
        Coll_GetFloorSubKind(&d->pos, &(*row)->sub, 0xFF);
        d->range = k->range;
        d->col.x = ((f32)(u32)(k->col[0])) / 255.0f;
        d->col.y = ((f32)(u32)(k->col[1])) / 255.0f;
        d->col.z = ((f32)(u32)(k->col[2])) / 255.0f;
        d->glow.x = ((f32)(u32)(k->glow[0])) / 255.0f;
        d->glow.y = ((f32)(u32)(k->glow[1])) / 255.0f;
        d->glow.z = ((f32)(u32)(k->glow[2])) / 255.0f;
        d->power = k->power;
        if (k->lit == 0) {
            d->power = 0.0f;
        }
    } else {
        span = k[1].time - k->time;
        if (span == 0.0f) {
            t = 1.0f;
        } else {
            t = (f32)(D_3617E8[0] - k->time) / span;
        }
        bezier_point_xyz(t, (f32 *)&k->pos, (f32 *)&k->bend, (f32 *)&k[1].pos, (f32 *)&d->pos);
        Coll_GetFloorSubKind(&d->pos, &(*row)->sub, 0xFF);
        if (D_003137AC[0] != 0) {
            span /= 2.0f;
        }
        if (!(span <= 1.0f)) {
            d->range += (k[1].range - k->range) / span;
            g = (((f32)(u32)(k[1].col[1])) - ((f32)(u32)(k->col[1]))) / 255.0f / span;
            b = (((f32)(u32)(k[1].col[2])) - ((f32)(u32)(k->col[2]))) / 255.0f / span;
            d->col.x += (((f32)(u32)(k[1].col[0])) - ((f32)(u32)(k->col[0]))) / 255.0f / span;
            d->col.y += g;
            d->col.z += b;
            g = (((f32)(u32)(k[1].glow[1])) - ((f32)(u32)(k->glow[1]))) / 255.0f / span;
            b = (((f32)(u32)(k[1].glow[2])) - ((f32)(u32)(k->glow[2]))) / 255.0f / span;
            d->glow.x += (((f32)(u32)(k[1].glow[0])) - ((f32)(u32)(k->glow[0]))) / 255.0f / span;
            d->glow.y += g;
            d->glow.z += b;
            d->power += (k[1].power - k->power) / span;
            if (k->lit == 0) {
                d->power = 0.0f;
            }
        }
    }
    if ((*row)->kind == 2) {
        D_0023BF58->sub = (*row)->sub;
        memcpy(&D_0023BF58->d, d, sizeof(LightNow));
    }
}
