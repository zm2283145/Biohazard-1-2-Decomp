// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > effects > effects.c */
/* Effects: choosing their model and colour, the splashes a character makes in water, and the steps some of them share.
   */

#include "common.h"
#include "options.h"
#include "scene.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "effect_pool.h"

typedef struct {
    u8 unk0[4];
    u8 unk4;            /* 0x4 */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 unk7;
} EffectPartDef;        /* 0x8 */

typedef struct {
    u8 unk0[0xC];
    u16 nparts;         /* 0xC */
    u8 unkE[4];
    s16 unk12;          /* 0x12 */
} EffectDef;

typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x1 */
    s16 unk2;           /* 0x2 */
    s32 unk4;           /* 0x4 */
    void *owner;        /* 0x8 */
    f32 colour[4];      /* 0xC: its effect's */
} EffectPart;

/* partIds and parts as one table (the original walks both from one base register). */
typedef struct {
    s16 ids[16];
    EffectPart *parts[16];
} EffectPartTab;

/* A bone that makes splashes. */
typedef struct {
    s32 bone;
    f32 lo;             /* 0x04: the band, from the water */
    f32 hi;             /* 0x08 */
    f32 vel[3];         /* 0x0C: the splash's */
} SplashBone;           /* 0x18 */

/* What the splash effect keeps between frames. */
typedef struct {
    f32 prev[11][3];    /* 0x00: each bone's position last frame */
    s8 waitA[11];       /* 0x84 */
    s8 waitB[11];       /* 0x8F */
} SplashState;

extern u8 D_003639B0[];
extern s8 D_00363BB0[];
extern f32 D_0048BE14[4];
extern u8 *D_0036396C[];        /* match: one pointer; declared as an array so it is not gp-addressed */
extern u8 Effect_DrawQueuedPart[];
#include "ver.h"
extern s8 D_0023A940[VER(4, 6)][2];     /* per kind: its first SplashBone, how many */
extern SplashBone D_006D8220[];
extern f32 D_006D8580[][3];
extern u16 D_0048AEAA[];
extern u8 D_006DE4B6[];
extern u8 D_006DE4B3[];
s16 Effect_FindModelIndex(s16 id);     /* match: s32, because the callers extend their s16 id for the call */
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
s32 Effect_Free(Obj250L *p);
void Effect_UpdateSimple(Obj250L *p);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void attenuate_spatial_sound_and_request(s32 a, s32 b, u8 c, s32 d, s32 e, s32 f, u8 g);
u8 Eff_SampleChildTrack(Obj250L *p, EffectPart *part, s16 id, s16 a);
void Effect_InitParts(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);

