// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_spawns_by_kind_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's effects at a bone, a glint that changes in turn, and the light that pulses on a character. */

#include "common.h"
#include "effect_spawns_by_kind_f2.h"

Vec3 D_00717AD0[13] = {
    {4.849f, 0.0f, 5.84f},    {4.359f, 0.0f, 5.299f},   {17.6f, 2.79f, 7.31f},     {2.159f, 1.332f, 5.846f},
    {4.587f, 0.363f, 6.224f}, {0.978f, 0.848f, 5.478f}, {-0.145f, 0.848f, 5.962f}, {-5.38f, 1.28f, 8.3f},
    {2.4f, 1.199f, 5.3f},     {-7.4f, 1.7f, 2.5f},      {-11.2f, 0.0f, 3.6f},      {2.159f, 1.332f, 5.846f},
    {4.849f, 0.0f, 5.84f},
};

u8 D_00717B70[80] = {
    0,    1,    6,    0x0B, 0xFF, 0x0C, 4,    0xFF, 0,    0xFF, 7,    2,    9,    0x0A, 8,    0xFF,
    0xFF, 0xFF, 8,    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 5,    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
};

Vec3 D_0072DB00[4] = {
    {0.3f, 0.3f, 0.3f},
    {0.3f, 0.2f, 0.2f},
    {0.2f, 0.3f, 0.2f},
    {0.2f, 0.2f, 0.3f},
};

/* Starts the effect of number n for its owner, at its place from a bone; effects 10 and 14 are left out online under

extern union {

extern union {

extern union {
    u8 _non_gp[16];
    struct { u8 _pad[0x4]; s8 v[1]; } f_D_3134E8;
} D_3134E4;
#undef D_3134E8
#define D_3134E8 (D_3134E4.f_D_3134E8.v)
    u8 _non_gp[16];
    struct { u8 _pad[0x18]; u8 v[1]; } f_D_00717AB8;
} D_006D5A80;
#undef D_00717AB8
#define D_00717AB8 (D_006D5A80.f_D_00717AB8.v)
    u8 _non_gp[16];
    struct { u8 _pad[0x138]; PulseLight v; } f_D_003060D8;
} D_00305FA0;
#undef D_003060D8
#define D_003060D8 (D_00305FA0.f_D_003060D8.v)
   rule 1.
   Runs when MotEvent_Effect and func_00631EE0 call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Effect_SpawnAtBoneByKind(void *owner, Mat44 *m, s32 kindIn) {
    Obj250L *e;
    s32 kind;
    u8 *id;
    s32 n = kindIn;
    Vec3 at;
    Vec3 ofs;

    if ((n == 10 || n == 14) && (D_0048C026[0] & 1) && get_session_mode_byte() == 1) {
        return;
    }
    kind = D_00717B70[n];
    if (kind == 0xFF) {
        return;
    }
    n = (u8)kind;
    id = &D_00717AB8[n];
    if ((e = Effect_AllocForId(*id)) != NULL) {
        e->active = 1;
        e->unk2 = 6;
        e->id = *id;
        e->unk1F4 = D_00363950;
        e->kind = 7;
        e->update = func_00561240;
        e->unk4 = kind;
        e->draw = func_00341EB0;
        e->target = owner;
        flmatInit(&e->mtxCopy);
        flmatGetTrans(&at, m);
        flvecApplyMat33(&ofs, &D_00717AD0[n], m);
        func_003404F0(&at, &at, &ofs);
        Mtx_RotAngles(0, 0x10000 - calculate_turn16_xz_bearing_transformed(m), 0, &e->mtxCopy);
        flmatSetTrans(&e->mtxCopy, at.x, at.y, at.z);
        e->mtx = &e->mtxCopy;
        e->flags = 0x8193;
    }
}

/* Starts one of three glints by chance at a place, tinted, and works out how long until the next of three turns.
   Runs when Zone_RunPeriodicEffect calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Effect_SpawnTintedGlintInTurn(Vec3 *at, s16 *turn, GlintTint *c) {
    Obj250L *e = Effect_Spawn(0, at, 0, (s16)(random_number(1) % 3 + 0x24), 0, 0x1A193, Effect_UpdateDelayed);
    ActorF2 *o = (ActorF2 *)e;
    s16 n;
    s16 left;

    if (e == NULL) {
        return;
    }
    Effect_SetTint(e, c->v[0], c->v[1], c->v[2]);
    *(Vec3 *)o->pos = *at;
    o->timer0 = 0;
    o->moveScale = 30.0f;
    n = *turn >> 12;
    n = n == 2 ? 0 : n + 1;
    *turn = n << 12;
    if (n == 0) {
        left = o->timer1 / 2 + n * 30 - 4;
    } else {
        left = o->timer1 / 2 + (n + 1) * 30 - 4;
    }
    if (left < 0) {
        left = 0;
    }
    *turn |= left;
}

/* Lights a character brighter and darker again over 14 frames, in the colour of its pulse.
   Runs when Actor_DrawByKindF2 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_SetPulseLight(ActorF2 *o) {
    PulseLight light;
    f32 at;
    f32 k;
    f32 r;
    f32 g;
    f32 b;
    s8 what;
    s32 t;

    if (D_4912C8[0] == 0 && o != NULL && o->hp > 0) {
        switch (D_3B31F5[0]) {
        case 0:
            break;
        default:
            return;
        }
        t = D_3134E4[o->kind];
        if (t >= 0 && t <= 14) {
            what = D_3134E8[o->kind];
            at = t;
            memcpy(&light, &D_003060D8, sizeof(light));
            if (at <= 7.0f) {
                k = at / 7.0f;
            } else {
                k = (14.0f - at) / 7.0f;
            }
            r = k * D_0072DB00[what].x;
            light.colA[0] += r;
            g = k * D_0072DB00[what].y;
            light.colA[1] += g;
            b = k * D_0072DB00[what].z;
            light.colA[2] += b;
            light.colB[0] += r;
            light.colB[1] += g;
            light.colB[2] += b;
            flSetRenderState(0x5A, &light);
        }
    }
}
