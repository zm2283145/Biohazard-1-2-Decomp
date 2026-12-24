// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > effects > effects_5.c */
/* Effects: the one on a floor of kind 0x81, and the heights kept for four enemies. */

#include "common.h"
#include "thing.h"
#include "effect.h"
#include "character.h"
#include "item.h"
#include "effect_parts.h"
#include "gamedecl.h"

extern f32 D_0070E4C0[4];

Obj250L *Effect_SpawnSurfaceEffect(DrawObjFull *owner, s32 kind, f32 *ofs);

/* Spawns scaled water-entry or wading surface effects at an actor's water height; match: built at -O3.
   Both games. */
void Eff_SpawnWaterSplash(DrawObjFull *o, s32 which) {
    Vec3 p;
    f32 s;
    Obj250L *e;

    if (o == NULL || o->active == 0 || o->visible == 0) {
        return;
    }
    switch (which) {
    case 1:
        p.x = o->unk38[0];
        p.y = s = o->waterY;
        p.z = o->unk38[2];
        Effect_GetSpawnPoint(&p.x, o, 0xFF, 0.0f, 0.0f);
        request_bank2_sound_remapped(&p.x, 0x23);
        s = (D_0070E4C0[o->kind] - s) / 100.0f;
        if (s < 1.0f) {
            s = 1.0f;
        } else if (s > 2.0f) {
            s = 2.0f;
        }
        e = Effect_SpawnSurfaceEffect(o, which, &p.x);
        if (e != NULL) {
            e->unk23E |= 4;
            e->velocity[0] = e->velocity[1] = e->velocity[2] = s;
        }
        e = Effect_SpawnSurfaceEffect(o, 4, &p.x);
        if (e != NULL) {
            e->unk23E |= 4;
            e->velocity[0] = e->velocity[1] = e->velocity[2] = s;
        }
        break;
    case 0x12:
        if (o->inWater == 1) {
            p.x = o->unk38[0];
            p.y = o->waterY;
            p.z = o->unk38[2];
            Effect_GetSpawnPoint(&p.x, o, 0xFF, 0.0f, 110.0f);
            Effect_SpawnSurfaceEffect(o, 3, &p.x);
            Effect_SpawnSurfaceEffect(o, 1, &p.x);
        }
        break;
    }
}

/* Places an effect at a character's position, or at one of its model's joints, plus the offset turned by the
   character's heading and raised by 3.
   Both games. */
void Effect_GetSpawnPoint(f32 *out, Character *actor, s32 node, f32 x, f32 z) {
    Vec3 off = {0};
    u8 n;

    if (x != 0.0f || z != 0.0f) {
        off.x = x;
        off.y = 0.0f;
        off.z = z;
        Vec3_RotateAroundY(&off.x, actor->unk92);
    }
    n = node & 0xFF;
    if (n != 0xFF) {
        Slot1468 *mdl = (Slot1468 *)actor->model;
        Mat44 **jp = &((Mat44 **)mdl->blockTable)[n];
        out[0] = off.x + (*jp)->m[3][0];
        out[2] = off.z + (*jp)->m[3][2];
    } else {
        out[0] = actor->unk38[0] + off.x;
        out[2] = actor->unk38[2] + off.z;
    }
    out[1] += 3.0f;
}

#include "options.h"
#include "effect_pool.h"
#include "vu0.h"
void Effect_UpdateSimple(Obj250L *p);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s16 variant, u32 flags, void (*update)(Obj250L *));
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

typedef struct {
    s32 bone;
    f32 lo;
    f32 hi;
    f32 vel[3];
} SplashBone;

typedef struct {
    f32 prev[11][3];
    s8 waitA[11];
    s8 waitB[11];
} SplashState;

extern SplashBone D_006D8478[];
extern u16 D_0048AEAA[];
extern u8 D_006DE4B6[];
extern u8 D_006DE4B3[];
s32 Effect_Free(Obj250L *p);

void Eff_UpdatePlayerWaterSplash(Obj250L *e) {
    DrawObjFull *o;
    SplashBone *d;
    SplashState *st = (SplashState *)e->partIds;
    Mat44 *m;
    Obj250L *x;
    s32 i;
    s32 fl;
    s16 r;
    f32 w;
    f32 top;
    f32 lo;
    f32 hi;
    u8 k;
    f32 p[3];
    f32 c[3];

    if (e->act[0] == 0) {
        i = 0;
        if (!(D_0048AEAA[0] & 1)) {
            Effect_Free(e);
            return;
        }
        for (i = 0; i < 11; i++) {
            st->waitB[i] = 1;
        }
        e->act[0] = 1;
    }
    o = (DrawObjFull *)e->target;
    if (o->room != gOptions.room || (u8)o->drawn == 0) {
        return;
    }
    *(Vec3 *)p = *(Vec3 *)o->pos;
    p[1] += 200.0f;
    w = Coll_GetFloorHeight(p, &k, 0x81);
    if (k != 0x81) {
        return;
    }
    top = 3.0f + w;
    d = D_006D8478;
    for (i = 0; i < 11; i++, d++) {
        fl = 0;
        m = *(Mat44 **)((u8 *)o->model + d->bone * 4 + 0x820);
        *(Vec3 *)p = *(Vec3 *)m->m[3];
        lo = w + d->lo;
        hi = w + d->hi;
        if (st->waitA[i] >= 0) {
            st->waitA[i]--;
        }
        if (!(p[1] < lo) && p[1] <= hi) {
            fl = 4;
            if (st->waitA[i] < 0) {
                fl |= 1;
            }
        }
        if (st->waitB[i] >= 0) {
            st->waitB[i]--;
        }
        if (st->waitB[i] < 0) {
            f32 *prev = st->prev[i];
            if ((prev[1] <= hi && !(p[1] <= hi)) || (!(prev[1] < hi) && p[1] < hi)) {
                fl |= 2;
            } else if (fl & 4) {
                f32 dx = p[0] - prev[0];
                f32 dz = p[2] - prev[2];
                if (!(Math_SafeSqrt(dx * dx + dz * dz) < 8.0f)) {
                    fl |= 2;
                }
            }
        }
        *(Vec3 *)st->prev[i] = *(Vec3 *)p;
        if (!(fl & 3)) {
            continue;
        }
        c[0] = p[0];
        c[1] = top;
        c[2] = p[2];
        r = random_number(1);
        if (fl & 1) {
            x = Effect_Spawn(NULL, c, D_006DE4B6[0], 0x36, 0, 0x1A193, Effect_UpdateSimple);
            if (x != NULL) {
                *(Vec3 *)x->velocity = *(Vec3 *)d->vel;
                x->unk92 = r;
                x->unk23E = 6;
                Effect_SetDefaultTint(x);
                st->waitA[i] = 10;
            }
        }
        if (fl & 2) {
            x = Effect_Spawn(NULL, c, D_006DE4B3[0], 0x33, 0, 0x1A193, Effect_UpdateSimple);
            if (x != NULL) {
                *(Vec3 *)x->velocity = *(Vec3 *)d->vel;
                x->unk23E = 4;
                Effect_SetDefaultTint(x);
                st->waitB[i] = 15;
            }
        }
    }
}