#ifndef VERSION_F2
SplashBone D_006D8220[36] = {
    { 3, -52.0f, 54.0f, { 2.5f, 1.5f, 2.5f } },
    { 12, -42.0f, 35.0f, { 2.0f, 1.5f, 2.0f } },
    { 16, -20.0f, 20.0f, { 2.0f, 1.5f, 2.0f } },
    { 33, -28.0f, 27.0f, { 2.0f, 1.5f, 2.0f } },
    { 38, -26.0f, 22.0f, { 2.0f, 1.5f, 2.0f } },
    { 39, -22.0f, 19.0f, { 2.0f, 1.5f, 2.0f } },
    { 3, -53.0f, 45.0f, { 3.0f, 2.0f, 3.0f } },
    { 4, -45.0f, 38.0f, { 3.0f, 2.0f, 3.0f } },
    { 14, -43.0f, 61.0f, { 3.0f, 2.0f, 3.0f } },
    { 23, -46.0f, 64.0f, { 2.0f, 1.0f, 2.0f } },
    { 26, -45.0f, 37.0f, { 2.0f, 1.0f, 2.0f } },
    { 27, -19.0f, 17.0f, { 2.0f, 1.0f, 2.0f } },
    { 28, -11.0f, 20.0f, { 2.0f, 1.0f, 2.0f } },
    { 30, -49.0f, 41.0f, { 3.0f, 2.0f, 3.0f } },
    { 3, -23.0f, 15.0f, { 1.5f, 1.0f, 1.5f } },
    { 6, -14.0f, 7.0f, { 1.5f, 1.0f, 1.5f } },
    { 9, -22.0f, 22.0f, { 1.0f, 1.0f, 1.0f } },
    { 10, -30.0f, 22.0f, { 1.0f, 1.0f, 1.0f } },
    { 14, -22.0f, 22.0f, { 1.0f, 1.0f, 1.0f } },
    { 15, -30.0f, 22.0f, { 1.0f, 1.0f, 1.0f } },
    { 17, -30.0f, 22.0f, { 1.5f, 1.0f, 1.5f } },
    { 22, -18.0f, 21.0f, { 1.0f, 1.0f, 1.0f } },
    { 23, -27.0f, 17.0f, { 1.0f, 1.0f, 1.0f } },
    { 26, -18.0f, 21.0f, { 1.0f, 1.0f, 1.0f } },
    { 27, -27.0f, 17.0f, { 1.0f, 1.0f, 1.0f } },
    { 5, -22.0f, 21.0f, { 1.0f, 1.0f, 1.0f } },
    { 6, -21.0f, 15.0f, { 1.0f, 1.0f, 1.0f } },
    { 8, -22.0f, 21.0f, { 1.0f, 1.0f, 1.0f } },
    { 9, -21.0f, 15.0f, { 1.0f, 1.0f, 1.0f } },
    { 10, -7.0f, 34.0f, { 1.2f, 1.0f, 1.2f } },
    { 11, -23.0f, 9.0f, { 1.2f, 1.0f, 1.2f } },
    { 14, -14.0f, 13.0f, { 1.0f, 1.0f, 1.0f } },
    { 15, -13.0f, 28.0f, { 1.0f, 1.0f, 1.0f } },
    { 18, -14.0f, 13.0f, { 1.0f, 1.0f, 1.0f } },
    { 19, -13.0f, 28.0f, { 1.0f, 1.0f, 1.0f } },
    { 21, -22.0f, 5.0f, { 1.0f, 1.0f, 1.0f } },
};

f32 D_006D8580[8][3] = {
    { 0.0f, 0.0f, 36.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 20.0f }, { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 18.0f }, { 0.0f, 0.0f, 3.0f }, { 0.0f, 0.0f, -7.0f }, { 0.0f, 0.0f, 4.0f },
};
#endif

#ifdef VERSION_F2
SplashBone D_006D8220[44] = {
    { 3, -52.0f, 54.0f, { 2.5f, 1.5f, 2.5f } },
    { 12, -42.0f, 35.0f, { 2.0f, 1.5f, 2.0f } },
    { 16, -20.0f, 20.0f, { 2.0f, 1.5f, 2.0f } },
    { 33, -28.0f, 27.0f, { 2.0f, 1.5f, 2.0f } },
    { 38, -26.0f, 22.0f, { 2.0f, 1.5f, 2.0f } },
    { 39, -22.0f, 19.0f, { 2.0f, 1.5f, 2.0f } },
    { 3, -53.0f, 45.0f, { 3.0f, 2.0f, 3.0f } },
    { 4, -45.0f, 38.0f, { 3.0f, 2.0f, 3.0f } },
    { 14, -43.0f, 61.0f, { 3.0f, 2.0f, 3.0f } },
    { 23, -46.0f, 64.0f, { 2.0f, 1.0f, 2.0f } },
    { 26, -45.0f, 37.0f, { 2.0f, 1.0f, 2.0f } },
    { 27, -19.0f, 17.0f, { 2.0f, 1.0f, 2.0f } },
    { 28, -11.0f, 20.0f, { 2.0f, 1.0f, 2.0f } },
    { 30, -49.0f, 41.0f, { 3.0f, 2.0f, 3.0f } },
    { 3, -23.0f, 15.0f, { 1.5f, 1.0f, 1.5f } },
    { 6, -14.0f, 7.0f, { 1.5f, 1.0f, 1.5f } },
    { 9, -22.0f, 22.0f, { 1.0f, 1.0f, 1.0f } },
    { 10, -30.0f, 22.0f, { 1.0f, 1.0f, 1.0f } },
    { 14, -22.0f, 22.0f, { 1.0f, 1.0f, 1.0f } },
    { 15, -30.0f, 22.0f, { 1.0f, 1.0f, 1.0f } },
    { 17, -30.0f, 22.0f, { 1.5f, 1.0f, 1.5f } },
    { 22, -18.0f, 21.0f, { 1.0f, 1.0f, 1.0f } },
    { 23, -27.0f, 17.0f, { 1.0f, 1.0f, 1.0f } },
    { 26, -18.0f, 21.0f, { 1.0f, 1.0f, 1.0f } },
    { 27, -27.0f, 17.0f, { 1.0f, 1.0f, 1.0f } },
    { 5, -22.0f, 21.0f, { 1.0f, 1.0f, 1.0f } },
    { 6, -21.0f, 15.0f, { 1.0f, 1.0f, 1.0f } },
    { 8, -22.0f, 21.0f, { 1.0f, 1.0f, 1.0f } },
    { 9, -21.0f, 15.0f, { 1.0f, 1.0f, 1.0f } },
    { 10, -7.0f, 34.0f, { 1.2f, 1.0f, 1.2f } },
    { 11, -23.0f, 9.0f, { 1.2f, 1.0f, 1.2f } },
    { 14, -14.0f, 13.0f, { 1.0f, 1.0f, 1.0f } },
    { 15, -13.0f, 28.0f, { 1.0f, 1.0f, 1.0f } },
    { 18, -14.0f, 13.0f, { 1.0f, 1.0f, 1.0f } },
    { 19, -13.0f, 28.0f, { 1.0f, 1.0f, 1.0f } },
    { 21, -22.0f, 5.0f, { 1.0f, 1.0f, 1.0f } },
    { 3, -35.0f, 29.0f, { 2.0f, 2.0f, 2.0f } },
    { 4, -26.0f, 26.0f, { 2.0f, 2.0f, 2.0f } },
    { 13, -31.0f, 20.0f, { 1.5f, 1.5f, 1.5f } },
    { 21, -31.0f, 24.0f, { 2.0f, 2.0f, 2.0f } },
    { 22, -33.0f, 21.0f, { 1.5f, 1.5f, 1.5f } },
    { 23, -28.0f, 17.0f, { 1.5f, 1.5f, 1.5f } },
    { 24, -26.0f, 14.0f, { 1.5f, 1.5f, 1.5f } },
    { 25, -18.0f, 11.0f, { 1.0f, 1.0f, 1.0f } },
};

f32 D_006D8580[8][3] = {
    { 0.0f, 0.0f, 36.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 20.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 18.0f },
    { 0.0f, 0.0f, 3.0f },
    { 0.0f, 0.0f, -7.0f },
    { 0.0f, 0.0f, 4.0f },
};
#endif

/* t's matrix from its angles and position.
   Both games. */
void build_render_work_matrix_from_short_angles_and_position_candidate(Thing *t) {
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
    t->mtx[15] = 1.0f;
}

/* Gives effect p and its parts the colour (r, g, b) at full strength (flag 0x40).
   Both games. */
void Effect_SetTint(Obj250L *p, f32 r, f32 g, f32 b) {
    EffectPartTab *tab;
    EffectPart *e;
    s32 i;

    if (p != NULL) {
        tab = (EffectPartTab *)p->partIds;
        p->flags |= 0x40;
        FIELD(p, f32, 0x208) = r;
        FIELD(p, f32, 0x20C) = g;
        FIELD(p, f32, 0x210) = b;
        FIELD(p, f32, 0x214) = 1.0f;
        for (i = 0; i < p->nparts; i++) {
            e = tab->parts[i];
            if (e != NULL) {
                e->unk4 |= 0x40;
                e->colour[0] = r;
                e->colour[1] = g;
                e->colour[2] = b;
                e->colour[3] = 1.0f;
            }
        }
    }
}

/* Gives effect e the default colour and size from the global colour table, then sets flag 0x100.
   Both games. */
void Effect_SetDefaultTint(Obj250L *e) {
    Effect_SetTint(e, D_0048BE14[0], D_0048BE14[1],
        D_0048BE14[2]);
    e->scale = D_0048BE14[3];
    e->unk23E |= 0x100;
}

/* Sets an effect's kind and its variant (-1: a random one of the kind's).
   Both games. */
void Effect_SelectVariant(Obj250L *p, u16 id, s16 variant) {
    s8 *counts = D_00363BB0;
    u8 *first = D_003639B0;

    p->id = id;
    p->unk23A = Effect_FindModelIndex((s16)id);
    if (variant == -1) {
        variant = counts[id];
        if (variant > 0) {
            variant = (s16)((random_number(1) & 0xFFFF) % (s16)(s32)variant);
        }
    }
    p->unk206 = variant + first[id];
}

/* The definition (and its parts) of effect n.
   Both games. */
void Effect_FindDefinition(s32 unused, void **out, s32 n) {
    s32 *def = (s32 *)(D_0036396C[0] + n * 0x14);
    u8 *part = D_0036396C[0] + def[0];

    out[0] = def;
    out[1] = part;
}

/* In scenario 0x18, makes three of effect 0x21 that follow a player, each a different joint.
   File 1 only. */
void Effect_SpawnPlayerFollowers(DrawObjFull *player) {
    void *def[2];
    void *d0;
    void *d1;
    Obj250L *p;
    s32 i;

    if (gOptions.scenario != 0x18) {
        return;
    }
    if (Effect_FindModelIndex(0x21) == -1) {
        return;
    }
    for (i = 0; i < 3; i++) {
        if ((p = Effect_Alloc(NULL, 0, 1)) == NULL) {
            return;
        }
        Effect_SelectVariant(p, 0x21, 0);
        Effect_FindDefinition((s32)p, def, (u16)p->unk206);
        d0 = def[0];
        d1 = def[1];
        p->update = Effect_UpdateOnCharacterJoint;
        p->kind = 0xC;
        p->draw = Effect_DrawQueuedPart;
        p->mtx = NULL;
        p->target = player;
        p->flags = 0x1AB93;
        Effect_InitParts(p, d0, d1, -1);
        p->unk5 = i;
        p->unk1FF = 0;
    }
}
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id,
    s32 variant, s32 flags, void *update);
void func_005B99B0(Obj250L *e);

/* The splashes a character makes: for each of its bones in the table of splash bones (the effect's kind picks the
   set), one splash where the bone is in the water's band and one where it crosses the surface or moves along it,
   each with its own wait.
   Both games. */
void func_005B99B0(Obj250L *e) {
    DrawObjFull *o = e->target;
#if defined(VERSION_F2) || defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    SplashBone *d;
    SplashState *st = (SplashState *)&e->partIds;
#else
    SplashState *st = (SplashState *)&e->partIds;
    SplashBone *d;
#endif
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
    s32 n;

    if (o->active == 0 || o->visible == 0) {
        Effect_Free(e);
        return;
    }
    n = D_0023A940[e->unk4][1];
    if (e->act[0] == 0) {
        if (!(D_0048AEAA[0] & 1)) {
            Effect_Free(e);
            return;
        }
        for (i = 0; i < n; i++) {
            st->waitB[i] = 1;
        }
        e->act[0] = 1;
    }
    *(Vec3 *)p = *(Vec3 *)o->pos;
    p[1] += 200.0f;
    w = Coll_GetFloorHeight(p, &k, 0x81);
    if (k != 0x81) {
        return;
    }
    d = &D_006D8220[D_0023A940[e->unk4][0]];
    top = 3.0f + w;
    for (i = 0; i < n; d++, i++) {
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
            if ((st->prev[i][1] <= hi && !(p[1] <= hi)) || (!(st->prev[i][1] < hi) && p[1] < hi)) {
                fl |= 2;
            } else if (fl & 4) {
                lo = p[0] - st->prev[i][0];
                hi = p[2] - st->prev[i][2];
                if (!(Math_SafeSqrt(lo * lo + hi * hi) < 8.0f)) {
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
        if (e->unk4 == 1) {
            flvecApplyMat33(p, D_006D8580[i], (f32 *)m);
            c[0] += p[0];
            c[2] += p[2];
        }
        r = random_number(1);
        if (fl & 1) {
            x = Effect_Spawn(NULL, c, D_006DE4B6[0], 0x36, 0,
                0x1A193, Effect_UpdateSimple);
            if (x != NULL) {
                *(Vec3 *)x->velocity = *(Vec3 *)d->vel;
                x->unk92 = r;
                x->unk23E = 6;
                Effect_SetDefaultTint(x);
                st->waitA[i] = 10;
            }
        }
        if (fl & 2) {
            x = Effect_Spawn(NULL, c, D_006DE4B3[0], 0x33, 0,
                0x1A193, Effect_UpdateSimple);
            if (x != NULL) {
                *(Vec3 *)x->velocity = *(Vec3 *)d->vel;
                x->unk23E = 4;
                Effect_SetDefaultTint(x);
                st->waitB[i] = 15;
            }
        }
    }
}

/* Shows effect p while its bit in the global effect mask is set, and hides it otherwise.
   Both games. */
void Effect_ShowFromMask(Obj250L *p) {
    if (D_003AEF6C[0] & (1 << p->unk30)) {
        p->visible = 1;
    } else {
        p->visible = 0;
    }
}

/* Plays sound a of the effects' sound bank at position b, for an owner that has a sound tag or variant set.
   Both games. */
void request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(Thing *t, s32 a, s32 b) {
    s32 k = t->unk554;

    if (k != 0 || t->variant != 0) {
        attenuate_spatial_sound_and_request(0xC, a, k, b, 1, 0, t->variant);
    }
}

/* Turns the vector v round the y axis by ang, where 0x10000 is a full turn.
   Both games. */
void Vec3_RotateAroundY(f32 *v, s32 ang) {
    Mat44 m;

    flmatInit(&m);
    flmatRotY33(&m, flConvertStoR((u16)ang));
    flvecApplyMat33_2(v, (f32 *)&m);
}

/* Updates an effect: samples every part's transform, advances its frame, ages it by 2 and goes to step 2 once its
   time has run out.
   Both games. */
void Effect_UpdateParts(Obj250L *e) {
    EffectPartTab *tab = (EffectPartTab *)e->partIds;
    s32 i;
    EffectPart *part;
    s32 id;

    for (i = 0; i < e->nparts; i++) {
        id = tab->ids[i];
        part = tab->parts[i];
        e->unkF4[i] = Eff_SampleChildTrack(e, part, id, e->unk23E);
    }
    e->timer2 += 2;
    e->timer1 -= 2;
    if (e->timer1 < 0) {
        e->act[0] = 2;
    }
}

#ifdef VERSION_F1
void RoomLight_SetCurrent(u8 n);

typedef struct {
    u8 unk0[0xA8];
    f32 fogNearSaved; /* 0xA8 */
    f32 fogFarSaved;  /* 0xAC */
    u8 unkB0[0x10];
    f32 step[3];      /* 0xC0 */
    f32 cur[3];       /* 0xCC */
    f32 fogStep[2];   /* 0xD8 */
} FogFlashEff;

/* Flashes the room's ambient colour offset and pushes the fog planes outward over 10 frames, then eases both back to
   the room's light settings over 90 frames and frees the effect.
   File 1 only. */
void Effect_UpdateFogFlash(Obj250L *e) {
    FogFlashEff *fe = (FogFlashEff *)e;
    Scene *s = &D_00305FA0;

    if (fe->fogNearSaved != D_00305FA0.fogNear || fe->fogFarSaved != s->fogFar || e->act[0] == 0) {
        e->ofs[0] = s->fogNear;
        e->ofs[1] = s->fogFar;
    }
    switch (e->act[0]) {
    case 0:
        e->visible = 0;
        e->act[0] = 1;
        e->timer0 = 0;
        e->timer1 = 10;
        e->timer2 = 5;
        fe->step[0] = 6.0f;
        fe->step[1] = 6.0f;
        fe->step[2] = 4.0f;
        fe->cur[2] = 0.0f;
        fe->cur[1] = 0.0f;
        fe->cur[0] = 0.0f;
        s->offset0[3] = 0;
        s->offset0[2] = 0;
        s->offset0[1] = 0;
        s->offset0[0] = 0;
        break;
    case 1:
        if (--e->timer2 < 0) {
            e->act[0] = 2;
        }
        break;
    case 10:
        e->act[0] = 2;
        e->timer0 = 0;
        e->timer1 = 10;
        fe->step[0] = 6.0f;
        fe->step[1] = 6.0f;
        fe->step[2] = 4.0f;
        /* fallthrough */
    case 2:
        if (e->timer0++ < 10) {
            fe->cur[0] += fe->step[0];
            fe->cur[1] += fe->step[1];
            fe->cur[2] += fe->step[2];
            if (fe->cur[0] > 60.0f) {
                fe->cur[0] = 60.0f;
            }
            if (fe->cur[1] > 60.0f) {
                fe->cur[1] = 60.0f;
            }
            if (fe->cur[2] > 40.0f) {
                fe->cur[2] = 40.0f;
            }
            s->offset0[0] = (s32)fe->cur[0];
            s->offset0[1] = (s32)fe->cur[1];
            s->offset0[2] = (s32)fe->cur[2];
            {
                f32 t = e->timer1;
                e->timer1--;
                fe->fogStep[0] = (-10000.0f - s->fogNear) / t;
                fe->fogStep[1] = (10000.0f - s->fogFar) / t;
            }
            s->fogNear += fe->fogStep[0];
            s->fogFar += fe->fogStep[1];
            if (s->fogNear < -10000.0f) {
                s->fogNear = -10000.0f;
            }
            if (s->fogFar > 10000.0f) {
                s->fogFar = 10000.0f;
            }
        } else {
            e->act[0] = 3;
            e->timer0 = 90;
            e->timer1 = 0;
            fe->step[0] = 60.0f / 90.0f;
            fe->step[1] = 60.0f / 90.0f;
            fe->step[2] = 40.0f / 90.0f;
        }
        break;
    case 3:
        if (--e->timer0 < 0) {
            u8 old = D_00305FA0.unk31D;
            D_00305FA0.unk31D = -1;
            RoomLight_SetCurrent(old);
            D_00305FA0.offset0[0] = 0;
            D_00305FA0.offset0[1] = 0;
            D_00305FA0.offset0[2] = 0;
            Effect_Free(e);
            return;
        }
        fe->cur[0] = (f32)e->timer0 * fe->step[0];
        fe->cur[1] = (f32)e->timer0 * fe->step[1];
        fe->cur[2] = (f32)e->timer0 * fe->step[2];
        s->offset0[0] = (s32)fe->cur[0];
        s->offset0[1] = (s32)fe->cur[1];
        s->offset0[2] = (s32)fe->cur[2];
        if (s->offset0[0] < 0) {
            s->offset0[0] = 0;
        }
        if (s->offset0[1] < 0) {
            s->offset0[1] = 0;
        }
        if (s->offset0[2] < 0) {
            s->offset0[2] = 0;
        }
        {
            f32 d = 1.0f + (f32)e->timer0;
            fe->fogStep[0] = (e->ofs[0] - s->fogNear) / d;
            fe->fogStep[1] = (e->ofs[1] - s->fogFar) / d;
        }
        s->fogNear += fe->fogStep[0];
        s->fogFar += fe->fogStep[1];
        if (s->fogNear > e->ofs[0]) {
            s->fogNear = e->ofs[0];
        }
        if (s->fogFar < e->ofs[1]) {
            s->fogFar = e->ofs[1];
        }
        break;
    }
    fe->fogNearSaved = s->fogNear;
    fe->fogFarSaved = s->fogFar;
}
#endif

#ifdef VERSION_F2
s8 D_0023A940[6][2] = { { 0, 6 }, { 6, 8 }, { 14, 11 }, { 25, 11 }, { 36, 8 }, { 0, 0 } };
#endif
